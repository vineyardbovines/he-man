# HE-MAN versus HEIR-generated BGV

This is the initial comparison, where HEIR beat our Paillier path. The subsequent
[BFV counter experiment](counters.md) retains that result and compares the new
counter API against both default and equally tuned HEIR-generated BFV.

This compares an exact sum of independently encrypted 16-bit counter vectors.
HEIR compiles a function with a separate secret argument for each contributor.
It does not combine different contributors' plaintexts before encryption.

## Reproduce

The pinned compiler binaries target macOS arm64. The setup script verifies their
SHA-256 hashes and builds the pinned OpenFHE dev commit in dependencies.json
(currently 4dccf552, package version 1.6.1) with native optimization and OpenMP
disabled. It does not install anything globally. The initial measurements below
used the older v1.6.1 release revision; their recorded metadata remains unchanged.

~~~sh
python3 scripts/setup-heir.py
python3 scripts/benchmark-heir.py
~~~

The runner compiles and benchmarks 32 × 64 and 128 × 64 input matrices. Defaults
are three independent key trials and nine samples per implementation per key.
Every execution uses fresh randomized encryptions. Intermediate IR, generated
C++, compiler arguments, hashes, and compilation timings are retained.

The compiler is the dated HEIR nightly-2026.11.29. Its published tag resolves to
the source revision in dependencies.json. OpenFHE 1.6.1 is newer than the 1.4.2
dependency in HEIR's Bazel configuration; the generated public API compiled and
passed all checks against 1.6.1 without edits to generated C++.

## What is compared

- HE-MAN: 3072-bit Paillier, OpenSSL constant-time exponentiation, one packed
  ciphertext per contributor.
- HEIR → OpenFHE BGV: actual generated encryption, evaluation, decryption, and
  context setup code.
- Direct OpenFHE BGV: a short native implementation using the exact same BGV
  context, parameters, and key as HEIR. It sums ciphertexts sequentially in place.

Each case has the same logical inputs, exact output, and contributor count.
HE-MAN's packing budget equals that count. For BGV, the generator selects a prime
plaintext modulus greater than twice the largest legal sum, so positive results
survive centered signed decoding. The modulus is 1 modulo 65536 for batching.
The selected ring dimension is checked for compatibility at runtime.

OpenFHE's HEStd_128_classic security selection is enabled and checked at runtime;
we do not force a ring dimension or use HEStd_NotSet. Paillier's 3072-bit modulus
uses the conventional factoring-based 128-bit classical target. NIST's
[comparable-strength table](https://nvlpubs.nist.gov/nistpubs/SpecialPublications/NIST.SP.800-57pt1r5.pdf)
is for integer-factorization cryptography such as RSA; it is not a certification
or exact security-equivalence proof for our Paillier implementation. This is a
classical-security comparison, not a claim of equal post-quantum protection.

## Timing and correctness

The end-to-end timer includes encoding/packing, public-key encryption of every
contributor, encrypted aggregation, decryption, decoding, allocations, and local
ciphertext cleanup. Key/context setup is timed separately. Compilation and
transport are excluded. Implementation order rotates across samples and keys.
CPU frequency and core affinity are not locked.

HEIR emits a balanced tree of destructive EvalAddInPlace calls. The harness
never reuses those ciphertexts for another reduction. The direct BGV path also
consumes its fresh inputs. We report actual fresh-batch aggregation latency,
without repeatedly accumulating into already-mutated ciphertexts.

HEIR's generated packing repeats the logical vector across part of its slot
space; the direct implementation fills only the requested leading slots.
Both return the same logical counters. Generated packing work stays inside the
timer. The direct implementation is a useful native baseline, not a claim of
exhaustive OpenFHE tuning.

For every key trial and every implementation, untimed checks verify all-zero and
all-65535 inputs. Random-input results are checked after every timed sample.
Raw arrays are trial-major; each samples_per_key block belongs to one fresh key.
Per-key medians and speedup ratios are stored alongside pooled samples.

The Paillier raw ciphertext size and BGV native coefficient storage are recorded
as different metrics. They are not a serialized network-byte comparison.
The BGV figure excludes container, key, and context overhead.

## Scope

The one-counter workload hits a compiler decode limitation, documented in
[known-limitations.md](known-limitations.md). It has no reported timing.
These results cover this BGV backend and two bounded-sum shapes on one machine.
They do not measure all HEIR backends, all FHE operations, or the best possible
lattice parameters.

HEIR's license is included in HEIR-LICENSE alongside its emitted boilerplate.
The generated files are compiler output; our adapter and benchmark harness are
separate files.
