#!/usr/bin/env python3
"""Build pinned baselines and an isolated, patched OpenFHE. No global installs."""
import json
from pathlib import Path
import platform
import subprocess
import sys
from patch_check import verify_patch

ROOT = Path(__file__).resolve().parent.parent
lock = json.loads((ROOT / "bench/contenders/dependencies.json").read_text())
if platform.system() != "Darwin" or platform.machine() != "arm64":
    raise SystemExit("This benchmark setup currently targets macOS arm64.")
def run(*args):
    subprocess.run([str(x) for x in args], cwd=ROOT, check=True)
def output(*args):
    return subprocess.check_output([str(x) for x in args], cwd=ROOT, text=True).strip()
def clone(name, metadata):
    source = ROOT / "third_party" / name
    if not (source / ".git").exists():
        run("git", "clone", "--depth", "1", "--branch", metadata["tag"], metadata["url"], source)
    if output("git", "-C", source, "rev-parse", "HEAD") != metadata["revision"]:
        raise RuntimeError(f"{name} revision differs from the lock")
    return source

run(sys.executable, ROOT / "scripts/setup-heir.py")
for name in ("seal", "swift-he"):
    source = clone(name, lock[name])
    if output("git", "-C", source, "status", "--porcelain"):
        raise RuntimeError(f"{name} must be unmodified")
run("cmake", "-S", ROOT / "third_party/seal", "-B", ROOT / "build-seal",
    "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_CXX_FLAGS=-mcpu=native",
    f"-DCMAKE_INSTALL_PREFIX={ROOT / '.deps/seal'}", "-DSEAL_BUILD_DEPS=OFF",
    "-DSEAL_USE_MSGSL=OFF", "-DSEAL_USE_ZLIB=OFF", "-DSEAL_USE_ZSTD=OFF",
    "-DSEAL_USE_INTEL_HEXL=OFF", "-DSEAL_USE_GAUSSIAN_NOISE=OFF",
    "-DSEAL_BUILD_TESTS=OFF", "-DSEAL_BUILD_EXAMPLES=OFF", "-DSEAL_BUILD_BENCH=OFF")
run("cmake", "--build", ROOT / "build-seal", "-j", "4")
run("cmake", "--install", ROOT / "build-seal")

fast = ROOT / "third_party/openfhe-fast"
if not (fast / ".git").exists():
    run("git", "clone", "--no-hardlinks", ROOT / "third_party/openfhe", fast)
if output("git", "-C", fast, "rev-parse", "HEAD") != lock["openfhe_base_revision"]:
    raise RuntimeError("Optimized OpenFHE has the wrong base revision")
patch = ROOT / lock["optimized_openfhe_patch"]
diff = output("git", "-C", fast, "diff", "HEAD")
if not diff:
    run("git", "-C", fast, "apply", "--check", patch)
    run("git", "-C", fast, "apply", patch)
verify_patch(fast, patch)
run("git", "-C", fast, "submodule", "update", "--init", "--depth", "1", "third-party/cereal")
run("cmake", "-S", fast, "-B", ROOT / "build-openfhe-fast",
    "-DCMAKE_CXX_FLAGS=-Wno-error=unused-variable",
    "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={ROOT / '.deps/openfhe-fast'}",
    "-DBUILD_UNITTESTS=OFF", "-DBUILD_EXAMPLES=OFF", "-DBUILD_BENCHMARKS=OFF",
    "-DWITH_OPENMP=OFF", "-DWITH_NATIVEOPT=ON", "-DGIT_SUBMOD_AUTO=OFF",
    "-DWITH_NOISE_DEBUG=OFF", "-DWITH_REDUCED_NOISE=OFF")
run("cmake", "--build", ROOT / "build-openfhe-fast", "-j", "4")
run("cmake", "--install", ROOT / "build-openfhe-fast")
run("swift", "build", "--package-path", ROOT / "bench/contenders/apple",
    "--scratch-path", ROOT / "build-swift-he", "--force-resolved-versions",
    "-c", "release", "--product", "apple_compare")
for optimized in (False, True):
    build = ROOT / ("build-contenders-fast" if optimized else "build-contenders")
    fhe = ROOT / (".deps/openfhe-fast" if optimized else ".deps/openfhe")
    run("cmake", "-S", ROOT, "-B", build, "-DCMAKE_BUILD_TYPE=Release",
        "-DHE_COUNTERS=ON", "-DHE_CONTENDERS=ON", "-DHE_HEIR_BENCH=OFF",
        "-DHE_SANITIZE=OFF", f"-DHE_OPENSSL_PRNG={'ON' if optimized else 'OFF'}",
        f"-DOpenFHE_DIR={fhe / 'lib/OpenFHE'}",
        f"-DCMAKE_PREFIX_PATH={fhe};{ROOT / '.deps/seal'}")
    run("cmake", "--build", build, "-j", "4")
    run("ctest", "--test-dir", build, "--output-on-failure")
