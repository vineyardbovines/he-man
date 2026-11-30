# HE-MAN

**Homomorphic Encryption - Mostly Adds Numbers**

HE-MAN computes exact sums over encrypted data. Each contributor encrypts a vector of counts with a public key, a server adds the ciphertexts without the secret key, and the key holder decrypts only the total. It is built for counts, totals and histograms, using BFV through OpenFHE at the 128-bit security level, with a packed Paillier backend as an alternative.

| 32 contributors × 2,048 counters each, Apple M4 Pro |      HE-MAN | SEAL 4.7.3 |
| --------------------------------------------------- | ----------: | ---------: |
| encrypt, sum, and decrypt                           | **1.10 ms** |    5.62 ms |

~60 million counters per second. Across the nine workloads measured, HE-MAN is 4.6–5.4× faster than SEAL, and every output was checked against the plaintext sum.

```cpp
#include "counters.hpp"
using namespace he_man::counters;

auto keys  = KeyPair::generate({.lanes = 1024, .input_bits = 16, .max_terms = 32});
auto alice = keys.public_key.encrypt(std::vector<uint64_t>(1024, 3));
auto bob   = keys.public_key.encrypt(std::vector<uint64_t>(1024, 5));
auto sum   = alice.add(bob);                // no secret key involved
auto total = keys.secret_key.decrypt(sum);  // 1,024 eights
```

## What's inside

|                                      |                                                                                                                                                                                 |
| ------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Counter API** (`counters.hpp`)     | Exact sums of encrypted vectors: up to 2,048 counters of up to 16 bits each, up to 32,768 contributions. Built on BFV in OpenFHE.                                               |
| **[Grayskull](grayskull/README.md)** | HE-MAN's encryptor for the one ring these counters use. Given the same random input, its ciphertexts are byte-for-byte identical to OpenFHE's `Encrypt`, and it is 2.6× faster. |
| **Packed Paillier** (`he.hpp`)       | A separate additive scheme built on GMP and OpenSSL. Slower than BFV, with much smaller ciphertexts (1 512-byte ciphertext carries 64 counters)                                 |
| **OpenSSL randomness** (optional)    | Feeds OpenFHE from OpenSSL's private DRBG, with fork protection.                                                                                                                |

The counter API checks lane counts, input sizes, the term budget, and which key each ciphertext belongs to. A sum that would exceed the budget is rejected before it is computed.

## Quick start

Paillier needs only a C++20 compiler, CMake, GMP and OpenSSL:

```sh
brew install cmake pkgconf gmp openssl                     # macOS
sudo apt-get install build-essential cmake pkg-config \
     libgmp-dev libssl-dev                                 # Ubuntu 24.04

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/he_bench
```

The counter API also needs OpenFHE at the pinned commit (`4dccf55`, on OpenFHE's `dev` branch). On Linux, one command fetches it, builds plain and patched variants, and runs the full test suite:

```sh
CC=gcc CXX=g++ python3 scripts/ci-check.py --work-dir build-ci-gcc --jobs 2

cmake -S . -B build-counters -DCMAKE_BUILD_TYPE=Release -DHE_COUNTERS=ON \
  -DCMAKE_PREFIX_PATH="$PWD/build-ci-gcc/install-upstream"
cmake --build build-counters -j
ctest --test-dir build-counters --output-on-failure
```

For the OpenSSL randomness, use `install-optimized` and add `-DHE_OPENSSL_PRNG=ON`. On macOS, `python3 scripts/setup-contenders.py` builds everything, including SEAL and the other benchmark contenders. To use HE-MAN from your own CMake project, `add_subdirectory` it and link `he_counters` (or `he_man` for Paillier).

## Performance

Nine workloads: 8, 32 or 128 contributors, each with 64, 1,024 or 2,048 counters. Five fresh keys per workload, 11 timed runs per key, encryption through decryption.

| Contributors × counters |   HE-MAN |      SEAL | Speedup |
| ----------------------- | -------: | --------: | ------: |
| 8 × 64                  | 0.281 ms |  1.422 ms |   5.08× |
| 8 × 2,048               | 0.295 ms |  1.413 ms |   4.79× |
| 32 × 64                 | 1.030 ms |  5.570 ms |   5.40× |
| 32 × 2,048              | 1.097 ms |  5.618 ms |   5.12× |
| 128 × 64                | 4.576 ms | 22.334 ms |   4.89× |
| 128 × 2,048             | 4.845 ms | 22.486 ms |   4.64× |

[All nine workloads, raw samples and method](results/grayskull-mac-2026-11-29/README.md).

Where the speed comes from:

- **Parameters tuned for addition only.** No multiplication is ever needed, so the ring and modulus can be much smaller. This accounts for a 4.3× speedup over HEIR with its default settings; with matching settings, the two perform the same.
- **Grayskull,** which replaces OpenFHE's general-purpose encryption on that ring (2.6×).
- **Faster randomness:** OpenSSL's DRBG instead of OpenFHE's default BLAKE2 engine.

## Tests

`ctest` runs the Paillier, counter API, kernel, sampler, RNG and fork tests. With the OpenSSL build it also runs Grayskull's byte-for-byte check against OpenFHE. [GitHub Actions](https://github.com/vineyardbovines/he-man/actions/workflows/ci.yml)
runs everything on Ubuntu with GCC and with Clang's ASan and UBSan. A ThreadSanitizer job covers concurrent RNG setup. [CI details](docs/ci.md).

## Limits

- **Addition only.** No multiplication, comparison or general computation.
- **No protocol.** Range checks run on the contributor's machine, so a dishonest contributor can still encrypt an out-of-range value Paillier ciphertexts are malleable by design.
- **Not fully constant-time.** The noise sampling and parts of the Paillier arithmetic depend on secret values.
- **Randomness is process-wide.** The OpenSSL backend takes over OpenFHE's random number generator for the whole process. Set it up before starting threads. After forking a multithreaded process, `exec` before using HE-MAN again.

[OpenFHE patch and RNG design](patches/README.md) · [Paillier details](docs/paillier.md)

## Build options

| CMake option        | Default | Enables                                                                                   |
| ------------------- | ------- | ----------------------------------------------------------------------------------------- |
| `HE_COUNTERS`       | off     | The OpenFHE counter API and its tests                                                     |
| `HE_GRAYSKULL`      | on      | Grayskull encryption on its ring; with `HE_OPENSSL_PRNG`, its tests, benchmark and `bard` |
| `HE_OPENSSL_PRNG`   | off     | OpenSSL randomness (needs the patched OpenFHE)                                            |
| `HE_SANITIZE`       | off     | ASan and UBSan                                                                            |
| `HE_CONTENDERS`     | off     | The SEAL comparison                                                                       |
| `HE_HEIR_BENCH`     | off     | The HEIR comparison                                                                       |
| `HE_EXTERNAL_BENCH` | off     | The libhcs Paillier comparison                                                            |

## Layout

| Path                                   | Contents                                   |
| -------------------------------------- | ------------------------------------------ |
| [include/](include/), [src/](src/)     | The two APIs and the OpenSSL adapter       |
| [grayskull/](grayskull/)               | Grayskull, its tests and `bard`            |
| [tests/](tests/)                       | Regression tests                           |
| [bench/](bench/), [scripts/](scripts/) | Benchmark programs, setup and CI scripts   |
| [patches/](patches/)                   | The one OpenFHE patch, and why             |
| [results/](results/)                   | Every recorded benchmark, with raw samples |
| [docs/](docs/)                         | CI details and Paillier notes              |

## License

[MIT](LICENSE)