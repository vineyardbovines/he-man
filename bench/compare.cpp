#include "he.hpp"
#include <libhcs/pcs.h>
#include <openssl/opensslv.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

using namespace he_man;
using Clock = std::chrono::steady_clock;
namespace {
void check(bool ok) { if (!ok) throw std::runtime_error("Comparison correctness check failed"); }
template<class F> double timed(F f) {
  auto start = Clock::now(); f();
  return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}
double median(std::vector<double> x) {
  std::sort(x.begin(), x.end());
  const auto i = x.size() / 2;
  return x.size() % 2 ? x[i] : (x[i - 1] + x[i]) / 2;
}
mpz_class pack(const std::vector<uint64_t>& values, unsigned width) {
  mpz_class value = 0;
  for (auto i = values.size(); i-- > 0;) {
    if (values[i] > 65535) throw std::invalid_argument("Lane exceeds 16 bits");
    value <<= width;
    value += static_cast<unsigned long>(values[i]);
  }
  return value;
}
std::vector<uint64_t> unpack(mpz_class value, unsigned lanes, unsigned width) {
  std::vector<uint64_t> result(lanes);
  mpz_class digit;
  for (auto& lane : result) {
    mpz_fdiv_r_2exp(digit.get_mpz_t(), value.get_mpz_t(), width);
    lane = digit.get_ui(); value >>= width;
  }
  check(value == 0);
  return result;
}
struct Measurements {
  std::vector<double> encrypt, aggregate, decrypt, end_to_end, hot_aggregate;
};
std::string hardware() {
#ifdef __APPLE__
  char name[256]{}; size_t size = sizeof(name);
  if (sysctlbyname("machdep.cpu.brand_string", name, &size, nullptr, 0) == 0) return name;
#endif
  return "unknown";
}
void array(std::ostream& out, const std::vector<double>& xs) {
  out << '[';
  for (size_t i = 0; i < xs.size(); ++i) { if (i) out << ','; out << xs[i]; }
  out << ']';
}
void report(std::ostream& out, const Measurements& m) {
  out << "{\"encrypt_ms\":"; array(out,m.encrypt);
  out << ",\"aggregate_ms\":"; array(out,m.aggregate);
  out << ",\"decrypt_ms\":"; array(out,m.decrypt);
  out << ",\"end_to_end_ms\":"; array(out,m.end_to_end);
  out << ",\"hot_aggregate_ms\":"; array(out,m.hot_aggregate);
  out << '}';
}
}
int main(int argc, char** argv) try {
  unsigned bits=2048, rows=32, lanes=64, samples=9, loops=256;
  std::string output;
  for (int i=1; i<argc; ++i) {
    std::string arg=argv[i];
    if (arg=="--help") {
      std::cout << "he_compare [--bits 2048] [--rows 32] [--lanes 64] [--samples 9] [--loops 256] [--json path]\n";
      return 0;
    }
    if (i+1==argc) throw std::invalid_argument("Missing option value");
    std::string value=argv[++i];
    if (arg=="--json") { output=value; continue; }
    size_t used=0; auto number=std::stoul(value,&used);
    if (used!=value.size() || number>8192 || value.empty() || value[0]=='-')
      throw std::invalid_argument("Bad numeric option");
    if (arg=="--bits") bits=static_cast<unsigned>(number);
    else if (arg=="--rows") rows=static_cast<unsigned>(number);
    else if (arg=="--lanes") lanes=static_cast<unsigned>(number);
    else if (arg=="--samples") samples=static_cast<unsigned>(number);
    else if (arg=="--loops") loops=static_cast<unsigned>(number);
    else throw std::invalid_argument("Unknown option");
  }
  if (bits<2048 || bits>4096 || bits%2 || rows<2 || rows>512 || !lanes || lanes>128 ||
      samples<3 || samples>31 || !loops || loops>4096)
    throw std::invalid_argument("Invalid benchmark dimensions");
  std::cout << "HE-MAN: Homomorphic Encryption — Mostly Adds Numbers\n"
            << hardware() << ", " << bits << " bits, " << rows << " rows, " << lanes << " lanes, one thread\n"
            << "libhcs " << HCS_REVISION << "; identical key and packing\n" << std::flush;
  std::unique_ptr<pcs_public_key,decltype(&pcs_free_public_key)> external_pk(pcs_init_public_key(),pcs_free_public_key);
  std::unique_ptr<pcs_private_key,decltype(&pcs_free_private_key)> external_sk(pcs_init_private_key(),pcs_free_private_key);
  std::unique_ptr<hcs_random,decltype(&hcs_free_random)> random(hcs_init_random(),hcs_free_random);
  if (!external_pk || !external_sk || !random) throw std::bad_alloc();
  // Ephemeral common benchmark key. Generation is outside all timed regions.
  // Upstream sets bit index k (producing k+1-bit primes). Request bits-2,
  // then check the ACTUAL modulus length; never compare different key sizes.
  unsigned attempts=0;
  do {
    if(++attempts>128) throw std::runtime_error("Unable to generate exact-size common modulus");
    pcs_generate_key_pair(external_pk.get(),external_sk.get(),random.get(),bits-2);
  } while (mpz_sizeinbase(external_pk->n,2)!=bits);
  const auto keys=KeyPair::from_primes(mpz_class(external_sk->p),mpz_class(external_sk->q));
  const auto legacy_keys=KeyPair::from_primes(mpz_class(external_sk->p),mpz_class(external_sk->q),Exponentiation::gmp);
  const auto& pk=keys.public_key; const auto& sk=keys.secret_key;
  const Packing packing(pk,lanes,16,32768);
  const Packing legacy_packing(legacy_keys.public_key,lanes,16,32768);
  check(pk.modulus()==mpz_class(external_pk->n));
  std::mt19937_64 data_rng(42); // Public input data only.
  std::vector<std::vector<uint64_t>> inputs(rows,std::vector<uint64_t>(lanes));
  std::vector<uint64_t> expected(lanes);
  for (auto& row:inputs) for (unsigned i=0;i<lanes;++i) {
    row[i]=data_rng()&65535; expected[i]+=row[i];
  }
  std::vector<PackedCiphertext> ours;
  ours.reserve(rows);
  std::vector<PackedCiphertext> legacy_inputs;
  legacy_inputs.reserve(rows);
  std::vector<mpz_class> theirs(rows);
  Measurements he,hcs,legacy;
  mpz_class their_sum;
  auto our_sum=packing.encrypt(std::vector<uint64_t>(lanes));
  auto legacy_sum=legacy_packing.encrypt(std::vector<uint64_t>(lanes));
  auto he_reduce=[&] {
    our_sum=ours.front();
    for (unsigned i=1;i<rows;++i) our_sum=our_sum.add(ours[i]);
  };
  auto hcs_reduce=[&] {
    their_sum=theirs.front();
    for (unsigned i=1;i<rows;++i)
      pcs_ee_add(external_pk.get(),their_sum.get_mpz_t(),their_sum.get_mpz_t(),theirs[i].get_mpz_t());
  };
  auto legacy_reduce=[&] {
    legacy_sum=legacy_inputs.front();
    for(unsigned i=1;i<rows;++i) legacy_sum=legacy_sum.add(legacy_inputs[i]);
  };
  auto he_pipeline=[&](bool record) {
    std::vector<uint64_t> answer;
    double encryption=0,addition=0,decryption=0;
    double wall=timed([&] {
      encryption=timed([&] { ours.clear(); for (const auto& row:inputs) ours.push_back(packing.encrypt(row)); });
      addition=timed(he_reduce);
      decryption=timed([&] { answer=packing.decrypt(sk,our_sum); });
    });
    check(answer==expected);
    if(record) { he.encrypt.push_back(encryption); he.aggregate.push_back(addition); he.decrypt.push_back(decryption); he.end_to_end.push_back(wall); }
  };
  auto hcs_pipeline=[&](bool record) {
    std::vector<uint64_t> answer;
    double encryption=0,addition=0,decryption=0;
    double wall=timed([&] {
      encryption=timed([&] {
        for(unsigned i=0;i<rows;++i) {
          auto plain=pack(inputs[i],packing.lane_bits());
          pcs_encrypt(external_pk.get(),random.get(),theirs[i].get_mpz_t(),plain.get_mpz_t());
        }
      });
      addition=timed(hcs_reduce);
      decryption=timed([&] {
        mpz_class plain;
        pcs_decrypt(external_sk.get(),plain.get_mpz_t(),their_sum.get_mpz_t());
        answer=unpack(plain,lanes,packing.lane_bits());
      });
    });
    check(answer==expected);
    if(record) { hcs.encrypt.push_back(encryption); hcs.aggregate.push_back(addition); hcs.decrypt.push_back(decryption); hcs.end_to_end.push_back(wall); }
  };
  auto legacy_pipeline=[&](bool record) {
    std::vector<uint64_t> answer;
    double encryption=0,addition=0,decryption=0;
    double wall=timed([&] {
      encryption=timed([&] {
        legacy_inputs.clear();
        for(const auto& row:inputs) legacy_inputs.push_back(legacy_packing.encrypt(row));
      });
      addition=timed(legacy_reduce);
      decryption=timed([&] { answer=legacy_packing.decrypt(legacy_keys.secret_key,legacy_sum); });
    });
    check(answer==expected);
    if(record) {
      legacy.encrypt.push_back(encryption); legacy.aggregate.push_back(addition);
      legacy.decrypt.push_back(decryption); legacy.end_to_end.push_back(wall);
    }
  };
  he_pipeline(false); hcs_pipeline(false); legacy_pipeline(false);
  for(unsigned sample=0;sample<samples;++sample) {
    // Rotate which implementation runs first on each sample.
    for(unsigned offset=0;offset<3;++offset) {
      switch((sample+offset)%3) {
        case 0: he_pipeline(true); break;
        case 1: hcs_pipeline(true); break;
        case 2: legacy_pipeline(true); break;
      }
    }
    const auto h=[&] { he.hot_aggregate.push_back(timed([&] { for(unsigned i=0;i<loops;++i) he_reduce(); })/loops); };
    const auto l=[&] { hcs.hot_aggregate.push_back(timed([&] { for(unsigned i=0;i<loops;++i) hcs_reduce(); })/loops); };
    const auto g=[&] { legacy.hot_aggregate.push_back(timed([&] { for(unsigned i=0;i<loops;++i) legacy_reduce(); })/loops); };
    for(unsigned offset=0;offset<3;++offset) {
      switch((sample+offset)%3) { case 0:h();break; case 1:l();break; case 2:g();break; }
    }
    check(packing.decrypt(sk,our_sum)==expected);
    mpz_class decoded;
    pcs_decrypt(external_sk.get(),decoded.get_mpz_t(),their_sum.get_mpz_t());
    check(unpack(decoded,lanes,packing.lane_bits())==expected);
    check(legacy_packing.decrypt(legacy_keys.secret_key,legacy_sum)==expected);
    std::cout << "Sample " << sample+1 << '/' << samples << " verified\n" << std::flush;
  }
  // Both directions of ciphertext interoperability, every input and final sum.
  for(unsigned i=0;i<rows;++i) {
    mpz_class c=ours[i].ciphertext().value(), decoded;
    pcs_decrypt(external_sk.get(),decoded.get_mpz_t(),c.get_mpz_t());
    check(decoded==pack(inputs[i],packing.lane_bits()));
    check(sk.decrypt(pk.import_ciphertext(theirs[i]))==decoded);
    check(legacy_keys.secret_key.decrypt(legacy_keys.public_key.import_ciphertext(c))==decoded);
    check(sk.decrypt(pk.import_ciphertext(legacy_inputs[i].ciphertext().value()))==decoded);
  }
  auto imported=pk.import_ciphertext(their_sum);
  check(sk.decrypt(imported)==sk.decrypt_reference(imported));
  check(unpack(sk.decrypt(imported),lanes,packing.lane_bits())==expected);
  mpz_class our_raw=our_sum.ciphertext().value(), decoded;
  pcs_decrypt(external_sk.get(),decoded.get_mpz_t(),our_raw.get_mpz_t());
  check(unpack(decoded,lanes,packing.lane_bits())==expected);
  std::cout << std::fixed << std::setprecision(4)
            << "\nMedian ms                 libhcs    HE-MAN GMP    HE-MAN OpenSSL   libhcs / new\n";
  auto line=[&](const char* label,const auto& a,const auto& b,const auto& c) {
    std::cout << std::left << std::setw(25) << label << std::right << std::setw(10) << median(a)
              << std::setw(14) << median(b) << std::setw(18) << median(c)
              << std::setw(15) << median(a)/median(c) << "x\n";
  };
  line("Encrypt packed inputs",hcs.encrypt,legacy.encrypt,he.encrypt);
  line("Aggregate (hot)",hcs.hot_aggregate,legacy.hot_aggregate,he.hot_aggregate);
  line("Decrypt + unpack",hcs.decrypt,legacy.decrypt,he.decrypt);
  line("Actual end to end",hcs.end_to_end,legacy.end_to_end,he.end_to_end);
  std::cout << "New / original HE-MAN end-to-end speedup: " << median(legacy.end_to_end)/median(he.end_to_end) << "x\n";
  std::cout << "Both libraries receive identical 31-bit lane packing. No scalar-vs-packed headline.\n"
            << "libhcs: GMP default RNG + mpz_powm; HE-MAN: OpenSSL CSPRNG + constant-time pow (GMP/OpenSSL).\n"
            << "Output correctness and cross-library decryption verified; keys never saved.\n";
  if(!output.empty()) {
    std::ofstream json(output);
    if(!json) throw std::runtime_error("Cannot open output");
    json << std::setprecision(12) << "{\n\"schema_version\":2,\n\"hardware\":" << std::quoted(hardware())
         << ",\n\"core_sha256\":" << std::quoted(HE_CORE_SHA)
         << ",\n\"benchmark_sha256\":" << std::quoted(HE_BENCH_SHA)
         << ",\n\"api_sha256\":" << std::quoted(HE_API_SHA)
         << ",\n\"build_type\":" << std::quoted(HE_BUILD_TYPE)
         << ",\n\"compiler\":" << std::quoted(__VERSION__)
         << ",\n\"gmp\":" << std::quoted(gmp_version)
         << ",\n\"openssl\":" << std::quoted(OPENSSL_VERSION_TEXT)
         << ",\n\"libhcs_revision\":" << std::quoted(HCS_REVISION)
         << ",\n\"bits\":" << bits << ",\n\"rows\":" << rows << ",\n\"lanes\":" << lanes
         << ",\n\"lane_bits\":" << packing.lane_bits() << ",\n\"max_terms\":32768,\n\"samples\":" << samples
         << ",\n\"loops\":" << loops << ",\n\"threads\":1,\n\"same_key\":true,\n\"same_packing\":true,\n\"he_man\":";
    report(json,he); json << ",\n\"libhcs\":"; report(json,hcs);
    json << ",\n\"he_man_gmp\":"; report(json,legacy);
    json << ",\n\"verified\":true,\n\"cross_decryption_verified\":true\n}\n";
    json.close(); if(!json) throw std::runtime_error("Output write failed");
  }
  return 0;
} catch(const std::exception& e) { std::cerr << "error: " << e.what() << '\n'; return 1; }
