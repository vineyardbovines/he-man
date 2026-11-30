#!/usr/bin/env python3
"""Compare the bounded counter API with default and equally tuned HEIR BFV."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import statistics
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument("--samples", type=int, default=9)
parser.add_argument("--trials", type=int, default=3)
parser.add_argument("--output", type=Path)
args = parser.parse_args()
if not 1 <= args.samples <= 31 or not 1 <= args.trials <= 10:
    parser.error("samples: 1..31; trials: 1..10")
stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
out = args.output or ROOT / "results" / f"counters-{stamp}"
out.mkdir(parents=True, exist_ok=False)
lock = json.loads((ROOT / "bench/heir/dependencies.json").read_text())
for name, metadata in lock["tools"].items():
    path = ROOT / ".tools" / name
    if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest() != metadata["sha256"]:
        raise RuntimeError("Run python3 scripts/setup-heir.py to install the pinned dependencies")
paths = ("he_man_bfv", "heir_bfv_tuned", "direct_bfv_tuned", "heir_bfv_default")
summary = []
for rows, lanes in [(32, 64), (128, 64), (32, 1024)]:
    subprocess.run([sys.executable, str(ROOT / "scripts/generate-heir.py"),
                    "--rows", str(rows), "--lanes", str(lanes), "--scheme", "bfv"], check=True)
    generated = ROOT / "bench/heir/generated" / f"r{rows}-l{lanes}-bfv"
    build = ROOT / f"build-counters-r{rows}-l{lanes}"
    begin = time.perf_counter()
    subprocess.run(["cmake", "-S", str(ROOT), "-B", str(build),
                    "-DCMAKE_BUILD_TYPE=Release", "-DHE_HEIR_BENCH=ON", "-DHE_COUNTERS=ON",
                    "-DHE_SANITIZE=OFF", "-DHE_EXTERNAL_BENCH=OFF",
                    "-DHE_GRAYSKULL=OFF",  # compare parameter choices: OpenFHE's Encrypt on both sides
                    f"-DCMAKE_PREFIX_PATH={ROOT / '.deps/openfhe'}",
                    f"-DHE_COUNTER_GENERATED_DIR={generated}"], check=True)
    subprocess.run(["cmake", "--build", str(build), "--target", "counter_compare", "-j", "4"], check=True)
    build_seconds = time.perf_counter()-begin
    result = out / f"r{rows}-l{lanes}.json"
    subprocess.run([str(build / "counter_compare"), "--samples", str(args.samples),
                    "--trials", str(args.trials), "--json", str(result)], check=True)
    data = json.loads(result.read_text())
    if not data["verified"] or not data["zero_maximum_alternating_verified"]:
        raise RuntimeError("Output verification failed")
    data["dependencies"] = lock
    data["heir_compilation"] = json.loads((generated / "manifest.json").read_text())
    data["cpp_configure_build_seconds"] = build_seconds
    sources = ["src/counters.cpp", "include/counters.hpp", "bench/heir/counters.cpp",
               "scripts/benchmark-counters.py", "scripts/generate-heir.py", "CMakeLists.txt"]
    data["source_sha256"] = {p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest() for p in sources}
    data["generated_sha256"] = {p: hashlib.sha256((generated / p).read_bytes()).hexdigest()
                                for p in ("input.mlir", "lowered.mlir", "sum_rows.cpp", "sum_rows.h", "adapter.hpp")}
    data["run_started_utc"] = stamp
    data["completed_at_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    per_key = []
    for trial in range(args.trials):
        start, stop = trial*args.samples, (trial+1)*args.samples
        medians = {name: statistics.median(data[name]["end_to_end_ms"][start:stop]) for name in paths}
        medians["speedup_over_default_heir"] = medians["heir_bfv_default"] / medians["he_man_bfv"]
        medians["speedup_over_tuned_heir"] = medians["heir_bfv_tuned"] / medians["he_man_bfv"]
        medians["input_counters_per_second"] = rows*lanes*1000 / medians["he_man_bfv"]
        per_key.append(medians)
    data["per_key_medians"] = per_key
    result.write_text(json.dumps(data, indent=2)+"\n")
    summary.append((rows, lanes, statistics.median(x["speedup_over_default_heir"] for x in per_key),
                    statistics.median(x["speedup_over_tuned_heir"] for x in per_key),
                    statistics.median(x["input_counters_per_second"] for x in per_key)))
print("\nHE-MAN speedup and input throughput (median of independent-key results)")
for rows, lanes, default, tuned, rate in summary:
    print(f"{rows} x {lanes}: {default:.2f}x default HEIR; {tuned:.2f}x tuned HEIR; {rate:,.0f} counters/s")
print(out)
