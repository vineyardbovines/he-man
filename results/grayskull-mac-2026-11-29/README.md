# Grayskull: macOS ARM64

Measured November 29, 2026 on an Apple M4 Pro with `scripts/benchmark-contenders.py`,
OpenFHE commit `4dccf55202810278186b86e23f95a110e274ab14` and SEAL 4.7.3. HE-MAN's
counter API encrypts with [Grayskull](../../grayskull/README.md).

Public-key track only (`--public-only`). Five independent keys × eleven samples per path × nine
workloads. All 1,980 timed public-key results verified, as did the zero, maximum
and alternating-boundary inputs. HE-MAN won all 45 paired key-trial medians
against SEAL. Speedups are medians of five per-key SEAL/HE-MAN ratios; times are
pooled sample medians.

| Contributors × counters | HE-MAN ms | SEAL ms | Speedup | Upstream RNG variant ms |
| --- | ---: | ---: | ---: | ---: |
| 8 × 64 | 0.281 | 1.422 | 5.08× | 0.725 |
| 8 × 1024 | 0.287 | 1.407 | 4.92× | 0.727 |
| 8 × 2048 | 0.295 | 1.413 | 4.79× | 0.733 |
| 32 × 64 | 1.030 | 5.570 | 5.40× | 2.766 |
| 32 × 1024 | 1.058 | 5.594 | 5.30× | 2.800 |
| 32 × 2048 | 1.097 | 5.618 | 5.12× | 2.858 |
| 128 × 64 | 4.576 | 22.334 | 4.89× | 11.565 |
| 128 × 1024 | 4.726 | 22.401 | 4.75× | 11.891 |
| 128 × 2048 | 4.845 | 22.486 | 4.64× | 11.925 |

The upstream RNG variant uses unpatched OpenFHE with its default BLAKE2 engine,
which Grayskull reads one word at a time.

At 32 × 2,048 HE-MAN processes about 59.7 million input counters per second, end
to end. Timing covers the same work as before: encoding, fresh public-key
encryption, accumulation, decryption, decoding, allocations and cleanup. It
excludes key and context generation, serialization and networking. Both libraries
use N=2,048, one 54-bit prime, a matched plaintext modulus and enabled 128-bit
classical security checks. Their error distributions differ. No CPU frequency or
affinity lock was applied, and no builds ran during the sweep.

The OpenFHE and SEAL installations were built by `setup-contenders.py`. The JSON
files record their library hashes, every source hash, the build caches and every
sample.

Reproduce after setup:

```sh
python3 scripts/benchmark-contenders.py --public-only
```
