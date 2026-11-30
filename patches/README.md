# OpenFHE baseline and local RNG changes

The current baseline is OpenFHE **dev**, pinned to
[4dccf55202810278186b86e23f95a110e274ab14](https://github.com/openfheorg/openfhe-development/commit/4dccf55202810278186b86e23f95a110e274ab14).
It still reports package version 1.6.1; the commit in the dependency locks, not
that version string or the moving dev branch, identifies the measured source.
Installers fetch the exact commit and reject a different or dirty checkout.

## What comes from upstream

This dev revision already removes redundant STANDARD BFV encryption transforms,
rewrites the Gaussian inversion path with a 16-entry prefix, and adds other
arithmetic, packing, and ternary-sampling improvements. Those are upstream
changes. HE-MAN no longer applies its older transform or Gaussian patches.

Both benchmark variants start at this same commit. The upstream variant uses
OpenFHE's default BLAKE2 engine. The local variant adds the synchronized factory
hook and supplies the OpenSSL adapter described below. The comparison therefore
measures what the adapter adds to current upstream, rather than counting fixes
already present in dev as a local advantage.

The pinned dev source has an OpenMP-only variable in CiphertextImpl::Clone that
is unused when OpenMP is disabled. Both builds use -Wno-error=unused-variable:
the warning remains visible, other warnings remain errors, and no upstream
arithmetic is changed to work around it. OpenMP, debug noise, and reduced noise
remain disabled. The usual security parameter selection remains enabled.

## The local patch

[openfhe-rng-factory.patch](openfhe-rng-factory.patch) only adds a statically linked
PRNG factory API and synchronizes factory selection. Registration, default
initialization and first-use selection share one mutex. Selection is immutable:
late conflicting registration throws and cannot leave threads using different
providers. Factory callbacks run outside the lock. Registration must precede
other OpenFHE randomness use.

The patch does not modify the dev sampler, polynomial arithmetic, noise settings,
or BFV security parameters. OpenFHE's original license is retained alongside it.

## Buffered private randomness

HE-MAN's optional HE_OPENSSL_PRNG build supplies a thread-local engine. It buffers
16 KiB through RAND_get0_private and EVP_RAND_generate at a requested 256-bit
strength, bypassing the legacy process-wide RAND_METHOD override in
RAND_priv_bytes_ex. It uses an established DRBG, not a new cipher or seed scheme.
Consumed words are cleared, remaining output is cleansed at destruction, and
errors throw. Refills remain inside normal encryption timing.

On Linux, the buffer and a validity marker occupy a private anonymous mapping
marked [MADV_WIPEONFORK](https://man7.org/linux/man-pages/man2/madvise.2.html).
The kernel clears both in the child before child code executes, including any
earlier-registered fork handler. Each draw checks the marker; a zero marker
invalidates the inherited cursor and forces a fresh DRBG refill. The wipe setting
persists into grandchildren. No atfork hook or once-flag is installed.

If the kernel/header lacks this facility, mmap fails, or madvise rejects it, the
engine uses per-draw PID checking instead. This fallback preserves the inherited
buffer checks. It is also the current macOS path. The optimization changes buffer
management only: it does not reuse randomizers or ciphertexts.

## Fork and startup contract

Continued child-side use requires a single-threaded or quiescent fork, with no
concurrent OpenSSL, OpenFHE, or runtime initialization activity. If other threads
may be active, the child must exec before using these APIs. Buffer invalidation
does not unlock inherited OpenSSL/runtime locks or make RNG, allocation, or C++
operations async-signal-safe. Tests join workers before forking and use child
watchdogs. Active-thread child-side RNG calls are outside the supported contract.

The first KeyPair::generate selects the OpenSSL factory before context/key
creation. Initialize HE-MAN before workers and before unrelated OpenFHE
randomness operations. randomness_backend reports compiled configuration;
successful key generation establishes that registration was accepted.

## Regression coverage

- Four million deterministic Gaussian draws compare the local build with the
  unmodified pinned dev build. The test stream is never registered for encryption.
- Production GenerateInt(PRNG&) is checked against standard-library conversion
  and full lower_bound over actual CDFs, near floating-point/conversion boundaries,
  and on crafted exact thresholds, duplicate plateaus, and short/empty tables.
  Public Karney dispatch is exercised at sigma 300, 301 and 1000.
- BFV tests cover public/secret-key encryption, STANDARD/EXTENDED modes,
  addition/multiplication, exact per-polynomial transform round trips, 20–60-bit
  moduli, four multiplication techniques, and supported reduced-level inputs.
- RNG tests cover refills, threads, an early child handler, child construction,
  repeated forks, grandchildren, and deterministic legacy OpenSSL overrides.
  Forced PID mode and a link-time madvise failure exercise fallback behavior.
  Linux CI also requires the kernel-wiped path to be available on its runner.
- Factory tests cover early, late and concurrent registration, including a
  focused ThreadSanitizer run of the production factory translation unit.

These are correctness/integration checks, not a cryptographic audit. The sampler
is not constant-time, and the runtime fork contract remains deliberately narrow.
