# Grayskull

Grayskull is a BFV public-key encryptor specialized for the one ring HE-MAN's
counters use: ring dimension 2,048 with a single 54-bit prime. It reimplements
OpenFHE's `Encrypt` for that ring. Starting each encryption at the same random-stream
offset, its ciphertexts are byte-for-byte identical to OpenFHE's. The recorded
benchmark is 2.6× faster.
This is a per-call guarantee; sequential PRNG state is not preserved.

| | OpenFHE | Grayskull | Speedup |
|---|---:|---:|---:|
| One encryption, 2,048 counters | 79.4 µs | 30.3 µs | 2.6× |
| `bard`: 112,710 encryptions plus summation, 12 threads | 1.31 s | 0.39 s | 3.4× |

Measured on an Apple M4 Pro. Both encryptors draw randomness from OpenSSL's
private DRBG.

## Usage

Grayskull is enabled by default (`HE_GRAYSKULL`). The counter API uses it whenever
OpenFHE selects Grayskull's ring, and falls back to OpenFHE's `Encrypt` otherwise.
`PublicKey::statistics().grayskull` reports which encryptor a key uses.

Grayskull refuses any other configuration. Its constructor checks the ring size,
prime count, plaintext modulus, encryption mode, secret and noise distributions,
and its scaling constants against OpenFHE's, and throws if any differ. It also
encodes a nonzero unit slot through OpenFHE and compares its coefficients with
Grayskull's plaintext transform. This checks OpenFHE's process-wide packing cache,
which can contain a custom root absent from the context's encoding parameters.
A different cached transform is rejected, allowing the counter API to fall back
to OpenFHE. Configure packing before constructing encryptors and keep that global
cache unchanged while they or their ciphertexts are in use.

## Testing

`grayskull_tests` (part of `ctest` in OpenSSL builds) replays the same
deterministic random stream through OpenFHE and Grayskull, then compares the two
ciphertexts using OpenFHE's own binary serialization:

```
ok:   Gaussian: 4008832 word pairs sample exactly as OpenFHE does (table and exact paths; 25 of 4096 buckets use the exact path)
ok:   2000/2000 NEON inverse transforms mod t match the scalar one
ok:   300/300 Grayskull ciphertexts serialize to exactly OpenFHE's bytes
ok:   300/300 decrypt correctly with OpenFHE
ok:   40/40 byte-identical with t=65537 (NEON inverse)
ok:   40/40 byte-identical with t=65537 (NEON inverse)
ok:   40/40 byte-identical with t=17367041 (scalar inverse)
ok:   40/40 byte-identical with t=5308417 (NEON inverse)
ok:   Grayskull + OpenFHE ciphertexts sum correctly
ok:   refuses a larger ring (16-bit inputs, 32,768 terms)
ok:   refuses a two-prime modulus
ok: grayskull is OpenFHE, byte for byte
```

Byte comparison is stricter than checking decryption. Three deliberately broken
versions of Grayskull were run through the same test:

| Change | Decrypts correctly | Byte-identical |
|---|---:|---:|
| Ternary values mapped to {0, 1, −1} instead of {−1, 0, 1} | 300/300 | 0/300 |
| Gaussian sampler reads its two random words in the wrong order | 300/300 | 0/300 |
| Plaintext encoded with the inverse root of unity | 0/300 | 0/300 |

The first two still decrypt correctly but no longer follow OpenFHE's deterministic
mapping from random words to ciphertexts. Only the byte comparison detects them;
a different mapping alone does not establish a different probability distribution.

Additional regressions install an alternate primitive root in the process-wide
packing cache without changing the context, require Grayskull to reject it, check
OpenFHE fallback decryption, and then restore the default cache. A two-encryption
replay test checks the scope described below without reseeding between calls.

## Implementation

All of these preserve OpenFHE's output exactly:

- **Fixed ring.** With the ring size and prime known in advance, there are no RNS
  loops, polynomial objects or heap allocations.
- **Fused transforms.** An encryption needs three forward NTTs, which share
  twiddle factors and run in a single loop.
- **One transform fewer.** OpenFHE transforms the noise and the message
  separately. The NTT is linear, so Grayskull transforms their sum instead.
- **Deferred reduction.** With a 54-bit prime, values stay below 23q < 2^59
  through all 11 NTT stages, so no butterfly needs a conditional subtraction.
- **Gaussian lookup table.** OpenFHE's sampler is monotone in its 64-bit random
  word on each side of ½. Any range of words whose endpoints produce the same
  sample produces that sample throughout. A 4 KiB table covers 4,071 of 4,096
  ranges; the remaining 25 use the exact sampler.
- **NEON for the plaintext transform.** The plaintext modulus is 23 bits, so its
  inverse NTT runs in four 32-bit lanes (6.2 µs to 2.0 µs).
- **Branchless sampling.** Mispredicted branches on random data were the largest
  cost in an earlier version. Masked arithmetic cut sampling from 17 µs to 7 µs.

## bard

`bard` word-counts the complete works of Shakespeare under encryption. Each of the
112,710 lines encrypts its own counts over the 2,048 most common words, a server
sums the ciphertexts without the key, and the total is decrypted once and checked
against a plaintext count.

```
$ grayskull/fetch-bard.sh
$ ./build/bard --race
the complete works: 112,710 lines, 887,277 words, 25,986 distinct; the 2,048-word vocabulary covers 86.2779% of them
BFV, N=2048, one 54-bit prime, t=5308417, HEStd_128_classic, 131,072-term budget

112,710 lines encrypted one at a time and summed under encryption: 0.385677 s on 12 threads (292,239 ciphertexts/s)
decrypted total matches the plaintext count in 2048 of 2,048 words; 100 of 100 random single lines decrypt to their own counts
the same with OpenFHE's Encrypt: 1.31108 s (Grayskull is 3.39942x faster)

the server added 112,710 ciphertexts and learned nothing. the key holder learned:
  love        2,109
  death       869
  king        2,871
  fool        465
  blood       665
  wherefore   140
```

`fetch-bard.sh` downloads Project Gutenberg ebook #100 (the World Library edition,
via MIT OpenCourseWare) and checks its SHA-256. That edition's license does not
allow redistribution, so it is not committed. `bard` also reads the current
public-domain Gutenberg edition, plain or gzipped.

## Building

The tests, `grayskull_bench` and `bard` register their own random number
generator with OpenFHE, so they need the patched OpenFHE built by
`scripts/setup-contenders.py` (OpenFHE `dev` at 4dccf55 with HE-MAN's
`SetPRNGFactory` patch):

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DHE_COUNTERS=ON -DHE_OPENSSL_PRNG=ON \
  -DCMAKE_PREFIX_PATH="$PWD/.deps/openfhe-fast"
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/grayskull_bench
```

Grayskull itself uses only OpenFHE's public API.

## Limitations

- **Tied to one OpenFHE revision.** Byte identity holds for the pinned commit. If
  OpenFHE changes its sampling or encoding, `grayskull_tests` will fail.
- **Replay scope.** The per-call random-word buffer fetches 8,448 words at a time
  and discards unused words on destruction. OpenFHE consumes only the words it
  needs. Starting two sequences from one seed therefore matches the first
  ciphertext, but generally not the second. Aligning each call's starting stream
  offset restores byte identity. Switching between Grayskull and fallback does
  not preserve deterministic replay state. This does not reuse randomness or
  change the sampled distribution.
- **Randomness.** With the OpenSSL backend, each encryption reads its random words
  from OpenSSL's private DRBG into a buffer that is wiped afterwards; no state is
  kept between calls. Otherwise it draws from OpenFHE's own engine, exactly as
  `Encrypt` would.
- **Not constant-time.** As with OpenFHE's sampler, the Gaussian table lookup
  depends on secret random values and may leak through cache timing.
- **Not audited.**
