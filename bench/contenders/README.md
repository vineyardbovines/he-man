# Counter implementation comparison

This extends the HEIR comparison with Microsoft SEAL and Apple's Swift HE
library, then measures implementation changes in OpenFHE. It separates public-key
and secret-key encryption because Apple's pinned API offers only the latter.

## Reproduce

On macOS arm64 with CMake, pkg-config, GMP, OpenSSL Crypto, Python and Swift:

~~~sh
python3 scripts/setup-contenders.py
python3 scripts/benchmark-contenders.py
# Optional: instrument HE-MAN and the patched OpenFHE with ASan/UBSan.
python3 scripts/check-optimized.py
~~~

Setup pins SEAL 4.7.3 and Swift HE 1.0.7, retains Swift's transitive Package.resolved,
and builds the pinned OpenFHE dev commit 4dccf55202810278186b86e23f95a110e274ab14,
which still reports package version 1.6.1. The local variant adds only
patches/openfhe-rng-factory.patch; the BFV and Gaussian improvements are upstream.
Dependencies are installed only under .deps. Existing baseline OpenFHE remains
unmodified. The setup script also runs the correctness checks.

SEAL and OpenFHE are Release builds with native CPU optimization. OpenFHE's
OpenMP, noise-debug and reduced-noise options are off. SEAL retains its default
centered-binomial error sampler; OpenFHE retains its Gaussian distribution.
Both use their 128-bit classical security parameter checks. This is a comparison
at the same nominal security target, not identical distributions or a proof of
equivalent security. Apple's build enables the cross-module optimization its
documentation requires.

For the public-key track on Linux, install the dependencies in [CI setup](../../docs/ci.md), then:

~~~sh
CC=gcc CXX=g++ python3 scripts/setup-public-linux.py --work-dir build-public-linux
python3 scripts/benchmark-contenders.py --linux-work-dir build-public-linux
~~~

Linux uses the CI build profile: OpenFHE native CPU tuning is off, while SEAL
retains its default intrinsics detection. No Swift or HEIR toolchain is needed.
Use a fresh work directory when changing the dependency pin. For an existing
macOS checkout, retain or move the old OpenFHE source/install/build directories
before setup; the installer refuses to overwrite a mismatched checkout.

## Public-key track

Nine workloads: 8, 32 and 128 independently encrypted contributors, each supplying
64, 1,024 or 2,048 unsigned 16-bit counters. The evaluator returns their exact
lane-wise sum. It never combines contributors' plaintexts.

Each workload has two paired runs:

- HE-MAN with upstream OpenFHE versus unmodified SEAL.
- HE-MAN with the optimized OpenFHE backend and OpenSSL private DRBG versus the
  same unmodified SEAL.

Both use BFV with N=2,048, one 54-bit ciphertext modulus prime, and the same prime
plaintext modulus, chosen above twice the largest legal sum. OpenFHE automatically
selects N and the required modulus length from the declared addition budget and
HEStd_128_classic. SEAL accepts the matched dimensions with sec_level_type::tc128.
The primes need not be numerically identical across libraries.

SEAL's public-key encryptor receives no secret key. Fresh randomness is generated
for every encryption. The optimized backend preserves the Gaussian sampler's
mapping; its PRNG provider uses buffered OpenSSL private DRBG output. Refills are
included in encryption timing. No secret-key encryption is substituted into this
track.

The default run uses five independent key trials and eleven samples per path per
key. Within a process, HE-MAN and SEAL execution order rotates by sample/key.
Upstream/optimized process order alternates by workload. The SEAL measurement in
each optimized process is the paired reference used for reported speedups.

## Symmetric track

Apple's supported encryption function takes a secret key. This track compares
that API against SEAL's actual encrypt_symmetric function, on the same nine input
shapes. Both use N=2,048, the same 41-bit ciphertext prime, and the same plaintext
prime. Apple enforces its quantum128 parameter check; SEAL's tc128 check remains
enabled. The selected N and q also satisfy Apple's stricter bound for both paths.
This is a separate category from the public-key table.

An initial N=4,096 / 54-bit exploratory configuration was superseded by this
smaller symmetric configuration. Local-only noise-budget checks cover boundary
inputs; observed margins are recorded. They are correctness diagnostics, not a
decryption-failure probability proof, and are never sent to an evaluator.

The symmetric executables run sequentially, SEAL then Apple, with five independent
keys and eleven samples each. Their timing is less tightly paired than the C++
public-key comparison; do not interpret small differences as significant.

## Measurements and evidence

The end-to-end timer includes encoding, encryption, accumulation, decryption,
decoding, allocations and local ciphertext cleanup. Context/key setup is recorded
separately. Compilation, serialization and transport are excluded. All sums use
an independent accumulator; input ciphertexts are preserved.

The input matrix changes each sample using the same portable deterministic test
generator in C++ and Swift. This generator is not used for cryptographic
randomness. All-zero, all-maximum and alternating-boundary inputs are checked
outside timing on every path/key, followed by a random warmup. Every timed result
is checked against plaintext.

The [current sweep](../../results/grayskull-mac-2026-11-29/README.md) records the
results. Both OpenFHE paths use the same dev commit, with the factory hook and
OpenSSL adapter as the only local changes. Source and library hashes and build
caches in each result identify the measured revisions and configurations.

Each full sweep has 1,980 timed public-key outputs and 990 timed symmetric outputs
(Linux runs only the public track).
JSON records raw arrays, per-key medians, source and library hashes, parameter
choices, noise diagnostics, compiler versions and machine metadata. Raw arrays
are key-trial-major. Speedup is the median of the per-key SEAL/HE-MAN ratios;
tables of milliseconds use pooled sample medians. Neither CPU frequency nor
affinity is locked.

The current dev Mac sweep's smallest observed symmetric boundary noise margin was 8.47 bits.
The patched OpenFHE implementation and HE-MAN also pass instrumented ASan/UBSan
checks. The test script compares baseline/optimized sampler digests automatically;
its sanitized smoke timings are excluded from the performance tables.

This measures the named builds on one machine. It does not establish a universal
HE speed record or cover every tuned implementation. HEIR can use the optimized
OpenFHE backend too. See patches/README.md for the implementation changes and
their regression checks.
