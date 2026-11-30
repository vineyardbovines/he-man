# Correctness CI

The workflow runs on pushes, pull requests and manual dispatches:

- Ubuntu 24.04, GCC, Release.
- Ubuntu 24.04, Clang 18, AddressSanitizer and UndefinedBehaviorSanitizer.

Each job builds the plain Paillier configuration, then builds and tests the
counter API with upstream and patched OpenFHE. Kernel checks no longer require
the SEAL benchmark option. The optimized configuration also checks randomness
buffer refills, threads, quiescent fork-handler ordering, child construction and
legacy RAND_METHOD overrides, repeated forks, grandchildren, forced PID fallback,
and a rejected madvise call. Linux CI requires MADV_WIPEONFORK to work as well.
Production sampler boundary tests and broader BFV
modulus/multiplication-technique cases run on both implementations.

After the Release suite, Clang 18 ThreadSanitizer checks early/late factory
selection and 30 concurrent registration/first-use runs. The test and production
distributiongenerator.cpp translation units are instrumented; the remaining
OpenFHE library is Release. This supplements the separate full ASan/UBSan build.

Both OpenFHE variants are compiled with the job's compiler and sanitizer flags.
Security parameter checks stay enabled; OpenMP, native CPU optimization and
debug/reduced noise are disabled. Disabling native optimization keeps the CI
build independent of a particular runner CPU. These runs are correctness checks,
not performance measurements.

The script compares the upstream and optimized sampler digests after four
million deterministic test draws in each executable. It compares within the
same compiler/platform rather than hardcoding the digest from the Mac benchmark.
The test stream is never used for encryption.

OpenFHE dev is pinned to 4dccf55202810278186b86e23f95a110e274ab14, together with
its submodule. The local patch only supplies synchronized RNG-factory selection;
arithmetic and Gaussian improvements come from this upstream revision. Installers
fetch the exact commit rather than following the moving dev branch. Both variants
use -Wno-error=unused-variable for the pin's OpenMP-only variable when OpenMP is
disabled; the warning stays visible. Patch verification compares file
contents through an isolated Git index, avoiding dependence on a user's Git
hash-abbreviation or diff-format settings. The patched source is built in the
job's own build directory.

The jobs require no HEIR compiler download, Apple Swift toolchain or SEAL build.
They use read-only repository permissions and commit-pinned GitHub actions.
Logs, CTest output and a JSON validation report are uploaded even on failure,
with 14-day retention. The jobs run independently, so a failure in one does not
cancel the other.

## Run the same checks locally

On Ubuntu:

~~~sh
sudo apt-get update
sudo apt-get install --yes --no-install-recommends \
  ca-certificates cmake ninja-build g++ clang-18 libclang-rt-18-dev git libgmp-dev libssl-dev pkg-config python3

CC=gcc CXX=g++ python3 scripts/ci-check.py --work-dir build-ci-gcc
python3 scripts/ci-factory-tsan.py --work-dir build-ci-gcc
CC=clang-18 CXX=clang++-18 python3 scripts/ci-check.py \
  --sanitize --work-dir build-ci-clang
~~~

Use a distinct work directory for each compiler/sanitizer configuration.
The script installs OpenFHE only inside that directory, leaves the benchmark
dependencies untouched, and writes its report under artifacts/report.json.
Its --jobs option controls compilation parallelism (default: 2).

To lint workflow edits with actionlint:

~~~sh
actionlint .github/workflows/ci.yml
~~~
