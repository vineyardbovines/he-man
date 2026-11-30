#!/usr/bin/env python3
"""Run the external comparison sequentially; preserve every timing sample."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import statistics
import subprocess

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument("--samples", type=int, default=9)
parser.add_argument("--output", type=Path)
args = parser.parse_args()
if not 3 <= args.samples <= 31:
    parser.error("--samples must be in 3..31")
stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
destination = args.output or ROOT / "results" / stamp
destination.mkdir(parents=True, exist_ok=False)
subprocess.run(["sh", str(ROOT / "scripts/fetch-libhcs.sh")], check=True)
subprocess.run(["cmake", "-S", str(ROOT), "-B", str(ROOT / "build"),
                "-DCMAKE_BUILD_TYPE=Release", "-DHE_SANITIZE=OFF", "-DHE_EXTERNAL_BENCH=ON"], check=True)
subprocess.run(["cmake", "--build", str(ROOT / "build"), "-j", "4"], check=True)
cases = [(2048, 32, 1), (2048, 32, 64), (2048, 128, 64),
         (3072, 32, 64), (4096, 32, 64)]
summary = []
for bits, rows, lanes in cases:
    output = destination / f"b{bits}-r{rows}-l{lanes}.json"
    subprocess.run([str(ROOT / "build/he_compare"), "--bits", str(bits),
                    "--rows", str(rows), "--lanes", str(lanes),
                    "--samples", str(args.samples), "--json", str(output)], check=True)
    data = json.loads(output.read_text())
    assert data["verified"] and data["cross_decryption_verified"]
    for field, source in [("core_sha256", "src/he.cpp"),
                          ("benchmark_sha256", "bench/compare.cpp"), ("api_sha256", "include/he.hpp")]:
        assert data[field] == hashlib.sha256((ROOT / source).read_bytes()).hexdigest()
    data["run_started_utc"] = stamp
    data["measured_at_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    output.write_text(json.dumps(data, indent=2) + "\n")
    ours = statistics.median(data["he_man"]["end_to_end_ms"])
    baseline = statistics.median(data["libhcs"]["end_to_end_ms"])
    legacy = statistics.median(data["he_man_gmp"]["end_to_end_ms"])
    summary.append((bits, rows, lanes, baseline / ours, legacy / ours))
print("\nVerified end-to-end median speedups")
print(" bits  rows lanes  vs libhcs  vs original HE-MAN")
for bits, rows, lanes, external, internal in summary:
    print(f"{bits:5d} {rows:5d} {lanes:5d} {external:9.2f}x {internal:18.2f}x")
print(f"Raw samples: {destination}")
