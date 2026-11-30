#include "he.hpp"
#include <openssl/bn.h>
#include <openssl/crypto.h>
#include <openssl/rand.h>
#include <bit>
#include <stdexcept>
#include <utility>

namespace he_man {
static_assert(sizeof(unsigned long) >= sizeof(uint64_t), "Requires a 64-bit Unix ABI");
struct Parameters { mpz_class n, n2; Exponentiation backend; };
struct PackingParameters {
  PublicKey key;
  unsigned lanes, lane_bits;
  uint64_t max_input;
  uint32_t max_terms;
};
namespace {
mpz_class mod(const mpz_class& a, const mpz_class& n) {
  mpz_class result;
  mpz_mod(result.get_mpz_t(), a.get_mpz_t(), n.get_mpz_t());
  return result;
}
mpz_class inverse(const mpz_class& a, const mpz_class& n) {
  mpz_class result;
  if (!mpz_invert(result.get_mpz_t(), a.get_mpz_t(), n.get_mpz_t()))
    throw std::runtime_error("Noninvertible key parameter");
  return result;
}
using BigNum = std::unique_ptr<BIGNUM, decltype(&BN_clear_free)>;
BigNum to_bn(const mpz_class& value) {
  std::vector<unsigned char> bytes((mpz_sizeinbase(value.get_mpz_t(), 2) + 7) / 8);
  size_t count = 0;
  mpz_export(bytes.data(), &count, 1, 1, 0, 0, value.get_mpz_t());
  BigNum result(BN_bin2bn(bytes.data(), static_cast<int>(count), nullptr), BN_clear_free);
  OPENSSL_cleanse(bytes.data(), bytes.size());
  if (!result) throw std::bad_alloc();
  return result;
}
mpz_class power(const mpz_class& a, const mpz_class& e, const mpz_class& n,
                Exponentiation backend = Exponentiation::gmp) {
  mpz_class result;
  if (backend == Exponentiation::gmp) {
    mpz_powm_sec(result.get_mpz_t(), a.get_mpz_t(), e.get_mpz_t(), n.get_mpz_t());
    return result;
  }
  auto base = to_bn(a), exponent = to_bn(e), modulus = to_bn(n);
  BigNum output(BN_new(), BN_clear_free);
  std::unique_ptr<BN_CTX, decltype(&BN_CTX_free)> ctx(BN_CTX_new(), BN_CTX_free);
  if (!output || !ctx) throw std::bad_alloc();
  // Use the constant-time primitive explicitly; no secret-dependent fallback.
  if (BN_mod_exp_mont_consttime(output.get(), base.get(), exponent.get(), modulus.get(),
                               ctx.get(), nullptr) != 1)
    throw std::runtime_error("OpenSSL modular exponentiation failed");
  std::vector<unsigned char> bytes(static_cast<size_t>(BN_num_bytes(output.get())));
  BN_bn2bin(output.get(), bytes.data());
  mpz_import(result.get_mpz_t(), bytes.size(), 1, 1, 0, 0, bytes.data());
  OPENSSL_cleanse(bytes.data(), bytes.size());
  return result;
}
mpz_class prime(unsigned bits) {
  std::unique_ptr<BIGNUM, decltype(&BN_clear_free)> value(BN_new(), BN_clear_free);
  if (!value || BN_generate_prime_ex(value.get(), static_cast<int>(bits), 0,
                                     nullptr, nullptr, nullptr) != 1)
    throw std::runtime_error("OpenSSL prime generation failed");
  std::vector<unsigned char> bytes(static_cast<size_t>(BN_num_bytes(value.get())));
  BN_bn2bin(value.get(), bytes.data());
  mpz_class result;
  mpz_import(result.get_mpz_t(), bytes.size(), 1, 1, 0, 0, bytes.data());
  OPENSSL_cleanse(bytes.data(), bytes.size());
  return result;
}
mpz_class random_unit(const mpz_class& n) {
  const auto bits = mpz_sizeinbase(n.get_mpz_t(), 2);
  std::vector<unsigned char> bytes((bits + 7) / 8);
  mpz_class result, gcd;
  do {
    if (RAND_priv_bytes(bytes.data(), static_cast<int>(bytes.size())) != 1)
      throw std::runtime_error("OpenSSL CSPRNG failed");
    bytes[0] &= static_cast<unsigned char>(0xffu >> ((8 - bits % 8) % 8));
    mpz_import(result.get_mpz_t(), bytes.size(), 1, 1, 0, 0, bytes.data());
    if (result == 0 || result >= n) continue;
    mpz_gcd(gcd.get_mpz_t(), result.get_mpz_t(), n.get_mpz_t());
    if (gcd == 1) break;
  } while (true);
  OPENSSL_cleanse(bytes.data(), bytes.size());
  return result;
}
}  // namespace

Ciphertext::Ciphertext(std::shared_ptr<const Parameters> key, mpz_class value)
    : key_(std::move(key)), value_(std::move(value)) {}
Ciphertext Ciphertext::add(const Ciphertext& other) const {
  if (key_ != other.key_) throw std::invalid_argument("Ciphertext key mismatch");
  return Ciphertext(key_, mod(value_ * other.value_, key_->n2));
}
const mpz_class& PublicKey::modulus() const { return key_->n; }
unsigned PublicKey::bits() const {
  return static_cast<unsigned>(mpz_sizeinbase(key_->n.get_mpz_t(), 2));
}
Ciphertext PublicKey::encrypt(const mpz_class& plaintext) const {
  if (plaintext < 0 || plaintext >= key_->n)
    throw std::invalid_argument("Plaintext must be in [0, n)");
  const auto r = random_unit(key_->n);
  const auto mask = power(r, key_->n, key_->n2, key_->backend);
  // (1+n)^m = 1+nm mod n^2. No exponentiation of the message.
  return Ciphertext(key_, mod((1 + key_->n * plaintext) * mask, key_->n2));
}
Ciphertext PublicKey::import_ciphertext(const mpz_class& value) const {
  if (value <= 0 || value >= key_->n2)
    throw std::invalid_argument("Ciphertext must be in (0, n^2)");
  mpz_class gcd;
  mpz_gcd(gcd.get_mpz_t(), value.get_mpz_t(), key_->n.get_mpz_t());
  if (gcd != 1) throw std::invalid_argument("Ciphertext must be a unit modulo n");
  return Ciphertext(key_, value);
}
SecretKey::SecretKey(std::shared_ptr<const Parameters> key, mpz_class p, mpz_class q)
    : key_(std::move(key)), p_(std::move(p)), q_(std::move(q)),
      p2_(p_ * p_), q2_(q_ * q_), pm1_(p_ - 1), qm1_(q_ - 1) {
  mpz_lcm(lambda_.get_mpz_t(), pm1_.get_mpz_t(), qm1_.get_mpz_t());
  mu_ = inverse(lambda_, key_->n);
  hp_ = inverse(-q_, p_);
  hq_ = inverse(-p_, q_);
  pinv_ = inverse(p_, q_);
}
void SecretKey::check(const Ciphertext& c) const {
  if (key_ != c.key_) throw std::invalid_argument("Decryption key mismatch");
}
mpz_class SecretKey::decrypt_reference(const Ciphertext& c) const {
  check(c);
  const mpz_class u = power(c.value_, lambda_, key_->n2) - 1;
  return mod((u / key_->n) * mu_, key_->n);
}
mpz_class SecretKey::decrypt(const Ciphertext& c) const {
  check(c);
  const mpz_class up = power(mod(c.value_, p2_), pm1_, p2_, key_->backend) - 1;
  const mpz_class uq = power(mod(c.value_, q2_), qm1_, q2_, key_->backend) - 1;
  const auto mp = mod((up / p_) * hp_, p_);
  const auto mq = mod((uq / q_) * hq_, q_);
  return mp + p_ * mod((mq - mp) * pinv_, q_);
}
KeyPair KeyPair::generate(unsigned bits, Exponentiation backend) {
  if (bits < 2048 || bits > 8192 || bits % 2 != 0)
    throw std::invalid_argument("Key bits must be even and in [2048, 8192]");
  for (;;) {
    auto p = prime(bits / 2), q = prime(bits / 2);
    if (p == q) continue;
    const mpz_class n = p * q;
    if (mpz_sizeinbase(n.get_mpz_t(), 2) != bits) continue;
    mpz_class gcd, phi = (p - 1) * (q - 1);
    mpz_gcd(gcd.get_mpz_t(), n.get_mpz_t(), phi.get_mpz_t());
    if (gcd != 1) continue;
    auto parameters = std::make_shared<const Parameters>(Parameters{n, n * n, backend});
    return {PublicKey(parameters), SecretKey(parameters, std::move(p), std::move(q))};
  }
}
KeyPair KeyPair::from_primes(const mpz_class& p, const mpz_class& q, Exponentiation backend) {
  if (p <= 2 || q <= 2 || p == q)
    throw std::invalid_argument("Distinct odd prime factors required");
  const auto pbits = mpz_sizeinbase(p.get_mpz_t(), 2);
  const auto qbits = mpz_sizeinbase(q.get_mpz_t(), 2);
  const mpz_class n = p * q;
  const auto bits = mpz_sizeinbase(n.get_mpz_t(), 2);
  if (bits < 2048 || bits > 8192 || bits % 2 != 0 || pbits != qbits || pbits != bits / 2)
    throw std::invalid_argument("Balanced primes and an even 2048..8192-bit modulus required");
  if (mpz_probab_prime_p(p.get_mpz_t(), 32) == 0 || mpz_probab_prime_p(q.get_mpz_t(), 32) == 0)
    throw std::invalid_argument("Composite key factor");
  auto parameters = std::make_shared<const Parameters>(Parameters{n, n * n, backend});
  return {PublicKey(parameters), SecretKey(parameters, p, q)};
}

Packing::Packing(PublicKey key, unsigned lanes, unsigned input_bits, uint32_t max_terms) {
  if (lanes == 0 || input_bits == 0 || input_bits > 32 || max_terms == 0)
    throw std::invalid_argument("Invalid packing dimensions");
  const uint64_t max_input = (uint64_t{1} << input_bits) - 1;
  const unsigned lane_bits = static_cast<unsigned>(std::bit_width(max_input * max_terms));
  // Reserve the full digit range: even the largest legal aggregate stays below n.
  if (static_cast<uint64_t>(lanes) * lane_bits >= key.bits())
    throw std::invalid_argument("Packed aggregate does not fit in the plaintext modulus");
  layout_ = std::make_shared<const PackingParameters>(
      PackingParameters{std::move(key), lanes, lane_bits, max_input, max_terms});
}
PackedCiphertext::PackedCiphertext(std::shared_ptr<const PackingParameters> layout,
                                   Ciphertext ciphertext, uint32_t terms)
    : layout_(std::move(layout)), ciphertext_(std::move(ciphertext)), terms_(terms) {}
PackedCiphertext Packing::encrypt(std::span<const uint64_t> values) const {
  if (values.size() != layout_->lanes) throw std::invalid_argument("Wrong lane count");
  mpz_class packed = 0;
  for (size_t i = values.size(); i-- > 0;) {
    if (values[i] > layout_->max_input) throw std::invalid_argument("Lane input out of range");
    packed <<= layout_->lane_bits;
    packed += static_cast<unsigned long>(values[i]);
  }
  return PackedCiphertext(layout_, layout_->key.encrypt(packed), 1);
}
PackedCiphertext PackedCiphertext::add(const PackedCiphertext& other) const {
  if (layout_ != other.layout_) throw std::invalid_argument("Packing layout mismatch");
  if (other.terms_ > layout_->max_terms - terms_)
    throw std::overflow_error("Packed sum exhausted its carry budget");
  return PackedCiphertext(layout_, ciphertext_.add(other.ciphertext_), terms_ + other.terms_);
}
std::vector<uint64_t> Packing::decrypt(const SecretKey& key, const PackedCiphertext& c) const {
  if (layout_ != c.layout_) throw std::invalid_argument("Packing layout mismatch");
  auto plaintext = key.decrypt(c.ciphertext_);
  std::vector<uint64_t> result(layout_->lanes);
  for (auto& value : result) {
    mpz_class digit;
    mpz_fdiv_r_2exp(digit.get_mpz_t(), plaintext.get_mpz_t(), layout_->lane_bits);
    value = digit.get_ui();
    if (value > layout_->max_input * c.terms_)
      throw std::runtime_error("Invalid packed plaintext");
    plaintext >>= layout_->lane_bits;
  }
  if (plaintext != 0) throw std::runtime_error("Unexpected high packed digits");
  return result;
}
unsigned Packing::lane_bits() const { return layout_->lane_bits; }
unsigned Packing::lanes() const { return layout_->lanes; }
}  // namespace he_man
