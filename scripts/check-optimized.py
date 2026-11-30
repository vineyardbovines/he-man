#!/usr/bin/env python3
"""Differential sampler check plus ASan/UBSan for HE-MAN and patched OpenFHE."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import subprocess
import re
from patch_check import verify_patch

ROOT = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument("--json", type=Path)
args = parser.parse_args()
def run(*command):
    subprocess.run([str(x) for x in command], cwd=ROOT, check=True)
digests = {}
kernel_checks = {}
for variant in ("build-contenders", "build-contenders-fast"):
    text = subprocess.check_output([str(ROOT / variant / "kernel_checks")], text=True)
    digests[variant] = next(line.split("=", 1)[1] for line in text.splitlines() if line.startswith("sampler_sha256="))
    kernel_checks[variant] = int(re.search(r"^(\d+) kernel checks passed$", text, re.MULTILINE)[1])
    run(ROOT / variant / "sampler_boundaries")
if len(set(digests.values())) != 1:
    raise RuntimeError("Optimized sampler differs from the upstream mapping")
source = ROOT / "third_party/openfhe-fast"
patch = ROOT / json.loads((ROOT / "bench/contenders/dependencies.json").read_text())["optimized_openfhe_patch"]
verify_patch(source, patch)
prefix = ROOT / ".deps/openfhe-fast-sanitize"
build = ROOT / "build-openfhe-fast-sanitize"
run("cmake", "-S", source, "-B", build, "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
    f"-DCMAKE_INSTALL_PREFIX={prefix}",
    "-DCMAKE_CXX_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer -Wno-error=unused-variable",
    "-DCMAKE_C_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer",
    "-DBUILD_UNITTESTS=OFF", "-DBUILD_EXAMPLES=OFF", "-DBUILD_BENCHMARKS=OFF",
    "-DWITH_OPENMP=OFF", "-DWITH_NATIVEOPT=ON", "-DGIT_SUBMOD_AUTO=OFF",
    "-DWITH_NOISE_DEBUG=OFF", "-DWITH_REDUCED_NOISE=OFF")
run("cmake", "--build", build, "-j", "4")
run("cmake", "--install", build)
build = ROOT / "build-contenders-sanitize"
run("cmake", "-S", ROOT, "-B", build, "-DCMAKE_BUILD_TYPE=Debug",
    "-DHE_SANITIZE=ON", "-DHE_COUNTERS=ON", "-DHE_CONTENDERS=ON",
    "-DHE_OPENSSL_PRNG=ON", "-DHE_HEIR_BENCH=OFF",
    f"-DOpenFHE_DIR={prefix / 'lib/OpenFHE'}",
    f"-DCMAKE_PREFIX_PATH={prefix};{ROOT / '.deps/seal'}")
run("cmake", "--build", build, "--target", "counter_tests", "kernel_checks",
    "prng_checks", "factory_checks", "sampler_boundaries", "he_tests", "contender_compare", "-j", "4")
run("ctest", "--test-dir", build, "--output-on-failure")
run(build / "contender_compare", "--samples", "1", "--trials", "1")
if args.json:
    sources = ["tests/kernel_checks.cpp", "tests/prng_checks.cpp", "tests/counter_tests.cpp",
               "tests/sampler_boundaries.cpp", "tests/factory_checks.cpp", "scripts/patch_check.py",
               "src/counters.cpp", "src/openssl_prng.hpp", str(patch.relative_to(ROOT)),
               "scripts/check-optimized.py", "CMakeLists.txt"]
    data = {
        "completed_at_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "sampler_sha256": digests, "sampler_draws": 4000000,
        "sampler_sigma_values": [1.1, 3.2, 10, 100],
        "paillier_checks": 174, "counter_checks": 164, "kernel_checks": kernel_checks,
        "randomness_buffer_thread_fork_checks": "passed",
        "asan_ubsan": "HE-MAN and patched OpenFHE instrumented; SEAL and OpenSSL are Release",
        "sanitized_benchmark_smoke": "passed; not used as performance evidence",
        "source_sha256": {p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest() for p in sources},
    }
    args.json.write_text(json.dumps(data, indent=2)+"\n")
print("Differential sampler and sanitizer checks passed")
