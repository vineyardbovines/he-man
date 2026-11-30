#!/usr/bin/env python3
"""Install pinned benchmark dependencies locally, without a global install."""
import hashlib
import json
import os
from pathlib import Path
import platform
import subprocess
import urllib.request

ROOT = Path(__file__).resolve().parent.parent
lock = json.loads((ROOT / "bench/heir/dependencies.json").read_text())
if platform.system() != "Darwin" or platform.machine() != "arm64":
    raise SystemExit("This pinned binary bundle targets macOS arm64. Build HEIR for other platforms.")
tools = ROOT / ".tools"
tools.mkdir(exist_ok=True)
for name, metadata in lock["tools"].items():
    path = tools / name
    if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest() != metadata["sha256"]:
        partial = path.with_suffix(".download")
        urllib.request.urlretrieve(metadata["url"], partial)
        if hashlib.sha256(partial.read_bytes()).hexdigest() != metadata["sha256"]:
            raise RuntimeError(f"Digest mismatch: {name}")
        partial.replace(path)
    os.chmod(path, 0o755)

source = ROOT / "third_party/openfhe"
def run(*args):
    subprocess.run([str(a) for a in args], check=True)
if not (source / ".git").exists():
    run("git", "init", source)
    run("git", "-C", source, "remote", "add", "origin", "https://github.com/openfheorg/openfhe-development.git")
    run("git", "-C", source, "fetch", "--depth", "1", "origin", lock["openfhe_revision"])
    run("git", "-C", source, "checkout", "--detach", "FETCH_HEAD")
revision = subprocess.check_output(["git", "-C", str(source), "rev-parse", "HEAD"], text=True).strip()
dirty = subprocess.check_output(["git", "-C", str(source), "status", "--porcelain"], text=True).strip()
if revision != lock["openfhe_revision"] or dirty:
    raise RuntimeError("OpenFHE checkout must match the clean pinned revision")
run("git", "-C", source, "submodule", "update", "--init", "--depth", "1", "third-party/cereal")
run("cmake", "-S", source, "-B", ROOT / "build-openfhe", "-DCMAKE_BUILD_TYPE=Release",
    "-DCMAKE_CXX_FLAGS=-Wno-error=unused-variable",
    f"-DCMAKE_INSTALL_PREFIX={ROOT / '.deps/openfhe'}", "-DBUILD_UNITTESTS=OFF",
    "-DBUILD_EXAMPLES=OFF", "-DBUILD_BENCHMARKS=OFF", "-DWITH_OPENMP=OFF",
    "-DWITH_NATIVEOPT=ON", "-DGIT_SUBMOD_AUTO=OFF", "-DWITH_NOISE_DEBUG=OFF",
    "-DWITH_REDUCED_NOISE=OFF")
run("cmake", "--build", ROOT / "build-openfhe", "-j", "6")
run("cmake", "--install", ROOT / "build-openfhe")
