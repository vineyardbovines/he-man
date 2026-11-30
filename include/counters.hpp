#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

// An addition-only wrapper around OpenFHE BFV. No OpenFHE types in the public API.
namespace he_man::counters {
// The optional OpenSSL build selects its process-wide OpenFHE RNG on first
// KeyPair::generate. Call it before other OpenFHE key/encryption operations.
// This reports build configuration, not successful runtime registration; key
// generation rejects a conflicting provider. Initialize before starting workers.
// After a fork with active threads, exec before calling this API. Continued
// child use is supported only for a single-threaded/quiescent fork, with no
// concurrent OpenSSL, OpenFHE, or runtime initialization operations.
const char* randomness_backend() noexcept;
namespace detail {
struct Context;
struct Value;
struct Secret;
}

struct Parameters {
  unsigned lanes = 64;
  unsigned input_bits = 16;
  unsigned max_terms = 32;
};

struct Statistics {
  uint64_t plaintext_modulus;
  unsigned ring_dimension;
  unsigned ciphertext_modulus_bits;
  unsigned rns_primes;
  uint64_t native_coefficient_bytes;  // Not serialized ciphertext size.
  // Grayskull encrypts this key's counters: its ring (N=2048, one prime) and an
  // HE_GRAYSKULL build. Same ciphertexts as OpenFHE's Encrypt, about 2.6x faster.
  bool grayskull = false;
};

class PublicKey;
class SecretKey;
struct KeyPair;

class Ciphertext {
 public:
  // Inputs remain unchanged, including when adding a ciphertext to itself.
  Ciphertext add(const Ciphertext& other) const;
  unsigned terms() const;

 private:
  explicit Ciphertext(std::shared_ptr<const detail::Value> value);
  std::shared_ptr<const detail::Value> value_;
  friend class PublicKey;
  friend class SecretKey;
};

class PublicKey {
 public:
  Ciphertext encrypt(std::span<const uint64_t> values) const;
  // Clones one accumulator; all inputs remain unchanged. Empty sums are rejected.
  Ciphertext sum(std::span<const Ciphertext> values) const;
  Parameters parameters() const;
  Statistics statistics() const;

 private:
  explicit PublicKey(std::shared_ptr<const detail::Context> context);
  std::shared_ptr<const detail::Context> context_;
  friend struct KeyPair;
};

class SecretKey {
 public:
  std::vector<uint64_t> decrypt(const Ciphertext& value) const;

 private:
  explicit SecretKey(std::shared_ptr<const detail::Secret> secret);
  std::shared_ptr<const detail::Secret> secret_;
  friend struct KeyPair;
};

struct KeyPair {
  PublicKey public_key;
  SecretKey secret_key;
  // HEStd_128_classic; OpenFHE chooses ring size and noise budget automatically.
  // Supported: 1..2048 lanes, 1..16 input bits, 1..32768 terms.
  static KeyPair generate(Parameters parameters = {});
};
}
