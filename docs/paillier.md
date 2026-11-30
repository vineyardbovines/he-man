# Paillier implementation and packing

For setup and a complete API example, see the [project README](../README.md).

## Paillier packing

For 16-bit inputs and at most 32,768 input vectors, each lane needs 31 bits:

```text
maximum lane sum = 65,535 × 32,768 = 2,147,450,880 < 2³¹
packed message   = x[0] + x[1]·2³¹ + ... + x[63]·2^(63·31)
total space      = 64 × 31 = 1,984 bits < a 2,048-bit modulus
```

Thus integer addition cannot carry between lanes or wrap around the modulus. One ciphertext replaces 64. With a 2048-bit modulus, the fixed-width ciphertext payload goes from 32 KiB to 512 bytes per vector, excluding metadata. No lossy arithmetic, noise budget, or bootstrapping is involved.

The `Packing` constructor derives the required lane width from the input bound and maximum number of terms. Encryption checks the lane count and each input. `PackedCiphertext::add` tracks terms, including self-addition, and rejects exceeding the bound. Keys and packing contexts are checked by shared identity; copy a context to share it, rather than reconstructing an equivalent one.


## Paillier implementation

- Paillier with `g = n + 1`: compute `1 + n·m` directly instead of exponentiating the message.
- OpenSSL prime generation and private-randomness API (subject to OpenSSL process configuration). Fresh `r` is rejection-sampled uniformly from the units modulo `n` for each encryption. There is no reusable randomizer pool.
- GMP big integers for homomorphic addition; OpenSSL `BN_mod_exp_mont_consttime` for encryption and CRT decryption. Select `Exponentiation::gmp` when creating a key to use the original `mpz_powm_sec` backend. The full-modulus reference decryptor always uses GMP.
- CRT decryption modulo `p²` and `q²`, with a separate full-modulus reference path for differential checks.
- Checked raw ciphertext import and validated in-memory prime import for interoperability. No network service, key persistence, or remote decryption API.

Using a constant-time exponentiation primitive does **not** make the surrounding implementation constant-time. Other GMP operations and allocations are variable-time; GMP secret limbs are not securely erased. There is no CRT fault protection or protocol authentication. Paillier ciphertexts are deliberately malleable. Local range checks are not proofs that an untrusted remote sender supplied valid bounded inputs; such a protocol would need separate enforcement. Raw ciphertext import checks range and group membership, not authenticity or plaintext bounds. It cannot construct a packed ciphertext; packing bounds are only enforced for locally constructed packed values. Prime import checks sizes and probable primality, not key provenance or all cryptographic generation criteria.


## References

- [Intel's Paillier description and optimizations](https://www.intel.com/content/www/us/en/developer/articles/technical/homomorphic-encryption/iso-compliant-paillier-cryptosystem-library.html): encryption, additive homomorphism, `g = n + 1`, and CRT.
- [OpenSSL constant-time exponentiation](https://docs.openssl.org/3.0/man3/BN_mod_exp_mont/).
- [GMP exponentiation contract](https://gmplib.org/manual/Integer-Exponentiation.html): requirements and scope of `mpz_powm_sec`.
- [OpenSSL prime generation](https://docs.openssl.org/3.0/man3/BN_generate_prime/) and [private random bytes](https://docs.openssl.org/3.0/man3/RAND_bytes/).
