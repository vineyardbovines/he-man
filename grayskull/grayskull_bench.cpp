// One public-key BFV encryption of 2,048 counters: OpenFHE vs Grayskull.
// Both sides draw from OpenSSL's private DRBG (as HE-MAN's adapter does), so the
// comparison is the encryptor, not the randomness source.
#include "grayskull.hpp"

#include <math/distributiongenerator.h>
#include <openssl/rand.h>

#include <chrono>
#include <iostream>
#include <random>

using namespace lbcrypto;
using clk = std::chrono::steady_clock;

static void openssl_fill(void*, uint32_t* out, size_t n) {
    if (RAND_priv_bytes(reinterpret_cast<unsigned char*>(out), static_cast<int>(n * 4)) != 1) throw std::runtime_error("RAND_priv_bytes");
}
class OpenSSLBuffered final : public PRNG {  // like HE-MAN's adapter: 16 KiB at a time
  public:
    result_type operator()() override {
        if (pos_ == buf_.size()) openssl_fill(nullptr, buf_.data(), buf_.size()), pos_ = 0;
        return buf_[pos_++];
    }

  private:
    std::array<uint32_t, 4096> buf_{};
    size_t pos_ = buf_.size();
};
static PRNG* make_openssl() { return new OpenSSLBuffered(); }

static bool prime(uint64_t n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}

template <typename F>
static double median_us(F f, int reps = 2000, int rounds = 9) {
    std::vector<double> r;
    for (int k = 0; k < rounds; k++) {
        f();
        auto t = clk::now();
        for (int i = 0; i < reps; i++) f();
        r.push_back(std::chrono::duration<double, std::micro>(clk::now() - t).count() / reps);
    }
    std::sort(r.begin(), r.end());
    return r[r.size() / 2];
}

int main(int argc, char** argv) {
    bool blake = argc > 1 && std::string(argv[1]) == "blake2";
    if (!blake) PseudoRandomNumberGenerator::GRAYSKULL_SET_FACTORY(make_openssl);
    uint64_t t = ((2 * 65535ULL * 32) / 65536 + 1) * 65536 + 1;
    while (!prime(t)) t += 65536;
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);
    p.SetMultiplicativeDepth(0);
    p.SetPlaintextModulus(t);
    p.SetEvalAddCount(32);
    p.SetKeySwitchTechnique(BV);
    p.SetDigitSize(20);
    p.SetScalingModSize(54);
    auto cc = GenCryptoContext(p);
    cc->Enable(PKE);
    cc->Enable(LEVELEDSHE);
    auto keys = cc->KeyGen();
    grayskull::Encryptor gs(cc, keys.publicKey);

    std::mt19937_64 r(1);
    std::vector<int64_t> v(2048);
    std::vector<uint64_t> u(2048);
    for (int i = 0; i < 2048; i++) u[i] = static_cast<uint64_t>(v[i] = static_cast<int64_t>(r() % 65536));

    double openfhe = median_us([&] { auto c = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v)); });
    double gs_ct = median_us([&] {
        grayskull::Words w(openssl_fill, nullptr);
        auto c = gs.encrypt(v, w);
    });
    alignas(64) static uint64_t c0[2048], c1[2048];
    double gs_raw = median_us([&] {
        grayskull::Words w(openssl_fill, nullptr);
        gs.encrypt_raw(u.data(), 2048, w, c0, c1);
    });
    static uint32_t words[grayskull::Words::CAP];
    double rng = median_us([&] { openssl_fill(nullptr, words, grayskull::Words::CAP); });

    std::cout << "one public-key encryption of 2,048 16-bit counters (N=2048, 54-bit q), "
              << (blake ? "OpenFHE with BLAKE2" : "OpenSSL private DRBG on both sides") << ":\n"
              << "  OpenFHE  MakePackedPlaintext + Encrypt   " << openfhe << " us\n"
              << "  Grayskull, as an OpenFHE Ciphertext      " << gs_ct << " us   (" << openfhe / gs_ct << "x)\n"
              << "  Grayskull, raw polynomials               " << gs_raw << " us   (" << openfhe / gs_raw << "x)\n"
              << "    of which: 8,448 DRBG words           " << rng << " us\n";
}
