#!/usr/bin/env python3
"""Generate an independent-input vector sum with the actual HEIR compiler."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import time

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument("--rows", type=int, default=32)
parser.add_argument("--lanes", type=int, default=64)
parser.add_argument("--scheme", choices=("bgv", "bfv"), default="bgv")
args = parser.parse_args()
if not 2 <= args.rows <= 128 or args.lanes not in (1, 64, 1024):
    parser.error("Supported rows: 2..128; lanes: 1, 64, or 1024")
suffix = "" if args.scheme == "bgv" else "-bfv"
out = ROOT / "bench/heir/generated" / f"r{args.rows}-l{args.lanes}{suffix}"
out.mkdir(parents=True, exist_ok=True)
rows, lanes = args.rows, args.lanes
def is_prime(n):
    # Deterministic Miller-Rabin bases for unsigned 64-bit integers.
    if n < 2:
        return False
    for small in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % small == 0:
            return n == small
    d, s = n-1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 325, 9375, 28178, 450775, 9780504, 1795265022):
        if a % n == 0:
            continue
        x = pow(a, d, n)
        if x in (1, n-1):
            continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1:
                break
        else:
            return False
    return True

# Preserve positive signed decoding at the worst legal sum. Require batching
# compatibility for ring dimensions up to 32768; record the actual chosen ring.
plain_mod = ((2*65535*rows) // 65536 + 1)*65536 + 1
while not is_prime(plain_mod):
    plain_mod += 65536
# Both the singleton tensor and equivalent scalar frontend currently hit a
# decode limitation. Keep the scalar attempt reproducible; see known-limitations.
value_type = "i64" if lanes == 1 else f"tensor<{lanes}xi64>"
arguments = ", ".join(f"%r{i}: {value_type} {{secret.secret}}" for i in range(rows))
program = [f"func.func @sum_rows({arguments}) -> {value_type} {{"]
for i in range(1, rows):
    lhs = "%r0" if i == 1 else f"%s{i-1}"
    program.append(f"  %s{i} = arith.addi {lhs}, %r{i} : {value_type}")
program += [f"  return %s{rows-1} : {value_type}", "}"]
(out / "input.mlir").write_text("\n".join(program) + "\n")
commands = [
    ([str(ROOT / ".tools/heir-opt"), f"--annotate-module=backend=openfhe scheme={args.scheme}",
      f"--mlir-to-{args.scheme}=min-slot-count={lanes} plaintext-modulus={plain_mod} use-public-key=true",
      "--scheme-to-openfhe=entry-function=sum_rows", str(out / "input.mlir")], "lowered.mlir"),
    ([str(ROOT / ".tools/heir-translate"), "--emit-openfhe-pke-header",
      "--openfhe-include-type=install-relative", str(out / "lowered.mlir")], "sum_rows.h"),
    ([str(ROOT / ".tools/heir-translate"), "--emit-openfhe-pke",
      "--openfhe-include-type=install-relative", str(out / "lowered.mlir")], "sum_rows.cpp"),
]
manifest = {"rows": rows, "lanes": lanes, "scheme": args.scheme,
            "plaintext_modulus": plain_mod, "commands": []}
for command, filename in commands:
    start = time.perf_counter()
    with (out / filename).open("w") as f:
        subprocess.run(command, stdout=f, check=True)
    manifest["commands"].append({"argv": command, "seconds": time.perf_counter()-start})
source = (out / "sum_rows.cpp").read_text()
if "HEStd_NotSet" in source or "SetRingDim" in source:
    raise RuntimeError("Refusing a generated context that bypasses automatic security selection")
manifest["generated_sha256"] = hashlib.sha256(source.encode()).hexdigest()
manifest["binaries"] = {}
for name in ("heir-opt", "heir-translate"):
    manifest["binaries"][name] = hashlib.sha256((ROOT / ".tools" / name).read_bytes()).hexdigest()
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
adapter = ['#pragma once', '#include "sum_rows.h"', '#include <array>',
           'namespace heir_adapter {', f'constexpr unsigned rows = {rows}, lanes = {lanes};',
           f'constexpr uint64_t plaintext_modulus = {plain_mod}ULL;',
           'using Row = std::vector<CiphertextT>;', 'using Matrix = std::vector<Row>;',
           'using Encrypt = Row(*)(CryptoContextT, std::vector<int64_t>, PublicKeyT);']
if lanes == 1:
    for i in range(rows):
        adapter += [f'inline Row encrypt_{i}(CryptoContextT cc, std::vector<int64_t> v, PublicKeyT pk) {{',
                    f'  return {{sum_rows__encrypt__arg{i}(cc, v.at(0), pk)}};', '}']
encryptors = [f"encrypt_{i}" if lanes == 1 else f"sum_rows__encrypt__arg{i}" for i in range(rows)]
adapter += ['inline const std::array<Encrypt, rows> encryptors = {', ",\n".join(encryptors), '};',
            'inline Row evaluate(CryptoContextT cc, Matrix& values) {']
call = 'sum_rows(cc, ' + ', '.join(f"values[{i}][0]" if lanes == 1 else f"values[{i}]" for i in range(rows)) + ')'
adapter += ['  return ' + ('{' + call + '}' if lanes == 1 else call) + ';', '}',
            'inline std::vector<int64_t> decrypt(CryptoContextT cc, Row value, PrivateKeyT sk) {',
            '  return {sum_rows__decrypt__result0(cc, value[0], sk)};' if lanes == 1 else
            '  return sum_rows__decrypt__result0(cc, value, sk);', '}', '}']
(out / "adapter.hpp").write_text("\n".join(adapter) + "\n")
print(f"Generated {out}; SHA-256 {manifest['generated_sha256']}")
