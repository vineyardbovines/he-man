// Grayskull must be indistinguishable from OpenFHE: given the same PRNG words, the
// same ciphertext bytes. Every check below compares against OpenFHE itself.
#include "grayskull.hpp"

#include <ciphertext-ser.h>
#include <cryptocontext-ser.h>
#include <math/distributiongenerator.h>
#include <scheme/bfvrns/bfvrns-ser.h>

#include <iostream>
#include <random>
#include <sstream>

using namespace lbcrypto;

// ---- a deterministic, resettable PRNG for OpenFHE and Grayskull to share in tests
static uint64_t g_state;
static uint32_t next_word() {
    uint64_t z = (g_state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return static_cast<uint32_t>(z ^ (z >> 31));
}
class Replay final : public PRNG {
  public:
    result_type operator()() override { return next_word(); }
};
static PRNG* make_replay() { return new Replay(); }
static void fill_from_openfhe(void*, uint32_t* out, size_t n) {
    auto& g = PseudoRandomNumberGenerator::GetPRNG();
    for (size_t i = 0; i < n; i++) out[i] = g();
}

// feeds two fixed words to OpenFHE's sampler
class TwoWords final : public PRNG {
  public:
    uint32_t w[2]{};
    int i = 0;
    result_type operator()() override { return w[i++ & 1]; }
};

static int fails = 0;
static void check(bool ok, const std::string& what) {
    std::cout << (ok ? "ok:   " : "FAIL: ") << what << "\n";
    fails += !ok;
}
static std::string bytes(const Ciphertext<DCRTPoly>& ct) {
    std::stringstream ss;
    Serial::Serialize(ct, ss, SerType::BINARY);
    return ss.str();
}
static bool prime(uint64_t n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}

// he-man's counter context (counters.cpp), for the given declared parameters
static CryptoContext<DCRTPoly> heman_context(unsigned input_bits, unsigned terms, int scaling_bits = 54) {
    uint64_t maxin = (uint64_t{1} << input_bits) - 1, t = ((2 * maxin * terms) / 65536 + 1) * 65536 + 1;
    while (!prime(t)) t += 65536;
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);
    p.SetMultiplicativeDepth(0);
    p.SetPlaintextModulus(t);
    p.SetEvalAddCount(terms);
    p.SetKeySwitchTechnique(BV);
    p.SetDigitSize(20);
    p.SetScalingModSize(scaling_bits);
    auto cc = GenCryptoContext(p);
    cc->Enable(PKE);
    cc->Enable(LEVELEDSHE);
    return cc;
}

int main() {
    PseudoRandomNumberGenerator::GRAYSKULL_SET_FACTORY(make_replay);
    g_state = 1;

    auto cc = heman_context(16, 32);
    auto keys = cc->KeyGen();
    grayskull::Encryptor gs(cc, keys.publicKey);
    std::cout << "ring N=" << cc->GetRingDimension() << ", q=" << gs.q() << " (" << 64 - __builtin_clzll(gs.q())
              << " bits), t=" << gs.t() << "\n";

    // 1. the Gaussian sampler, word pair by word pair, against OpenFHE's
    {
        auto rp = std::dynamic_pointer_cast<CryptoParametersRLWE<DCRTPoly>>(cc->GetCryptoParameters());
        const auto& dgg = rp->GetDiscreteGaussianGenerator();
        grayskull::Gaussian g;
        g.init(dgg.GetStd());
        TwoWords tw;
        std::mt19937_64 r(7);
        uint64_t bad = 0, n = 0;
        auto one = [&](uint32_t w0, uint32_t w1) {
            tw.w[0] = w0, tw.w[1] = w1, tw.i = 0;
            const int64_t want = dgg.GenerateInt(tw);
            bad += want != g.sample(w0, w1) || want != g.fast(w0, w1);
            n++;
        };
        for (int i = 0; i < 4000000; i++) one(static_cast<uint32_t>(r()), static_cast<uint32_t>(r()));
        const uint32_t edge[] = {0, 1, 2, 0x7fffffff, 0x80000000, 0x80000001, 0xfffffffe, 0xffffffff};
        for (uint32_t a : edge)
            for (uint32_t b : edge) one(a, b);
        // every table threshold, and the words on either side of it
        for (double v : g.vals)
            for (double side : {-1.0, 1.0}) {
                double u = 0.5 + side * (v + g.a / 2);
                if (u < 0 || u >= 1) continue;
                uint64_t W = static_cast<uint64_t>(std::ldexp(u, 64));
                for (int64_t d = -4; d <= 4; d++) one(static_cast<uint32_t>(W + d), static_cast<uint32_t>((W + d) >> 32));
            }
        // and both ends of every bucket the lookup table resolves without the exact path
        const uint32_t sh = 64 - grayskull::Gaussian::TBITS;
        for (uint32_t bk = 0; bk < grayskull::Gaussian::BUCKETS; bk++)
            for (uint64_t W : {uint64_t{bk} << sh, (uint64_t{bk} << sh) | ((uint64_t{1} << sh) - 1)})
                one(static_cast<uint32_t>(W), static_cast<uint32_t>(W >> 32));
        size_t exact = 0;
        for (auto v : g.table) exact += v == grayskull::Gaussian::EXACT;
        check(bad == 0, "Gaussian: " + std::to_string(n) + " word pairs sample exactly as OpenFHE does (table and exact paths; " +
                                std::to_string(exact) + " of " + std::to_string(grayskull::Gaussian::BUCKETS) + " buckets use the exact path)");
    }

#if defined(__ARM_NEON)
    // 1b. the NEON inverse transform mod t against the scalar one
    {
        grayskull::Ntt nt;
        uint64_t t = gs.t(), r0 = 0;
        for (uint64_t x = 2;; x++) /* any primitive 4096th root; equality is what is checked */
            if (r0 = grayskull::powmod(x, (t - 1) / grayskull::M, t); grayskull::powmod(r0, grayskull::N, t) == t - 1) break;
        nt.init(t, r0);
        grayskull::InttNeon nn;
        nn.init(nt);
        std::mt19937_64 r(9);
        int same = 0, n = 2000;
        alignas(64) static uint64_t a[grayskull::N], b[grayskull::N], c[grayskull::N];
        for (int k = 0; k < n; k++) {
            for (uint32_t i = 0; i < grayskull::N; i++) a[i] = k == 0 ? t - 1 : k == 1 ? 0 : r() % t;
            std::copy(a, a + grayskull::N, b);
            nt.inverse_small(b);
            nn.inverse(a, c);
            same += std::equal(b, b + grayskull::N, c);
        }
        check(same == n, std::to_string(same) + "/" + std::to_string(n) + " NEON inverse transforms mod t match the scalar one");
    }
#endif

    // 2. byte-identical ciphertexts, lanes from 1 to 2048, slots up to t-1
    {
        std::mt19937_64 r(42);
        const size_t lanes[] = {1, 7, 64, 1024, 2047, 2048};
        int same = 0, trials = 0, decrypts = 0;
        for (int trial = 0; trial < 300; trial++) {
            size_t n = lanes[trial % 6];
            std::vector<int64_t> v(n);
            for (auto& x : v) x = static_cast<int64_t>(trial % 5 == 4 ? r() % gs.t() : r() % 65536);
            uint64_t seed = r();
            g_state = seed;
            auto ref = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v));
            g_state = seed;
            grayskull::Words w(fill_from_openfhe, nullptr);
            auto got = gs.encrypt(v, w);
            same += bytes(ref) == bytes(got);
            trials++;
            Plaintext pt;
            cc->Decrypt(keys.secretKey, got, &pt);
            pt->SetLength(n);
            std::vector<int64_t> want(v);
            for (auto& x : want)
                if (x > static_cast<int64_t>(gs.t() / 2)) x -= static_cast<int64_t>(gs.t()); /* centered decode */
            decrypts += pt->GetPackedValue() == want;
        }
        check(same == trials, std::to_string(same) + "/" + std::to_string(trials) +
                                      " Grayskull ciphertexts serialize to exactly OpenFHE's bytes");
        check(decrypts == trials, std::to_string(decrypts) + "/" + std::to_string(trials) + " decrypt correctly with OpenFHE");
    }

    // 2a. Prefetch has a per-call contract, not sequential stream equivalence.
    // Seed once for two encryptions on each side, without resetting between calls.
    {
        const uint64_t seed = 12345;
        std::vector<int64_t> v(2048, 7);
        g_state = seed;
        auto ref1 = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v));
        const auto ref_state1 = g_state;
        auto ref2 = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v));
        g_state = seed;
        auto one = [&] {
            grayskull::Words w(fill_from_openfhe, nullptr);
            return gs.encrypt(v, w);
        };
        auto got1 = one();
        const auto prefetched_state1 = g_state;
        auto got2 = one();
        check(bytes(ref1) == bytes(got1), "per-call replay: first ciphertext matches");
        check(ref_state1 != prefetched_state1 && bytes(ref2) != bytes(got2),
              "sequential replay: discarded prefetch advances the next encryption");
        // Align the second call's starting position; byte identity returns.
        g_state = prefetched_state1;
        auto aligned2 = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v));
        check(bytes(aligned2) == bytes(got2), "per-call replay: second ciphertext matches at the same stream offset");
        Plaintext pt;
        cc->Decrypt(keys.secretKey, got2, &pt);
        pt->SetLength(v.size());
        check(pt->GetPackedValue() == v, "sequential replay: second Grayskull ciphertext decrypts correctly");
    }

    // 2b. byte identity for other plaintext moduli on the same ring, including t >= 2^23,
    //     which uses the scalar inverse transform instead of NEON
    {
        const unsigned shapes[][2] = {{1, 1}, {8, 5}, {16, 128}, {4, 131072}};
        for (auto& sh : shapes) {
            auto c = heman_context(sh[0], sh[1]);
            auto k = c->KeyGen();
            std::unique_ptr<grayskull::Encryptor> e;
            try {
                e = std::make_unique<grayskull::Encryptor>(c, k.publicKey);
            } catch (const std::invalid_argument&) {
                std::cout << "      (" << sh[0] << "-bit inputs, " << sh[1] << " terms: OpenFHE chose another ring)\n";
                continue;
            }
            std::mt19937_64 r(sh[0] * 1000003u + sh[1]);
            int same = 0, trials = 40;
            for (int trial = 0; trial < trials; trial++) {
                std::vector<int64_t> v(trial % 2 ? 2048 : 1 + r() % 2048);
                for (auto& x : v) x = static_cast<int64_t>(r() % e->t());
                uint64_t seed = r();
                g_state = seed;
                auto ref = c->Encrypt(k.publicKey, c->MakePackedPlaintext(v));
                g_state = seed;
                grayskull::Words w(fill_from_openfhe, nullptr);
                same += bytes(ref) == bytes(e->encrypt(v, w));
            }
            check(same == trials, std::to_string(same) + "/" + std::to_string(trials) + " byte-identical with t=" + std::to_string(e->t()) +
                                          (e->t() < (1u << 23) ? " (NEON inverse)" : " (scalar inverse)"));
        }
    }

    // 3. Grayskull and OpenFHE ciphertexts add together
    {
        std::vector<int64_t> a(2048), b(2048), sum(2048);
        for (int i = 0; i < 2048; i++) a[i] = i, b[i] = 65535 - i, sum[i] = 65535;
        grayskull::Words w(fill_from_openfhe, nullptr);
        auto ct = cc->EvalAdd(gs.encrypt(a, w), cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(b)));
        Plaintext pt;
        cc->Decrypt(keys.secretKey, ct, &pt);
        pt->SetLength(2048);
        check(pt->GetPackedValue() == sum, "Grayskull + OpenFHE ciphertexts sum correctly");
    }

    // 4. it refuses every context that isn't the one ring
    {
        auto refuses = [](CryptoContext<DCRTPoly> c) {
            try {
                grayskull::Encryptor e(c, c->KeyGen().publicKey);
            } catch (const std::invalid_argument&) {
                return true;
            }
            return false;
        };
        check(refuses(heman_context(16, 32768)), "refuses a larger ring (16-bit inputs, 32,768 terms)");
        check(refuses(heman_context(16, 32, 30)), "refuses a two-prime modulus");
    }

    // 5. A custom process-wide packing root may disagree with the context's
    // encoding parameters. Merely inspecting GetPlaintextRootOfUnity misses it.
    {
        const auto context_root = cc->GetEncodingParams()->GetPlaintextRootOfUnity();
        auto stock = std::make_shared<EncodingParamsImpl>(gs.t());
        PackedEncoding::SetParams(grayskull::M, stock);
        const auto root = stock->GetPlaintextRootOfUnity().ConvertToInt<uint64_t>();
        auto custom = std::make_shared<EncodingParamsImpl>(gs.t());
        const auto alternate = grayskull::powmod(root, 3, gs.t());
        check(alternate != root && grayskull::powmod(alternate, grayskull::N, gs.t()) == gs.t() - 1,
              "custom packing probe uses another valid primitive root");
        custom->SetPlaintextRootOfUnity(NativeInteger(alternate));
        // NTT tables are cached by modulus too. Clear both integer-width caches
        // so this models a custom root installed before the first packing use.
        ChineseRemainderTransformFTT<NativeVector>().Reset();
        ChineseRemainderTransformFTT<NativeVector32>().Reset();
        PackedEncoding::SetParams(grayskull::M, custom);
        check(cc->GetEncodingParams()->GetPlaintextRootOfUnity() == context_root,
              "custom packing cache does not change context encoding parameters");
        bool rejected = false;
        try {
            grayskull::Encryptor e(cc, keys.publicKey);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        check(rejected, "refuses an alternate root in OpenFHE's process-wide packing cache");
        // OpenFHE itself remains correct with the alternate packing root.
        std::vector<int64_t> v(grayskull::N);
        for (size_t i = 0; i < v.size(); ++i) v[i] = static_cast<int64_t>(i + 1);
        Plaintext pt;
        cc->Decrypt(keys.secretKey, cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v)), &pt);
        pt->SetLength(v.size());
        check(pt->GetPackedValue() == v, "OpenFHE fallback supports the alternate packing root");
        ChineseRemainderTransformFTT<NativeVector>().Reset();
        ChineseRemainderTransformFTT<NativeVector32>().Reset();
        PackedEncoding::SetParams(grayskull::M, stock);
        bool accepted = true;
        try {
            grayskull::Encryptor e(cc, keys.publicKey);
        } catch (const std::invalid_argument&) {
            accepted = false;
        }
        check(accepted, "accepts the restored default packing cache");
    }

    std::cout << (fails ? "FAIL" : "ok") << ": grayskull is OpenFHE, byte for byte\n";
    return fails != 0;
}
