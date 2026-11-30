#!/usr/bin/env python3
"""Matched public-key comparison plus a separately labeled symmetric track."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import platform
import statistics
import subprocess
from patch_check import verify_patch

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument("--samples", type=int, default=11)
parser.add_argument("--trials", type=int, default=5)
parser.add_argument("--output", type=Path)
parser.add_argument("--public-only", action="store_true", help="Skip the separate Swift/SEAL symmetric track")
parser.add_argument("--linux-work-dir", type=Path, default=ROOT / "build-ci-linux-release")
args = parser.parse_args()
linux = platform.system() == "Linux"
if linux:
    args.public_only = True
work = args.linux_work_dir.resolve()
builds = {v: work / f"project-{v}" if linux else ROOT / ("build-contenders-fast" if v == "optimized" else "build-contenders") for v in ("upstream", "optimized")}
prefixes = {v: work / f"install-{v}" if linux else ROOT / ".deps" / ("openfhe-fast" if v == "optimized" else "openfhe") for v in builds}
seal_prefix = work / "install-seal" if linux else ROOT / ".deps/seal"
source_dirs = {v: work / f"source-{v}" if linux else ROOT / "third_party" / ("openfhe-fast" if v == "optimized" else "openfhe") for v in builds}
if not 1 <= args.samples <= 31 or not 1 <= args.trials <= 10:
    parser.error("samples: 1..31; trials: 1..10")
def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def git(path, *args):
    return subprocess.check_output(["git", "-C", str(path), *args], text=True).strip()
def run(command):
    subprocess.run([str(x) for x in command], cwd=ROOT, check=True)
stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
out = args.output or ROOT / "results" / f"contenders-{stamp}"
out.mkdir(parents=True, exist_ok=False)
lock = json.loads((ROOT / "bench/contenders/dependencies.json").read_text())
for name in (("seal",) if args.public_only else ("seal", "swift-he")):
    source = ROOT / "third_party" / name
    if git(source, "rev-parse", "HEAD") != lock[name]["revision"] or git(source, "status", "--porcelain"):
        raise RuntimeError(f"{name} must match its clean pinned source")
for variant, source in source_dirs.items():
    if git(source, "rev-parse", "HEAD") != lock["openfhe_base_revision"]:
        raise RuntimeError("OpenFHE revision mismatch")
    if variant == "optimized":
        verify_patch(source, ROOT / lock["optimized_openfhe_patch"])
    elif git(source, "status", "--porcelain"):
        raise RuntimeError("OpenFHE source differs from its recorded patch state")
sources = ["src/counters.cpp", "include/counters.hpp", "src/openssl_prng.hpp",
           "grayskull/grayskull.hpp",
           "bench/contenders/compare.cpp", "bench/contenders/apple/Sources/AppleCompare/main.swift",
           "bench/contenders/apple/Package.swift", "bench/contenders/apple/Package.resolved",
           "scripts/setup-contenders.py", "scripts/benchmark-contenders.py",
           lock["optimized_openfhe_patch"], "CMakeLists.txt"]
libraries = [prefix / "lib" / (f"libOPENFHE{part}.so.1.6.1" if linux else f"libOPENFHE{part}.1.6.1.dylib")
             for prefix in prefixes.values() for part in ("core", "pke", "binfhe")]
libraries += [seal_prefix / "lib/libseal.a"]
cache = (builds["optimized"] / "CMakeCache.txt").read_text().splitlines()
crypto_path = next(line.split("=", 1)[1] for line in cache if line.startswith("OPENSSL_CRYPTO_LIBRARY:FILEPATH="))
libraries += [Path(crypto_path)]
metadata = {
    "dependencies": lock, "source_sha256": {p: sha(ROOT / p) for p in sources},
    "library_sha256": {str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p): sha(p) for p in libraries},
    "openssl_version": subprocess.check_output(["pkg-config", "--modversion", "libcrypto"], text=True).strip(),
    "hardware": platform.machine() if linux else subprocess.check_output(["sysctl", "-n", "machdep.cpu.brand_string"], text=True).strip(),
    "linux_cpuinfo": Path("/proc/cpuinfo").read_text() if linux else None,
    "track": "public-key only" if args.public_only else "public-key and separate symmetric",
    "build_caches": {v: (b / "CMakeCache.txt").read_text() for v, b in builds.items()},
    "os": platform.platform(),
    "swift_compiler": None if args.public_only else subprocess.check_output(["swift", "--version"], text=True).strip(),
    "run_started_utc": stamp,
    "input_generator": "uint64 LCG, seed 100+key_trial; identical matrices in all harnesses",
}
def enrich(path, variant, names):
    data = json.loads(path.read_text())
    if not data["verified"] or not data["zero_maximum_alternating_verified"]:
        raise RuntimeError("Correctness verification failed")
    data.update(metadata)
    data["variant"] = variant
    data["completed_at_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    data["per_key_medians_ms"] = []
    for trial in range(args.trials):
        start, stop = trial*args.samples, (trial+1)*args.samples
        m = {name: statistics.median(data[name]["end_to_end_ms"][start:stop]) for name in names}
        if names == ("he_man", "seal"):
            m["speedup_over_seal"] = m["seal"] / m["he_man"]
        data["per_key_medians_ms"].append(m)
    path.write_text(json.dumps(data, indent=2)+"\n")
    return data

summary = []
for case, (rows, lanes) in enumerate((r, l) for r in (8, 32, 128) for l in (64, 1024, 2048)):
    common = ["--rows", rows, "--lanes", lanes, "--samples", args.samples, "--trials", args.trials]
    records = {}
    # Change variant order between workloads. Within each C++ process, SEAL and
    # HE-MAN order also rotates per sample/key.
    for optimized in ((False, True) if case % 2 == 0 else (True, False)):
        variant = "optimized" if optimized else "upstream"
        build = builds[variant]
        binary = build / "contender_compare"
        prefix = prefixes[variant] / "lib"
        loader_command = ["ldd", str(binary)] if linux else ["otool", "-l", str(binary)]
        if str(prefix) not in subprocess.check_output(loader_command, text=True):
            raise RuntimeError("Unexpected OpenFHE runtime search path")
        path = out / f"public-r{rows}-l{lanes}-{variant}.json"
        run([binary, *common, "--json", path])
        data = enrich(path, variant, ("he_man", "seal"))
        expected_rng = "OpenSSL private EVP_RAND, buffered (configured backend)" if optimized else "OpenFHE default BLAKE2"
        if data["he_man_randomness"] != expected_rng:
            raise RuntimeError("Wrong RNG variant")
        data["binary_sha256"] = sha(binary)
        path.write_text(json.dumps(data, indent=2)+"\n")
        records[variant] = data
    optimized = records["optimized"]
    ratio = statistics.median(x["speedup_over_seal"] for x in optimized["per_key_medians_ms"])
    summary.append({"rows": rows, "lanes": lanes, "speedup_over_seal": ratio,
                    "he_man_ms": statistics.median(optimized["he_man"]["end_to_end_ms"]),
                    "seal_ms": statistics.median(optimized["seal"]["end_to_end_ms"]),
                    "upstream_ms": statistics.median(records["upstream"]["he_man"]["end_to_end_ms"])})
    print(f"PUBLIC {rows} x {lanes}: optimized HE-MAN / SEAL speedup {ratio:.3f}x", flush=True)

# Apple exposes secret-key encryption. Match that separately, with the same N,
# t and q in SEAL. N=2048, 41-bit q also passes Apple's quantum128 parameter check.
for rows, lanes in (() if args.public_only else ((r, l) for r in (8, 32, 128) for l in (64, 1024, 2048))):
    common = ["--rows", rows, "--lanes", lanes, "--samples", args.samples, "--trials", args.trials]
    seal_file = out / f"symmetric-r{rows}-l{lanes}-seal.json"
    run([ROOT / "build-contenders/contender_compare", "--symmetric", "--ring", 2048, "--modbits", 41,
         *common, "--json", seal_file])
    data = enrich(seal_file, "seal_symmetric", ("seal",))
    apple_file = out / f"symmetric-r{rows}-l{lanes}-apple.json"
    run([ROOT / "build-swift-he/release/apple_compare", "--ring", 2048, *common,
         "--plain-modulus", data["plaintext_modulus"], "--coefficient-modulus", data["seal_ciphertext_prime"],
         "--json", apple_file])
    apple = enrich(apple_file, "apple_symmetric", ("apple",))
    if apple["ciphertext_prime"] != data["seal_ciphertext_prime"] or apple["plaintext_modulus"] != data["plaintext_modulus"]:
        raise RuntimeError("Symmetric track parameter mismatch")
    print(f"SYMMETRIC {rows} x {lanes}: SEAL {statistics.median(data['seal']['end_to_end_ms']):.3f} ms; "
          f"Apple {statistics.median(apple['apple']['end_to_end_ms']):.3f} ms", flush=True)
(out / "summary.json").write_text(json.dumps({"public_key": summary, **metadata}, indent=2)+"\n")
print(out)
