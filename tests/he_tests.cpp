#include "he.hpp"
#include <functional>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

using namespace he_man;
namespace {
unsigned checks = 0;
void require(bool condition, const char* message) {
  ++checks;
  if (!condition) throw std::runtime_error(message);
}
template <class Exception = std::invalid_argument, class F>
void rejects(F action) {
  bool rejected = false;
  try { action(); } catch (const Exception&) { rejected = true; }
  require(rejected, "Expected rejection");
}
}
int main() try {
  const auto keys = KeyPair::generate();
  const auto& pk = keys.public_key;
  const auto& sk = keys.secret_key;
  const auto n = pk.modulus();
  require(pk.bits() == 2048, "Exact modulus size");
  for (const mpz_class m : std::vector<mpz_class>{0, 1, 42, n / 2, n - 1}) {
    const auto c = pk.encrypt(m);
    require(sk.decrypt(c) == m, "Boundary CRT round trip");
    require(sk.decrypt_reference(c) == m, "Boundary reference round trip");
    require(c.value() > 0 && c.value() < n * n, "Ciphertext range");
    mpz_class gcd;
    mpz_gcd(gcd.get_mpz_t(), c.value().get_mpz_t(), n.get_mpz_t());
    require(gcd == 1, "Ciphertext is a unit");
  }
  require(pk.encrypt(42).value() != pk.encrypt(42).value(), "Fresh encryption randomness");
  require(sk.decrypt(pk.encrypt(n - 1).add(pk.encrypt(2))) == 1, "Modular wraparound");
  rejects([&] { pk.encrypt(-1); });
  rejects([&] { pk.encrypt(n); });
  require(sk.decrypt(pk.import_ciphertext(pk.encrypt(23).value())) == 23, "Ciphertext import");
  require(sk.decrypt(pk.import_ciphertext(1)) == 0, "Unit ciphertext boundary");
  rejects([&] { pk.import_ciphertext(0); });
  rejects([&] { pk.import_ciphertext(-1); });
  rejects([&] { pk.import_ciphertext(n); });
  rejects([&] { pk.import_ciphertext(n*n); });
  rejects([] { KeyPair::from_primes(3, 3); });
  rejects([] { KeyPair::from_primes(3, 5); });
  rejects([] { KeyPair::from_primes(-3, 5); });
  // Deterministic test factors only. Real generation uses OpenSSL randomness.
  mpz_class fixture_p = (mpz_class(1) << 1024) - (mpz_class(1) << 100);
  mpz_class fixture_q = (mpz_class(1) << 1024) - (mpz_class(1) << 200);
  mpz_nextprime(fixture_p.get_mpz_t(), fixture_p.get_mpz_t());
  mpz_nextprime(fixture_q.get_mpz_t(), fixture_q.get_mpz_t());
  const auto imported_keys = KeyPair::from_primes(fixture_p, fixture_q);
  require(imported_keys.secret_key.decrypt(imported_keys.public_key.encrypt(42)) == 42,
          "Validated prime import");
  rejects([&] { KeyPair::from_primes((mpz_class(1) << 1024) - 1, fixture_q); });
  rejects([&] { KeyPair::from_primes(fixture_p, fixture_p); });
  rejects([] { KeyPair::generate(128); });
  rejects([] { KeyPair::generate(2049); });

  // Deterministic test plaintexts only; encryption uses OpenSSL's private CSPRNG.
  std::mt19937_64 random(0x5a17);
  for (unsigned trial = 0; trial < 24; ++trial) {
    mpz_class a = 0, b = 0;
    for (unsigned i = 0; i < 32; ++i) {
      a = (a << 64) + static_cast<unsigned long>(random());
      b = (b << 64) + static_cast<unsigned long>(random());
    }
    a %= n; b %= n;
    const auto sum = pk.encrypt(a).add(pk.encrypt(b));
    require(sk.decrypt(sum) == (a + b) % n, "Random full-width homomorphic sum");
    require(sk.decrypt(sum) == sk.decrypt_reference(sum), "CRT agrees with reference");
  }
  const Packing packing(pk);
  require(packing.lane_bits() == 31, "Expected packing width");
  std::vector<uint64_t> maxima(64, 65535);
  auto total = packing.encrypt(maxima);
  for (unsigned i = 0; i < 15; ++i) total = total.add(total);
  require(total.terms() == 32768, "Exact input budget");
  for (auto value : packing.decrypt(sk, total))
    require(value == uint64_t{65535} * 32768, "No carries at worst-case maximum");
  rejects<std::overflow_error>([&] { total.add(packing.encrypt(maxima)); });
  auto zeros = packing.encrypt(std::vector<uint64_t>(64));
  require(packing.decrypt(sk, zeros) == std::vector<uint64_t>(64), "Zero packed input");

  std::vector<uint64_t> expected(64), row(64);
  auto aggregate = zeros;
  for (unsigned i = 0; i < 12; ++i) {
    for (unsigned lane = 0; lane < 64; ++lane) {
      row[lane] = random() & 65535;
      expected[lane] += row[lane];
    }
    aggregate = aggregate.add(packing.encrypt(row));
  }
  require(packing.decrypt(sk, aggregate) == expected, "Random packed aggregation");
  rejects([&] { packing.encrypt(std::vector<uint64_t>(63)); });
  row[0] = 65536;
  rejects([&] { packing.encrypt(row); });
  rejects([&] { Packing(pk, 0); });
  rejects([&] { Packing(pk, 64, 0); });
  rejects([&] { Packing(pk, 64, 33); });
  rejects([&] { Packing(pk, 64, 16, 0); });
  rejects([&] { Packing(pk, 67); });
  rejects([&] { Packing(pk, std::numeric_limits<unsigned>::max()); });
  const Packing other_layout(pk);
  rejects([&] { zeros.add(other_layout.encrypt(maxima)); });
  rejects([&] { other_layout.decrypt(sk, zeros); });

  const uint32_t limit = std::numeric_limits<uint32_t>::max();
  const Packing wide(pk, 1, 32, limit);
  const auto one = wide.encrypt(std::vector<uint64_t>{limit});
  auto large = one;
  for (unsigned i = 0; i < 31; ++i) large = large.add(large).add(one);
  require(large.terms() == limit, "Term counter reaches uint32 maximum");
  require(wide.decrypt(sk, large)[0] == uint64_t{limit} * limit, "64-bit packed output");
  rejects<std::overflow_error>([&] { large.add(one); });

  const auto other_keys = KeyPair::generate();
  const auto c = pk.encrypt(7);
  rejects([&] { c.add(other_keys.public_key.encrypt(9)); });
  rejects([&] { other_keys.secret_key.decrypt(c); });
  rejects([&] { other_keys.secret_key.decrypt_reference(c); });
  rejects([&] { packing.decrypt(other_keys.secret_key, zeros); });
  const auto gmp_keys = KeyPair::generate(2048, Exponentiation::gmp);
  const auto gmp_c = gmp_keys.public_key.encrypt(gmp_keys.public_key.modulus() - 1);
  require(gmp_keys.secret_key.decrypt(gmp_c) == gmp_keys.public_key.modulus() - 1,
          "Legacy GMP backend boundary");
  std::cout << "PASS: " << checks << " checks (2048-bit real keys)\n";
  return 0;
} catch (const std::exception& error) {
  std::cerr << "FAIL: " << error.what() << '\n';
  return 1;
}
