#!/usr/bin/env python3
"""Portable correctness CI: plain Paillier, upstream BFV, and optimized BFV."""
import argparse
import datetime
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent.parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--work-dir", type=Path, default=ROOT / "build-ci")
    parser.add_argument("--sanitize", action="store_true")
    parser.add_argument("--jobs", type=int, default=2)
    args = parser.parse_args()
    if not 1 <= args.jobs <= 32:
        parser.error("jobs must be 1..32")
    work = args.work_dir.resolve()
    artifacts = work / "artifacts"
    artifacts.mkdir(parents=True, exist_ok=True)
    # Never leave a stale passing report after a failed rerun.
    report = {
        "passed": False, "platform": platform.platform(), "machine": platform.machine(),
        "sanitizers": args.sanitize, "kernel_digests": {},
        "started_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
    }
    (artifacts / "report.json").write_text(json.dumps(report, indent=2) + "\n")
    command_number = 0
    env = os.environ.copy()
    if args.sanitize:
        env.setdefault("ASAN_OPTIONS", "detect_leaks=1:halt_on_error=1")
        env.setdefault("UBSAN_OPTIONS", "halt_on_error=1:print_stacktrace=1")

    def run(*command, extra_env=None):
        nonlocal command_number
        command_number += 1
        argv = [str(part) for part in command]
        print("+ " + shlex.join(argv), flush=True)
        with (artifacts / f"{command_number:03d}.log").open("w") as log:
            log.write(shlex.join(argv) + "\n")
            process = subprocess.Popen(argv, cwd=ROOT, env=env | (extra_env or {}),
                                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            output = []
            for line in process.stdout:
                print(line, end="", flush=True)
                log.write(line)
                log.flush()
                output.append(line)
            status = process.wait()
        if status:
            raise subprocess.CalledProcessError(status, argv)
        return "".join(output).strip()

    def git(source, *command, **kwargs):
        return run("git", "-C", source, *command, **kwargs)

    def configure_project(build, prefix=None, optimized=False):
        run("cmake", "-S", ROOT, "-B", build, "-G", "Ninja",
            f"-DCMAKE_BUILD_TYPE={'Debug' if args.sanitize else 'Release'}",
            f"-DHE_SANITIZE={'ON' if args.sanitize else 'OFF'}",
            f"-DHE_COUNTERS={'ON' if prefix else 'OFF'}",
            f"-DHE_OPENSSL_PRNG={'ON' if optimized else 'OFF'}",
            "-DHE_CONTENDERS=OFF", "-DHE_HEIR_BENCH=OFF", "-DHE_EXTERNAL_BENCH=OFF",
            *([f"-DCMAKE_PREFIX_PATH={prefix}", f"-DOpenFHE_DIR={prefix / 'lib/OpenFHE'}"] if prefix else []))
        run("cmake", "--build", build, "--parallel", args.jobs)
        run("ctest", "--test-dir", build, "--output-on-failure", "--no-tests=error", "--timeout", "180")

    try:
        lock = json.loads((ROOT / "bench/heir/dependencies.json").read_text())
        contenders = json.loads((ROOT / "bench/contenders/dependencies.json").read_text())
        revision = lock["openfhe_revision"]
        if contenders["openfhe_base_revision"] != revision:
            raise RuntimeError("OpenFHE dependency locks disagree")
        patch = ROOT / contenders["optimized_openfhe_patch"]
        sources = ["CMakeLists.txt", "scripts/ci-check.py", "include/counters.hpp", "src/counters.cpp",
                   "src/openssl_prng.hpp", "tests/kernel_checks.cpp", "tests/prng_checks.cpp",
                   "tests/sampler_boundaries.cpp", "tests/factory_checks.cpp",
                   "grayskull/grayskull.hpp", "grayskull/grayskull_tests.cpp",
                   str(patch.relative_to(ROOT))]
        report["source_sha256"] = {p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest() for p in sources}
        report["openfhe_revision"] = revision
        report["compiler"] = run(env.get("CXX", "c++"), "--version")
        report["openssl_version"] = run("pkg-config", "--modversion", "libcrypto")
        configure_project(work / "plain")

        upstream = work / "source-upstream"
        if not (upstream / ".git").exists():
            run("git", "init", upstream)
            git(upstream, "remote", "add", "origin", "https://github.com/openfheorg/openfhe-development.git")
            git(upstream, "fetch", "--depth", "1", "origin", revision)
            git(upstream, "checkout", "--detach", "FETCH_HEAD")
        if git(upstream, "rev-parse", "HEAD") != revision:
            raise RuntimeError("Unexpected upstream OpenFHE revision")
        if git(upstream, "status", "--porcelain"):
            raise RuntimeError("CI upstream checkout must be clean")
        git(upstream, "submodule", "update", "--init", "--depth", "1", "third-party/cereal")

        for optimized in (False, True):
            variant = "optimized" if optimized else "upstream"
            source = work / f"source-{variant}"
            if optimized:
                if not (source / ".git").exists():
                    run("git", "clone", "--no-hardlinks", upstream, source)
                if git(source, "rev-parse", "HEAD") != revision:
                    raise RuntimeError("Unexpected optimized OpenFHE base")
                if not git(source, "diff", "HEAD"):
                    git(source, "apply", "--check", patch)
                    git(source, "apply", patch)
                git(source, "submodule", "update", "--init", "--depth", "1", "third-party/cereal")
                # Compare content against HEAD plus the patch using an isolated
                # index. Textual diff equality depends on Git's configured hash
                # abbreviation length and diff formatting.
                with tempfile.TemporaryDirectory(prefix="expected-index-", dir=work) as temp:
                    index_env = {"GIT_INDEX_FILE": str(Path(temp) / "index")}
                    git(source, "read-tree", "HEAD", extra_env=index_env)
                    git(source, "apply", "--cached", patch, extra_env=index_env)
                    git(source, "diff", "--exit-code", "--no-ext-diff", extra_env=index_env)
                if git(source, "ls-files", "--others", "--exclude-standard"):
                    raise RuntimeError("Unexpected files in optimized CI checkout")

            prefix = work / f"install-{variant}"
            build = work / f"openfhe-{variant}"
            flags = "-fsanitize=address,undefined -fno-omit-frame-pointer" if args.sanitize else ""
            run("cmake", "-S", source, "-B", build, "-G", "Ninja",
                f"-DCMAKE_INSTALL_PREFIX={prefix}", "-DCMAKE_BUILD_TYPE=RelWithDebInfo" if args.sanitize
                else "-DCMAKE_BUILD_TYPE=Release",
                f"-DCMAKE_C_FLAGS={flags}", f"-DCMAKE_CXX_FLAGS={flags} -Wno-error=unused-variable",
                "-DBUILD_UNITTESTS=OFF", "-DBUILD_EXAMPLES=OFF", "-DBUILD_BENCHMARKS=OFF",
                "-DWITH_OPENMP=OFF", "-DWITH_NATIVEOPT=OFF", "-DGIT_SUBMOD_AUTO=OFF",
                "-DWITH_NOISE_DEBUG=OFF", "-DWITH_REDUCED_NOISE=OFF")
            run("cmake", "--build", build, "--parallel", args.jobs)
            run("cmake", "--install", build)
            project = work / f"project-{variant}"
            configure_project(project, prefix, optimized)
            if optimized and platform.system() == "Linux":
                run(project / "prng_checks", "--require-wipe")
            result = run(project / "kernel_checks")
            digests = re.findall(r"^sampler_sha256=([0-9a-f]{64})$", result, re.MULTILINE)
            if len(digests) != 1:
                raise RuntimeError("Kernel check must emit exactly one sampler digest")
            report["kernel_digests"][variant] = digests[0]

        if report["kernel_digests"]["upstream"] != report["kernel_digests"]["optimized"]:
            raise RuntimeError("Optimized sampler differs from upstream")
        report["passed"] = True
        print("All CI checks passed; upstream and optimized sampler outputs match.", flush=True)
    except Exception as error:
        report["error"] = str(error)
        raise
    finally:
        report["completed_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
        (artifacts / "report.json").write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    main()
