#!/usr/bin/env python3
"""Run HEIR-generated BGV, direct BGV, and HE-MAN on matched vector sums."""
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
out = args.output or ROOT / "results" / f"heir-{stamp}"
out.mkdir(parents=True, exist_ok=False)
lock = json.loads((ROOT / "bench/heir/dependencies.json").read_text())
for name, metadata in lock["tools"].items():
    path = ROOT / ".tools" / name
    if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest() != metadata["sha256"]:
        raise RuntimeError("Run python3 scripts/setup-heir.py to install the pinned dependencies")
summary = []
for rows, lanes in [(32, 64), (128, 64)]:
    subprocess.run([sys.executable, str(ROOT / "scripts/generate-heir.py"),
                    "--rows", str(rows), "--lanes", str(lanes)], check=True)
    generated = ROOT / "bench/heir/generated" / f"r{rows}-l{lanes}"
    build = ROOT / f"build-heir-r{rows}-l{lanes}"
    begin = time.perf_counter()
    subprocess.run(["cmake", "-S", str(ROOT), "-B", str(build),
                    "-DCMAKE_BUILD_TYPE=Release", "-DHE_HEIR_BENCH=ON",
                    "-DHE_SANITIZE=OFF", "-DHE_EXTERNAL_BENCH=OFF",
                    f"-DCMAKE_PREFIX_PATH={ROOT / '.deps/openfhe'}",
                    f"-DHE_HEIR_GENERATED_DIR={generated}"], check=True)
    subprocess.run(["cmake", "--build", str(build), "--target", "he_heir_bench", "-j", "4"], check=True)
    build_seconds = time.perf_counter()-begin
    result = out / f"r{rows}-l{lanes}.json"
    subprocess.run([str(build / "he_heir_bench"), "--samples", str(args.samples),
                    "--trials", str(args.trials), "--json", str(result)], check=True)
    data = json.loads(result.read_text())
    if not data["verified"] or not data["zero_and_maximum_verified"]:
        raise RuntimeError("Output verification failed")
    data["dependencies"] = lock
    data["heir_compilation"] = json.loads((generated / "manifest.json").read_text())
    data["cpp_configure_build_seconds"] = build_seconds
    data["source_sha256"] = {str(path.relative_to(ROOT)): hashlib.sha256(path.read_bytes()).hexdigest()
                              for path in [ROOT / "src/he.cpp", ROOT / "include/he.hpp",
                                           ROOT / "bench/heir/compare.cpp"]}
    data["run_started_utc"] = stamp
    data["completed_at_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    # Each contiguous samples_per_key block belongs to one independent key trial.
    per_key = []
    for trial in range(args.trials):
        start, stop = trial*args.samples, (trial+1)*args.samples
        medians = {name: statistics.median(data[name]["end_to_end_ms"][start:stop])
                   for name in ("he_man", "heir_bgv", "direct_bgv")}
        medians["heir_speedup_over_he_man"] = medians["he_man"] / medians["heir_bgv"]
        per_key.append(medians)
    data["per_key_medians_ms"] = per_key
    result.write_text(json.dumps(data, indent=2)+"\n")
    speedup = statistics.median(x["heir_speedup_over_he_man"] for x in per_key)
    summary.append((rows, lanes, speedup))
print("\nHEIR speedup over HE-MAN (median of independent-key ratios)")
for rows, lanes, speedup in summary:
    print(f"{rows} x {lanes}: {speedup:.2f}x")
print(out)
