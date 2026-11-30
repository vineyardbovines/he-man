#pragma once
#include <gmpxx.h>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace he_man {
enum class Exponentiation { openssl, gmp };
struct Parameters;
struct PackingParameters;
class PublicKey;
class SecretKey;
struct KeyPair;

class Ciphertext {
 public:
  Ciphertext add(const Ciphertext& other) const;
  const mpz_class& value() const { return value_; }
 private:
  friend class PublicKey;
  friend class SecretKey;
  Ciphertext(std::shared_ptr<const Parameters> key, mpz_class value);
  std::shared_ptr<const Parameters> key_;
  mpz_class value_;
};

class PublicKey {
 public:
  Ciphertext encrypt(const mpz_class& plaintext) const;
  Ciphertext import_ciphertext(const mpz_class& value) const;
  const mpz_class& modulus() const;
  unsigned bits() const;
 private:
  friend struct KeyPair;
  explicit PublicKey(std::shared_ptr<const Parameters> key) : key_(std::move(key)) {}
  std::shared_ptr<const Parameters> key_;
};

class SecretKey {
 public:
  mpz_class decrypt(const Ciphertext& ciphertext) const;
  mpz_class decrypt_reference(const Ciphertext& ciphertext) const;
 private:
  friend struct KeyPair;
  SecretKey(std::shared_ptr<const Parameters> key, mpz_class p, mpz_class q);
  void check(const Ciphertext& ciphertext) const;
  std::shared_ptr<const Parameters> key_;
  mpz_class p_, q_, p2_, q2_, pm1_, qm1_, hp_, hq_, pinv_, lambda_, mu_;
};

struct KeyPair {
  PublicKey public_key;
  SecretKey secret_key;
  static KeyPair generate(unsigned bits = 2048,
                          Exponentiation backend = Exponentiation::openssl);
  // Interoperability with existing Paillier keys; validates both factors.
  static KeyPair from_primes(const mpz_class& p, const mpz_class& q,
                             Exponentiation backend = Exponentiation::openssl);
};

class PackedCiphertext {
 public:
  PackedCiphertext add(const PackedCiphertext& other) const;
  uint32_t terms() const { return terms_; }
  const Ciphertext& ciphertext() const { return ciphertext_; }
 private:
  friend class Packing;
  PackedCiphertext(std::shared_ptr<const PackingParameters> layout,
                   Ciphertext ciphertext, uint32_t terms);
  std::shared_ptr<const PackingParameters> layout_;
  Ciphertext ciphertext_;
  uint32_t terms_;
};

class Packing {
 public:
  // Nonnegative lanes. Every aggregate is limited to max_terms inputs.
  Packing(PublicKey key, unsigned lanes = 64, unsigned input_bits = 16,
          uint32_t max_terms = 32768);
  PackedCiphertext encrypt(std::span<const uint64_t> values) const;
  std::vector<uint64_t> decrypt(const SecretKey& key,
                                const PackedCiphertext& ciphertext) const;
  unsigned lane_bits() const;
  unsigned lanes() const;
 private:
  std::shared_ptr<const PackingParameters> layout_;
};
}  // namespace he_man
