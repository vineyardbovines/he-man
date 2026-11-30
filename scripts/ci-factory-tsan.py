#!/usr/bin/env python3
"""Linux TSan regression for the actual patched OpenFHE factory translation unit."""
import argparse
import json
import os
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--work-dir", type=Path, default=ROOT / "build-ci")
args = parser.parse_args()
work = args.work_dir.resolve()
artifacts = work / "artifacts"
artifacts.mkdir(parents=True, exist_ok=True)
prefix = work / "install-optimized"
binary = work / "factory-tsan"
report = {"passed": False, "race_runs": 0,
          "instrumentation": "factory_checks.cpp and production distributiongenerator.cpp; remaining OpenFHE is Release"}
report_path = artifacts / "factory-tsan.json"
report_path.write_text(json.dumps(report, indent=2) + "\n")
env = os.environ | {"TSAN_OPTIONS": "halt_on_error=1"}
try:
    with (artifacts / "factory-tsan.log").open("w") as log:
        def run(*command):
            argv = [str(part) for part in command]
            log.write("+ " + " ".join(argv) + "\n")
            log.flush()
            subprocess.run(argv, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT,
                           check=True, timeout=120)
        run("clang++-18", "-std=c++20", "-fsanitize=thread", "-g", "-O1", "-pthread",
            ROOT / "tests/factory_checks.cpp",
            work / "source-optimized/src/core/lib/math/distributiongenerator.cpp",
            "-I", prefix / "include/openfhe/core", "-I", prefix / "include/openfhe",
            "-L", prefix / "lib", f"-Wl,-rpath,{prefix / 'lib'}", "-lOPENFHEcore", "-o", binary)
        for mode in ("early", "late"):
            run(binary, mode)
        for _ in range(30):
            run(binary, "race")
            report["race_runs"] += 1
    report["passed"] = True
finally:
    report_path.write_text(json.dumps(report, indent=2) + "\n")
    print((artifacts / "factory-tsan.log").read_text())
