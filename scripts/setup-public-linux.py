#!/usr/bin/env python3
"""Build the pinned public-key comparison on Linux, after correctness checks."""
import argparse
import json
from pathlib import Path
import platform
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--work-dir", type=Path, default=ROOT / "build-ci-linux-release")
parser.add_argument("--jobs", type=int, default=2)
args = parser.parse_args()
if platform.system() != "Linux":
    parser.error("Use setup-contenders.py for the macOS benchmark toolchain")
if not 1 <= args.jobs <= 32:
    parser.error("jobs must be 1..32")
work = args.work_dir.resolve()
def run(*command):
    subprocess.run([str(x) for x in command], cwd=ROOT, check=True)
def git(source, *command):
    return subprocess.check_output(["git", "-C", str(source), *command], text=True).strip()

run(sys.executable, ROOT / "scripts/ci-check.py", "--work-dir", work, "--jobs", args.jobs)
lock = json.loads((ROOT / "bench/contenders/dependencies.json").read_text())["seal"]
source = ROOT / "third_party/seal"
if not (source / ".git").exists():
    run("git", "clone", "--depth", "1", "--branch", lock["tag"], lock["url"], source)
if git(source, "rev-parse", "HEAD") != lock["revision"] or git(source, "status", "--porcelain"):
    raise RuntimeError("SEAL must match its clean pinned revision")
prefix = work / "install-seal"
run("cmake", "-S", source, "-B", work / "seal", "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
    f"-DCMAKE_INSTALL_PREFIX={prefix}", "-DSEAL_BUILD_DEPS=OFF", "-DSEAL_USE_MSGSL=OFF",
    "-DSEAL_USE_ZLIB=OFF", "-DSEAL_USE_ZSTD=OFF", "-DSEAL_USE_INTEL_HEXL=OFF",
    "-DSEAL_USE_GAUSSIAN_NOISE=OFF", "-DSEAL_BUILD_TESTS=OFF", "-DSEAL_BUILD_EXAMPLES=OFF",
    "-DSEAL_BUILD_BENCH=OFF")
run("cmake", "--build", work / "seal", "--parallel", args.jobs)
run("cmake", "--install", work / "seal")
for variant in ("upstream", "optimized"):
    fhe = work / f"install-{variant}"
    build = work / f"project-{variant}"
    run("cmake", "-S", ROOT, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
        "-DHE_COUNTERS=ON", "-DHE_CONTENDERS=ON", "-DHE_HEIR_BENCH=OFF", "-DHE_SANITIZE=OFF",
        f"-DHE_OPENSSL_PRNG={'ON' if variant == 'optimized' else 'OFF'}",
        f"-DOpenFHE_DIR={fhe / 'lib/OpenFHE'}", f"-DCMAKE_PREFIX_PATH={fhe};{prefix}")
    run("cmake", "--build", build, "--target", "contender_compare", "--parallel", args.jobs)
print("Ready: python3 scripts/benchmark-contenders.py --linux-work-dir", work)
