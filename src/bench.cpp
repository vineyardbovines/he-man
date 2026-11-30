#include "he.hpp"
#include <openssl/opensslv.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <sys/utsname.h>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

using namespace he_man;
using Clock = std::chrono::steady_clock;
namespace {
template <class F> double time_ms(F action) {
  const auto start = Clock::now();
  action();
  return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}
struct Stats { double min, median, max; };
template <class F> Stats measure(unsigned samples, unsigned loops, F action) {
  action();  // Untimed warmup. Result validation occurs outside measurements.
  std::vector<double> times;
  for (unsigned sample = 0; sample < samples; ++sample)
    times.push_back(time_ms([&] { for (unsigned i = 0; i < loops; ++i) action(); }) / loops);
  std::sort(times.begin(), times.end());
  return {times.front(), times[times.size() / 2], times.back()};
}
unsigned parse(const char* value) {
  const std::string input(value);
  size_t used = 0;
  const auto result = std::stoul(input, &used);
  if (used != input.size() || result > 8192 || input.empty() || input[0] == '-')
    throw std::invalid_argument("Invalid numeric argument");
  return static_cast<unsigned>(result);
}
std::string hardware() {
#ifdef __APPLE__
  char brand[256]{};
  size_t size = sizeof(brand);
  if (sysctlbyname("machdep.cpu.brand_string", brand, &size, nullptr, 0) == 0)
    return brand;
#endif
  utsname info{};
  if (uname(&info) == 0) return std::string(info.sysname) + " " + info.machine;
  return "unknown";
}
void verify(bool condition) {
  if (!condition) throw std::runtime_error("Benchmark result verification failed");
}
}
int main(int argc, char** argv) try {
  unsigned bits = 2048, rows = 32, samples = 9, loops = 32;
  std::string output;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--help") {
      std::cout << "he_bench [--bits 2048] [--rows 32] [--samples 9] [--loops 32] [--json path]\n";
      return 0;
    }
    if (i + 1 >= argc) throw std::invalid_argument("Missing option value");
    if (arg == "--json") output = argv[++i];
    else if (arg == "--bits") bits = parse(argv[++i]);
    else if (arg == "--rows") rows = parse(argv[++i]);
    else if (arg == "--samples") samples = parse(argv[++i]);
    else if (arg == "--loops") loops = parse(argv[++i]);
    else throw std::invalid_argument("Unknown option: " + arg);
  }
  if (rows < 2 || rows > 128 || samples == 0 || samples > 50 || loops == 0 || loops > 1000)
    throw std::invalid_argument("rows: 2..128, samples: 1..50, loops: 1..1000");
  std::cout << std::fixed << std::setprecision(3)
            << "HE-MAN: Homomorphic Encryption — Mostly Adds Numbers\n"
            << hardware() << "; " << bits << "-bit Paillier; OpenSSL exponentiation; one CPU thread\n"
            << rows << " rows x 64 unsigned 16-bit counters; fresh randomness per encryption\n"
            << "Generating key..." << std::flush;
  const auto key_start = Clock::now();
  const auto keys = KeyPair::generate(bits);
  const double key_ms = std::chrono::duration<double, std::milli>(Clock::now() - key_start).count();
  std::cout << " " << key_ms << " ms\n";
  const auto& pk = keys.public_key;
  const auto& sk = keys.secret_key;
  const Packing packing(pk);
  std::mt19937_64 input_random(42);  // Public benchmark data, never crypto randomness.
  std::vector<std::vector<uint64_t>> inputs(rows, std::vector<uint64_t>(64));
  std::vector<uint64_t> expected(64);
  for (auto& row : inputs) for (unsigned lane = 0; lane < 64; ++lane) {
    row[lane] = input_random() & 65535;
    expected[lane] += row[lane];
  }
  sk.decrypt(pk.encrypt(1));  // Warm up both crypto paths.
  std::vector<PackedCiphertext> packed;
  packed.reserve(rows);
  const double packed_encrypt_ms = time_ms([&] {
    for (const auto& row : inputs) packed.push_back(packing.encrypt(row));
  });
  std::cout << "Encrypting the identical workload as " << rows * 64
            << " separate ciphertexts..." << std::flush;
  std::vector<std::vector<Ciphertext>> scalar(rows);
  for (auto& row : scalar) row.reserve(64);
  const double scalar_encrypt_ms = time_ms([&] {
    for (unsigned row = 0; row < rows; ++row)
      for (auto value : inputs[row]) scalar[row].push_back(pk.encrypt(mpz_class(static_cast<unsigned long>(value))));
  });
  std::cout << " done\n";
  auto packed_sum = packed.front();
  auto scalar_sum = scalar.front();
  const auto packed_add = [&] {
    packed_sum = packed.front();
    for (unsigned row = 1; row < rows; ++row) packed_sum = packed_sum.add(packed[row]);
  };
  const auto scalar_add = [&] {
    scalar_sum = scalar.front();
    for (unsigned row = 1; row < rows; ++row)
      for (unsigned lane = 0; lane < 64; ++lane)
        scalar_sum[lane] = scalar_sum[lane].add(scalar[row][lane]);
  };
  // Alternate the order across samples to reduce systematic thermal/order bias.
  packed_add(); scalar_add();
  std::vector<double> packed_times, scalar_times;
  for (unsigned sample = 0; sample < samples; ++sample) {
    const auto p = [&] { packed_times.push_back(time_ms([&] { for (unsigned i = 0; i < loops; ++i) packed_add(); }) / loops); };
    const auto s = [&] { scalar_times.push_back(time_ms([&] { for (unsigned i = 0; i < loops; ++i) scalar_add(); }) / loops); };
    if (sample % 2 == 0) { p(); s(); } else { s(); p(); }
  }
  const auto stats = [](std::vector<double> values) {
    std::sort(values.begin(), values.end());
    return Stats{values.front(), values[values.size() / 2], values.back()};
  };
  const auto packed_stats = stats(packed_times), scalar_stats = stats(scalar_times);
  verify(packing.decrypt(sk, packed_sum) == expected);
  for (unsigned lane = 0; lane < 64; ++lane) verify(sk.decrypt(scalar_sum[lane]) == static_cast<unsigned long>(expected[lane]));

  std::vector<uint64_t> decoded;
  std::vector<mpz_class> scalar_decoded(64);
  const auto packed_dec = measure(samples, 1, [&] { decoded = packing.decrypt(sk, packed_sum); });
  const auto scalar_dec = measure(samples, 1, [&] {
    for (unsigned lane = 0; lane < 64; ++lane) scalar_decoded[lane] = sk.decrypt(scalar_sum[lane]);
  });
  mpz_class reference;
  const auto reference_dec = measure(samples, 1, [&] { reference = sk.decrypt_reference(packed_sum.ciphertext()); });
  verify(decoded == expected);
  verify(reference == sk.decrypt(packed_sum.ciphertext()));
  for (unsigned lane = 0; lane < 64; ++lane) verify(scalar_decoded[lane] == static_cast<unsigned long>(expected[lane]));
  const double speedup = scalar_stats.median / packed_stats.median;
  const double additions_per_second = (rows - 1) * 64.0 * 1000 / packed_stats.median;
  const double packed_e2e = packed_encrypt_ms + packed_stats.median + packed_dec.median;
  const double scalar_e2e = scalar_encrypt_ms + scalar_stats.median + scalar_dec.median;
  const unsigned ciphertext_bytes = (2 * bits + 7) / 8;
  std::cout << "\nSame workload                  Scalar (ms)    Packed (ms)\n"
            << "Encrypt all inputs             " << std::setw(11) << scalar_encrypt_ms << "    " << std::setw(11) << packed_encrypt_ms << '\n'
            << "Sum all encrypted rows         " << std::setw(11) << scalar_stats.median << "    " << std::setw(11) << packed_stats.median << '\n'
            << "Decrypt 64 output counters     " << std::setw(11) << scalar_dec.median << "    " << std::setw(11) << packed_dec.median << '\n'
            << "Sum of measured stages         " << std::setw(11) << scalar_e2e << "    " << std::setw(11) << packed_e2e << "\n\n"
            << speedup << "x encrypted aggregation speedup vs this implementation's scalar Paillier\n"
            << additions_per_second / 1e6 << " million logical counter additions/sec (aggregation only)\n"
            << scalar_e2e / packed_e2e << "x speedup for the sum of measured stages\n"
            << "Aggregation median of " << samples << " samples x " << loops << " reductions; packed range "
            << packed_stats.min << ".." << packed_stats.max << " ms\n"
            << "Encryption: one fresh batch per layout, not a repeated-sample median\n"
            << "Full-modulus reference decryption: " << reference_dec.median << " ms\n"
            << "Ciphertext payload per input row: " << 64 * ciphertext_bytes << " -> " << ciphertext_bytes << " bytes (fixed-width, excludes metadata)\n"
            << "Verified all 64 outputs against plaintext and CRT against reference decryption.\n";
  if (!output.empty()) {
    std::ofstream json(output);
    if (!json) throw std::runtime_error("Cannot open JSON output");
    json << std::setprecision(12)
         << "{\n  \"hardware\": " << std::quoted(hardware())
         << ",\n  \"compiler\": " << std::quoted(__VERSION__)
         << ",\n  \"gmp\": " << std::quoted(gmp_version)
         << ",\n  \"openssl\": " << std::quoted(OPENSSL_VERSION_TEXT)
         << ",\n  \"backend\": \"openssl\""
         << ",\n  \"bits\": " << bits << ",\n  \"threads\": 1,\n  \"rows\": " << rows
         << ",\n  \"lanes\": 64,\n  \"input_bits\": 16,\n  \"lane_bits\": " << packing.lane_bits()
         << ",\n  \"max_terms\": 32768,\n  \"samples\": " << samples << ",\n  \"loops\": " << loops
         << ",\n  \"keygen_ms\": " << key_ms
         << ",\n  \"scalar_encrypt_batch_ms\": " << scalar_encrypt_ms
         << ",\n  \"packed_encrypt_batch_ms\": " << packed_encrypt_ms
         << ",\n  \"scalar_aggregate_median_ms\": " << scalar_stats.median
         << ",\n  \"packed_aggregate_median_ms\": " << packed_stats.median
         << ",\n  \"packed_aggregate_min_ms\": " << packed_stats.min
         << ",\n  \"packed_aggregate_max_ms\": " << packed_stats.max
         << ",\n  \"scalar_decrypt_median_ms\": " << scalar_dec.median
         << ",\n  \"packed_decrypt_median_ms\": " << packed_dec.median
         << ",\n  \"reference_decrypt_median_ms\": " << reference_dec.median
         << ",\n  \"aggregation_speedup\": " << speedup
         << ",\n  \"logical_additions_per_second\": " << additions_per_second
         << ",\n  \"sum_of_stages_speedup\": " << scalar_e2e / packed_e2e
         << ",\n  \"verified\": true\n}\n";
    json.close();
    if (!json) throw std::runtime_error("JSON write failed");
  }
  return 0;
} catch (const std::exception& error) {
  std::cerr << "error: " << error.what() << '\n';
  return 1;
}
