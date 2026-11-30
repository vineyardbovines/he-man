// Grayskull: a BFV public-key encryptor that knows exactly one ring.
//
// HE-MAN's counters always land on the same OpenFHE parameters: ring dimension
// 2,048 and a single ~54-bit RNS prime. OpenFHE encrypts through code written for
// every ring, every scheme and every RNS depth. Grayskull is written for that one
// ring, and nothing else.
//
// It is not a new scheme or a new implementation of one: it reproduces OpenFHE's
// own public-key BFV encryption step for step. Given the same stream of PRNG
// words starting at the same offset for each call, its ciphertexts serialize to
// exactly the same bytes as
//     cc->Encrypt(publicKey, cc->MakePackedPlaintext(values))
// which is what the tests check. Same ternary and Gaussian samplers (same words
// in the same order), same encoding, same Q/t scaling, same transforms. Only the
// arithmetic is specialized; the transforms are exact, so any correct algorithm
// gives the same numbers, and linearity lets NTT(e0) + NTT(m) become NTT(e0 + m).
// Words prefetches and discards unused output, so consecutive encryptions do not
// preserve OpenFHE's PRNG position. Byte identity is a per-call replay guarantee.
//
// The constructor refuses any context that isn't the one ring.
#pragma once

#include <openfhe.h>

#include <algorithm>
#include <chrono>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>
#if defined(__ARM_NEON)
#include <arm_neon.h>
#endif

// Test and demo programs register a deterministic or OpenSSL PRNG with OpenFHE. The
// registration function is SetPRNGFactory in HE-MAN's patched OpenFHE, and
// SetPRNGEngineFactory in the version proposed upstream.
#ifndef GRAYSKULL_SET_FACTORY
#define GRAYSKULL_SET_FACTORY SetPRNGEngineFactory
#endif

namespace grayskull {

#ifdef GRAYSKULL_PROFILE
inline double prof[8];
struct Lap {
    std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now();
    void operator()(int k) {
        auto n = std::chrono::steady_clock::now();
        prof[k] += std::chrono::duration<double, std::micro>(n - t).count();
        t = n;
    }
};
#define GS_LAP(k) lap(k)
#else
struct Lap { void operator()(int) {} };
#define GS_LAP(k)
#endif

constexpr uint32_t N = 2048, LOGN = 11, M = 2 * N;

using u64 = uint64_t;
__extension__ typedef unsigned __int128 u128; /* GCC -Wpedantic: an extension, deliberately */

inline u64 mulhi(u64 a, u64 b) { return static_cast<u64>((static_cast<u128>(a) * b) >> 64); }
inline u64 mulmod(u64 a, u64 b, u64 m) { return static_cast<u64>((static_cast<u128>(a) * b) % m); }
inline u64 powmod(u64 b, u64 e, u64 m) {
    u64 r = 1;
    for (b %= m; e; e >>= 1, b = mulmod(b, b, m))
        if (e & 1) r = mulmod(r, b, m);
    return r;
}
inline u64 invmod(u64 a, u64 m) { return powmod(a, m - 2, m); } /* m prime */
inline uint32_t brv(uint32_t x) {
    uint32_t r = 0;
    for (uint32_t i = 0; i < LOGN; i++) r |= ((x >> i) & 1) << (LOGN - 1 - i);
    return r;
}
// Shoup: a*w mod m in [0, 2m), any a < 2^64, given ws = floor(w * 2^64 / m), w < m < 2^62
inline u64 shoup(u64 a, u64 w, u64 ws, u64 m) { return a * w - mulhi(a, ws) * m; }
inline u64 shoup_const(u64 w, u64 m) { return static_cast<u64>((static_cast<u128>(w) << 64) / m); }

// Negacyclic NTT over Z_m for the one ring size, in OpenFHE's convention: input in
// standard order, output in bit-reversed order, root table T[brv(i)] = psi^i.
struct Ntt {
    u64 m = 0, n_inv = 0, n_inv_s = 0;
    std::array<u64, N> w{}, ws{}, wi{}, wis{};

    void init(u64 modulus, u64 psi) {
        m = modulus;
        u64 x = 1, xi = 1, psi_inv = invmod(psi, m);
        for (uint32_t i = 0; i < N; i++) {
            uint32_t r = brv(i);
            w[r] = x, ws[r] = shoup_const(x, m);
            wi[r] = xi, wis[r] = shoup_const(xi, m);
            x = mulmod(x, psi, m), xi = mulmod(xi, psi_inv, m);
        }
        n_inv = invmod(N, m), n_inv_s = shoup_const(n_inv, m);
    }

    // Cooley–Tukey with deferred reduction. Every butterfly output is below the previous
    // bound plus 2m, so after 11 stages values are below 23m: under 2^59 for m < 2^54,
    // and no butterfly needs a compare. One fixed chain reduces at the end.
    void forward(u64* a) const {
        const u64 m2 = 2 * m;
        uint32_t h = 1, t = N / 2;
        for (; t >= 4; h <<= 1, t >>= 1)
            for (uint32_t i = 0; i < h; i++) {
                const u64 W = w[h + i], Ws = ws[h + i];
                u64 *x = a + 2 * i * t, *y = x + t;
                for (uint32_t j = 0; j < t; j++) {
                    u64 T = shoup(y[j], W, Ws, m), X = x[j];
                    x[j] = X + T;
                    y[j] = X - T + m2;
                }
            }
        for (uint32_t i = 0; i < h; i++, a += 4) { /* t = 2 */
            const u64 W = w[h + i], Ws = ws[h + i];
            u64 T0 = shoup(a[2], W, Ws, m), T1 = shoup(a[3], W, Ws, m), X0 = a[0], X1 = a[1];
            a[0] = X0 + T0, a[1] = X1 + T1, a[2] = X0 - T0 + m2, a[3] = X1 - T1 + m2;
        }
        a -= N, h <<= 1;
        for (uint32_t i = 0; i < h; i++, a += 2) { /* t = 1, then reduce from [0, 23m) */
            const u64 W = w[h + i], Ws = ws[h + i];
            u64 T = shoup(a[1], W, Ws, m), X = a[0];
            a[0] = reduce23(X + T), a[1] = reduce23(X - T + m2);
        }
    }
    // The three forward transforms of an encryption (v, e0 + m, e1) in lockstep: each
    // twiddle is loaded once, and three independent multiply chains overlap. Same math as
    // forward(), but the outputs are left in [0, 23m): the caller reduces once, after the
    // last addition.
    void forward3(u64* a, u64* b, u64* c) const {
        const u64 m2 = 2 * m;
        uint32_t h = 1, t = N / 2;
        for (; t >= 2; h <<= 1, t >>= 1)
            for (uint32_t i = 0; i < h; i++) {
                const u64 W = w[h + i], Ws = ws[h + i];
                const uint32_t o = 2 * i * t;
                for (uint32_t j = o; j < o + t; j++) {
                    u64 Ta = shoup(a[j + t], W, Ws, m), Tb = shoup(b[j + t], W, Ws, m), Tc = shoup(c[j + t], W, Ws, m);
                    u64 Xa = a[j], Xb = b[j], Xc = c[j];
                    a[j] = Xa + Ta, b[j] = Xb + Tb, c[j] = Xc + Tc;
                    a[j + t] = Xa - Ta + m2, b[j + t] = Xb - Tb + m2, c[j + t] = Xc - Tc + m2;
                }
            }
        for (uint32_t i = 0; i < h; i++) { /* t = 1; outputs stay below 23m, unreduced */
            const u64 W = w[h + i], Ws = ws[h + i];
            for (u64* p : {a, b, c}) {
                u64 T = shoup(p[2 * i + 1], W, Ws, m), X = p[2 * i];
                p[2 * i] = X + T, p[2 * i + 1] = X - T + m2;
            }
        }
    }
    // reduces any v < 32m to [0, m)
    u64 reduce23(u64 v) const {
        v = v >= 16 * m ? v - 16 * m : v;
        v = v >= 8 * m ? v - 8 * m : v;
        v = v >= 4 * m ? v - 4 * m : v;
        v = v >= 2 * m ? v - 2 * m : v;
        return v >= m ? v - m : v;
    }

    // Gentleman–Sande inverse for a small modulus (m < 2^50): sums double each stage and
    // stay below 2^11 * 2m < 2^62, differences go through Shoup, so nothing else reduces.
    void inverse_small(u64* a) const {
        u64 B = m; /* every value is below B at the start of a stage */
        for (uint32_t h = N / 2, t = 1; h >= 1; h >>= 1, t <<= 1, B = 2 * B > 2 * m ? 2 * B : 2 * m)
            for (uint32_t i = 0; i < h; i++) {
                const u64 W = wi[h + i], Ws = wis[h + i];
                u64 *x = a + 2 * i * t, *y = x + t;
                for (uint32_t j = 0; j < t; j++) {
                    u64 X = x[j], Y = y[j];
                    x[j] = X + Y;
                    y[j] = shoup(X - Y + B, W, Ws, m);
                }
            }
        for (uint32_t i = 0; i < N; i++) {
            u64 v = shoup(a[i], n_inv, n_inv_s, m);
            a[i] = v >= m ? v - m : v;
        }
    }

    // exact inverse of forward (Gentleman–Sande), output in [0, m)
    void inverse(u64* a) const {
        const u64 m2 = 2 * m;
        for (uint32_t h = N / 2, t = 1; h >= 1; h >>= 1, t <<= 1)
            for (uint32_t i = 0; i < h; i++) {
                const u64 W = wi[h + i], Ws = wis[h + i];
                u64 *x = a + 2 * i * t, *y = x + t;
                for (uint32_t j = 0; j < t; j++) {
                    u64 X = x[j], Y = y[j];
                    u64 S = X + Y;
                    x[j] = S >= m2 ? S - m2 : S;
                    y[j] = shoup(X - Y + m2, W, Ws, m);
                }
            }
        for (uint32_t i = 0; i < N; i++) {
            u64 v = shoup(a[i], n_inv, n_inv_s, m);
            a[i] = v >= m ? v - m : v;
        }
    }
};

#if defined(__ARM_NEON)
// The inverse NTT mod the plaintext modulus t (< 2^30), four lanes at a time in signed
// 32-bit arithmetic with Barrett multiplication ("Neon NTT", Becker et al. 2021):
//     r = a*b - t * round(a * b' / 2^31),  b' = round(b * 2^31 / t)
// gives r = a*b mod t exactly with |r| < t * (|a| / 2^32 + 1/2), so any |a| < 2^31 lands
// in (-t, t) without wrapping. Values entering stage s are below 2^s * t; for t < 2^23 one
// Barrett reduction of the sums after stage 7 keeps every sum and difference below 2^31.
// The result equals Ntt::inverse_small's, and the tests check that it does.
struct InttNeon {
    int32_t t = 0;
    // per stage h: twiddles (and their Barrett twists) in the lane order that stage loads
    std::array<int32_t, N> w{}, wt{};    /* index h + i, for distances >= 4 and 1 */
    std::array<int32_t, N> w2{}, w2t{};  /* distance 2: each twiddle twice */
    int32_t n_inv = 0, n_inv_t = 0, one_t = 0;

    static int32_t twist(int64_t b, int64_t t) { return static_cast<int32_t>((b * (int64_t{1} << 31) + t / 2) / t); }

    void init(const Ntt& ref) {
        if (ref.m >= (u64{1} << 23)) throw std::invalid_argument("grayskull: NEON INTT needs t < 2^23");
        t = static_cast<int32_t>(ref.m);
        for (uint32_t k = 1; k < N; k++) w[k] = static_cast<int32_t>(ref.wi[k]), wt[k] = twist(static_cast<int64_t>(ref.wi[k]), t);
        for (uint32_t i = 0; i < N / 4; i++) /* distance 2 is the stage h = N/4 */
            w2[2 * i] = w2[2 * i + 1] = w[N / 4 + i], w2t[2 * i] = w2t[2 * i + 1] = wt[N / 4 + i];
        n_inv = static_cast<int32_t>(ref.n_inv), n_inv_t = twist(static_cast<int64_t>(ref.n_inv), t), one_t = twist(1, t);
    }

    static int32x4_t mul(int32x4_t a, int32x4_t b, int32x4_t bt, int32x4_t T) {
        return vmlsq_s32(vmulq_s32(a, b), vqrdmulhq_s32(a, bt), T);
    }

    // in: values in [0, t) in bit-reversed (evaluation) order; out: coefficients in [0, t)
    void inverse(const u64* in, u64* out) const {
        alignas(64) int32_t a[N];
        for (uint32_t i = 0; i < N; i++) a[i] = static_cast<int32_t>(in[i]);
        const int32x4_t T = vdupq_n_s32(t);
        { /* distance 1, h = N/2: vld2 splits even (x) and odd (y) elements */
            const uint32_t h = N / 2;
            for (uint32_t i = 0; i < h; i += 4) {
                int32x4x2_t v = vld2q_s32(a + 2 * i);
                int32x4_t x = v.val[0], y = v.val[1];
                v.val[0] = vaddq_s32(x, y);
                v.val[1] = mul(vsubq_s32(x, y), vld1q_s32(&w[h + i]), vld1q_s32(&wt[h + i]), T);
                vst2q_s32(a + 2 * i, v);
            }
        }
        { /* distance 2, h = N/4: vld2 on 64-bit pairs splits (x0 x1) from (y0 y1) */
            const uint32_t h = N / 4;
            for (uint32_t i = 0; i < h; i += 2) {
                int64x2x2_t v = vld2q_s64(reinterpret_cast<int64_t*>(a + 4 * i));
                int32x4_t x = vreinterpretq_s32_s64(v.val[0]), y = vreinterpretq_s32_s64(v.val[1]);
                v.val[0] = vreinterpretq_s64_s32(vaddq_s32(x, y));
                v.val[1] = vreinterpretq_s64_s32(mul(vsubq_s32(x, y), vld1q_s32(&w2[2 * i]), vld1q_s32(&w2t[2 * i]), T));
                vst2q_s64(reinterpret_cast<int64_t*>(a + 4 * i), v);
            }
        }
        /* distances 4 .. N/2; stage 7's sums are reduced (see above) */
        const int32x4_t one = vdupq_n_s32(1), onet = vdupq_n_s32(one_t);
        int stage = 2;
        for (uint32_t h = N / 8, d = 4; h >= 1; h >>= 1, d <<= 1, stage++) {
            const bool reduce = stage == 7;
            for (uint32_t i = 0; i < h; i++) {
                const int32x4_t W = vdupq_n_s32(w[h + i]), Wt = vdupq_n_s32(wt[h + i]);
                int32_t *x = a + 2 * i * d, *y = x + d;
                for (uint32_t j = 0; j < d; j += 4) {
                    int32x4_t X = vld1q_s32(x + j), Y = vld1q_s32(y + j), S = vaddq_s32(X, Y);
                    vst1q_s32(x + j, reduce ? mul(S, one, onet, T) : S);
                    vst1q_s32(y + j, mul(vsubq_s32(X, Y), W, Wt, T));
                }
            }
        }
        const int32x4_t ni = vdupq_n_s32(n_inv), nit = vdupq_n_s32(n_inv_t);
        for (uint32_t i = 0; i < N; i += 4) {
            int32x4_t r = mul(vld1q_s32(a + i), ni, nit, T);                /* (-t, t) */
            r = vaddq_s32(r, vandq_s32(T, vshrq_n_s32(r, 31)));                /* [0, t) */
            int64x2_t lo = vmovl_s32(vget_low_s32(r)), hi = vmovl_high_s32(r);
            vst1q_u64(out + i, vreinterpretq_u64_s64(lo));
            vst1q_u64(out + i + 2, vreinterpretq_u64_s64(hi));
        }
        std::memset(a, 0, sizeof a); /* plaintext-derived */
        __asm__ __volatile__("" : : "r"(a) : "memory");
    }
};
#endif

// OpenFHE's discrete Gaussian (inversion sampling, sigma < 300), reproduced exactly:
// same table, same doubles, two 32-bit words per sample, low word first.
struct Gaussian {
    std::vector<double> vals;
    double a = 0;
    static constexpr size_t HEAD = 16;
    static constexpr double LARGEST_BELOW_ONE = 1.0 - std::numeric_limits<double>::epsilon() / 2;

    void init(double std) {
        double M_ = 12.00610553538285;
        int64_t fin = static_cast<int64_t>(std::ceil(std * M_));
        vals.resize(static_cast<size_t>(fin));
        double variance = 2 * std * std, cusum = 0.0;
        for (int64_t x = 1; x <= fin; ++x) vals[static_cast<size_t>(x - 1)] = (cusum += std::exp(-(static_cast<double>(x * x) / variance)));
        a = 1.0 / (2 * cusum + 1.0);
        for (size_t x = 0; x < vals.size(); ++x) vals[x] *= a;
        if (fin > 120) throw std::invalid_argument("grayskull: Gaussian table too wide for the bucket table");

        // The sample is a monotone function of W = w1:w0 on each side of W ~ 2^63: fl(W) is
        // monotone, so are the clamp, u - 0.5, |seed| on each side, tmp and the count. So a
        // bucket of W whose endpoints give the same sample, on the same side, gives that
        // sample everywhere inside. The few buckets that straddle a threshold use the exact
        // path. 4,096 buckets keep the table in 4 KiB, which stays in L1 next to the NTT tables.
        for (uint32_t b = 0; b < BUCKETS; b++) {
            const u64 lo = static_cast<u64>(b) << (64 - TBITS), hi = lo | ((u64{1} << (64 - TBITS)) - 1);
            const int64_t s_lo = sample(static_cast<uint32_t>(lo), static_cast<uint32_t>(lo >> 32));
            const int64_t s_hi = sample(static_cast<uint32_t>(hi), static_cast<uint32_t>(hi >> 32));
            table[b] = (s_lo == s_hi && positive(lo) == positive(hi)) ? static_cast<int8_t>(s_lo) : EXACT;
        }
    }

    static constexpr int8_t EXACT = INT8_MIN;
    static constexpr uint32_t TBITS = 12, BUCKETS = 1u << TBITS;
    std::array<int8_t, BUCKETS> table{};

    static bool positive(u64 W) {
        const double u = (static_cast<double>(static_cast<uint32_t>(W >> 32)) * 0x1p32 + static_cast<double>(static_cast<uint32_t>(W))) * 0x1p-64;
        return std::min(u, LARGEST_BELOW_ONE) - 0.5 > 0.0;
    }
    int64_t fast(uint32_t w0, uint32_t w1) const {
        const int8_t v = table[w1 >> (32 - TBITS)];
        return v != EXACT ? v : sample(w0, w1);
    }

    int64_t sample(uint32_t w0, uint32_t w1) const {
        const double u = (static_cast<double>(w1) * 0x1p32 + static_cast<double>(w0)) * 0x1p-64;
        const double seed = std::min(u, LARGEST_BELOW_ONE) - 0.5;
        const double tmp = std::abs(seed) - a / 2;
        const size_t head = std::min(vals.size(), HEAD);
        size_t below = 0;
        for (size_t i = 0; i < head; ++i) below += static_cast<size_t>(vals[i] < tmp);
        if (below == head) {
            const auto from = vals.begin() + static_cast<std::ptrdiff_t>(head);
            below += static_cast<size_t>(std::lower_bound(from, vals.end(), tmp) - from);
        }
        if (below == vals.size() && tmp > 0.0) throw std::runtime_error("grayskull: Gaussian sample out of table");
        const int64_t mag = (tmp <= 0.0) ? 0 : static_cast<int64_t>(below) + 1;
        return (seed > 0.0) ? mag : -mag;
    }
};

// A stream of 32-bit PRNG words, handed out in exactly the order OpenFHE would draw
// them. One encryption takes about 8,350 words; the buffer is filled once per
// encryption and wiped afterwards, including unused prefetched words. Thus the
// next encryption starts at a different PRNG offset than OpenFHE's next call.
class Words {
  public:
    using Fill = void (*)(void* ctx, uint32_t* out, size_t n);
    static constexpr size_t CAP = 8448;
    Words(Fill fill, void* ctx) : fill_(fill), ctx_(ctx) {}
    ~Words() { wipe(); }
    Words(const Words&) = delete;
    Words& operator=(const Words&) = delete;
    uint32_t next() { return *take(1); }
    // n consecutive words of the stream, in order (n <= CAP)
    const uint32_t* take(size_t n) {
        if (len_ - pos_ < n) {
            size_t rest = len_ - pos_;
            std::memmove(buf_.data(), buf_.data() + pos_, rest * sizeof(uint32_t));
            fill_(ctx_, buf_.data() + rest, CAP - rest);
            pos_ = 0, len_ = CAP;
        }
        const uint32_t* p = buf_.data() + pos_;
        pos_ += n;
        return p;
    }
    void wipe() {
        std::memset(buf_.data(), 0, len_ * sizeof(uint32_t));
        __asm__ __volatile__("" : : "r"(buf_.data()) : "memory"); /* keep the memset */
        pos_ = len_ = 0;
    }

  private:
    Fill fill_;
    void* ctx_;
    std::array<uint32_t, CAP> buf_; /* filled before it is read */
    size_t pos_ = 0, len_ = 0;
};

class Encryptor {
  public:
    using CC = lbcrypto::CryptoContext<lbcrypto::DCRTPoly>;
    using PK = lbcrypto::PublicKey<lbcrypto::DCRTPoly>;
    using CT = lbcrypto::Ciphertext<lbcrypto::DCRTPoly>;

    // Builds the one-ring encryptor for this context and key, or throws if the
    // context is anything else. Draws no randomness.
    Encryptor(const CC& cc, const PK& pk) : cc_(cc), pk_(pk) {
        using namespace lbcrypto;
        auto params = std::dynamic_pointer_cast<CryptoParametersBFVRNS>(cc->GetCryptoParameters());
        if (!params) refuse("not a BFVRNS context");
        auto ep = params->GetElementParams();
        if (cc->GetRingDimension() != N || ep->GetCyclotomicOrder() != M) refuse("ring dimension is not 2048");
        if (ep->GetParams().size() != 1) refuse("more than one RNS prime");
        if (params->GetEncryptionTechnique() != STANDARD) refuse("EXTENDED encryption");
        if (params->GetSecretKeyDist() != UNIFORM_TERNARY) refuse("secret distribution is not uniform ternary");
        if (params->GetNoiseScale() != 1) refuse("noise scale is not 1");
        const auto& dgg = params->GetDiscreteGaussianGenerator();
        if (!(dgg.GetStd() < lbcrypto::KARNEY_THRESHOLD)) refuse("Gaussian is not inversion-sampled");

        q_ = ep->GetParams()[0]->GetModulus().ConvertToInt<u64>();
        t_ = params->GetPlaintextModulus();
        if (q_ >> 58) refuse("RNS prime above 58 bits");
        if (t_ >> 32 || t_ < 2 || (t_ - 1) % M) refuse("plaintext modulus is not a 32-bit prime = 1 mod 4096");
        nttq_.init(q_, ep->GetParams()[0]->GetRootOfUnity().ConvertToInt<u64>());
        ntt_t_.init(t_, min_root(t_));
#if defined(__ARM_NEON)
        if ((neon_t_ = t_ < (u64{1} << 23))) intt_neon_.init(ntt_t_);
#endif
        gauss_.init(dgg.GetStd());

        // [-q]_t and [t^-1]_q, cross-checked against OpenFHE's own precomputations
        neg_q_t_ = (t_ - q_ % t_) % t_;
        t_inv_q_ = invmod(t_ % q_, q_);
        if (params->GetNegQModt(0).ConvertToInt<u64>() != neg_q_t_ || params->GettInvModq()[0].ConvertToInt<u64>() != t_inv_q_)
            refuse("Q/t scaling constants disagree with OpenFHE");
        neg_q_t_s_ = shoup_const(neg_q_t_, t_), t_inv_q_s_ = shoup_const(t_inv_q_, q_);

        // slot permutation, as PackedEncoding::SetParams_2n builds m_toCRTPerm
        for (uint32_t i = 0, cur = 1; i < N / 2; i++, cur = cur * 5 % M) {
            perm_[brv((cur - 1) / 2)] = i;
            uint32_t cof = cur * (M - 1) % M;
            perm_[brv((cof - 1) / 2)] = i + N / 2;
        }

        // the public key in evaluation form, with Shoup constants for the pointwise products
        const auto& pe = pk->GetPublicElements();
        for (size_t k = 0; k < 2; k++) {
            auto p = pe[k];
            if (p.GetFormat() != Format::EVALUATION) refuse("public key not in evaluation form");
            const auto& v = p.GetElementAtIndex(0).GetValues();
            for (uint32_t i = 0; i < N; i++) {
                pk_v_[k][i] = v[i].ConvertToInt<u64>();
                pk_s_[k][i] = shoup_const(pk_v_[k][i], q_);
            }
        }

        // Probe the actual packing cache, not just the context's encoding params:
        // another caller can install a different root via PackedEncoding::SetParams.
        // Encoding the first unit slot gives coefficient k = N^-1 * root^-k,
        // so this nonzero probe distinguishes every primitive root (zero cannot).
        // The plaintext also supplies ciphertext metadata. No randomness is drawn.
        std::vector<int64_t> probe(N, 0);
        probe[0] = 1;
        template_ = cc->MakePackedPlaintext(probe);
        auto encoded = template_->GetCoefficientElement<DCRTPoly>();
        const auto& coefficients = encoded.GetElementAtIndex(0).GetValues();
        std::array<u64, N> expected{};
        expected[0] = 1;
        ntt_t_.inverse_small(expected.data());
        for (uint32_t i = 0; i < N; ++i)
            if (coefficients[i].ConvertToInt<u64>() != expected[i])
                refuse("packed encoding cache uses a different plaintext transform");
    }

    u64 q() const { return q_; }
    u64 t() const { return t_; }

    // c0, c1 in evaluation form, exactly as OpenFHE computes them. values: up to N
    // slots, each < t (missing slots are 0), as MakePackedPlaintext encodes them.
    void encrypt_raw(const u64* values, size_t lanes, Words& rng, u64* c0, u64* c1) const {
        if (lanes > N) throw std::invalid_argument("grayskull: more than 2048 slots");
        alignas(64) u64 m[N], v[N], e1[N];
        [[maybe_unused]] Lap lap;

        // encode: permute slots into CRT order, inverse NTT mod t
        for (uint32_t i = 0; i < N; i++) {
            u64 x = perm_[i] < lanes ? values[perm_[i]] : 0;
            if (x >= t_) throw std::invalid_argument("grayskull: slot value >= plaintext modulus");
            m[i] = x;
        }
        GS_LAP(0);
#if defined(__ARM_NEON)
        if (neon_t_)
            intt_neon_.inverse(m, m);
        else
#endif
            ntt_t_.inverse_small(m);
        GS_LAP(1);

        // scale by Q/t: m -> [[m * (-q)]_t * t^-1]_q
        for (uint32_t i = 0; i < N; i++) {
            u64 x = shoup(m[i], neg_q_t_, neg_q_t_s_, t_);
            x = x >= t_ ? x - t_ : x;
            x = shoup(x, t_inv_q_, t_inv_q_s_, q_);
            m[i] = x >= q_ ? x - q_ : x;
        }

        GS_LAP(2);
        // v: uniform ternary, 20 base-3 digits per accepted word (TernaryUniformGenerator Draws)
        for (uint32_t i = 0, left = 0, word = 0; i < N; i++) {
            if (left == 0) {
                do word = rng.next();
                while (word >= 3486784401u);
                left = 20;
            }
            --left;
            const u64 d = word % 3; /* d - 1 mod q, without a branch on a random digit */
            word /= 3;
            const u64 x = d + q_ - 1;
            v[i] = x - (q_ & (0 - static_cast<u64>(x >= q_)));
        }

        GS_LAP(3);
        // e0 goes straight into the plaintext: NTT(e0) + NTT(m) == NTT(e0 + m)
        const uint32_t* g = rng.take(2 * N);
        for (uint32_t i = 0; i < N; i++) {
            const int64_t e = gauss_.fast(g[2 * i], g[2 * i + 1]);
            const u64 s = m[i] + static_cast<u64>(e) + (q_ & static_cast<u64>(e >> 63)); /* residue of e, no sign branch */
            m[i] = s - (q_ & (0 - static_cast<u64>(s >= q_)));
        }
        g = rng.take(2 * N);
        for (uint32_t i = 0; i < N; i++) {
            const int64_t e = gauss_.fast(g[2 * i], g[2 * i + 1]);
            e1[i] = static_cast<u64>(e) + (q_ & static_cast<u64>(e >> 63));
        }

        GS_LAP(4);
        nttq_.forward3(v, m, e1);
        GS_LAP(5);
        /* v, e0 + m and e1 arrive unreduced, below 23q. Shoup takes any 64-bit input and
           returns below 2q, so each sum is below 25q and one chain reduces it. */
        for (uint32_t i = 0; i < N; i++) {
            c0[i] = nttq_.reduce23(shoup(v[i], pk_v_[0][i], pk_s_[0][i], q_) + m[i]);
            c1[i] = nttq_.reduce23(shoup(v[i], pk_v_[1][i], pk_s_[1][i], q_) + e1[i]);
        }
        GS_LAP(6);
        for (u64* p : {m, v, e1}) std::memset(p, 0, sizeof m);
        __asm__ __volatile__("" : : "r"(m), "r"(v), "r"(e1) : "memory"); /* keep the wipes */
    }

    // An OpenFHE ciphertext, interchangeable with cc->Encrypt(pk, cc->MakePackedPlaintext(values)).
    CT encrypt(const std::vector<int64_t>& values, Words& rng) const {
        using namespace lbcrypto;
        std::vector<u64> u(values.size());
        for (size_t i = 0; i < values.size(); i++) {
            if (values[i] < 0) throw std::invalid_argument("grayskull: negative slot");
            u[i] = static_cast<u64>(values[i]);
        }
        alignas(64) u64 c[2][N];
        encrypt_raw(u.data(), u.size(), rng, c[0], c[1]);
        auto ep = std::dynamic_pointer_cast<CryptoParametersBFVRNS>(cc_->GetCryptoParameters())->GetElementParams();
        std::vector<DCRTPoly> elems;
        for (int k = 0; k < 2; k++) {
            NativeVector nv(N, ep->GetParams()[0]->GetModulus());
            for (uint32_t i = 0; i < N; i++) nv[i] = NativeInteger(c[k][i]);
            NativePoly p(ep->GetParams()[0], Format::EVALUATION);
            p.SetValues(std::move(nv), Format::EVALUATION);
            DCRTPoly d(ep, Format::EVALUATION);
            d.SetElementAtIndex(0, std::move(p));
            elems.push_back(std::move(d));
        }
        auto ct = std::make_shared<CiphertextImpl<DCRTPoly>>(pk_);
        ct->SetElements(std::move(elems));
        ct->SetNoiseScaleDeg(template_->GetNoiseScaleDeg());
        ct->SetSlots(template_->GetSlots());
        ct->SetLevel(template_->GetLevel());
        ct->SetScalingFactor(template_->GetScalingFactor());
        ct->SetScalingFactorInt(template_->GetScalingFactorInt());
        ct->SetEncodingType(template_->GetEncodingType());
        return ct;
    }

  private:
    [[noreturn]] static void refuse(const char* why) {
        throw std::invalid_argument(std::string("grayskull only knows one ring: ") + why);
    }
    // OpenFHE's RootOfUnity(m, t): the smallest primitive M-th root of unity mod t
    static u64 min_root(u64 t) {
        u64 r = 0;
        for (u64 x = 2; x < t; x++)
            if (r = powmod(x, (t - 1) / M, t); powmod(r, N, t) == t - 1) break;
        u64 best = r, cur = r, r2 = mulmod(r, r, t);
        for (uint32_t k = 3; k < M; k += 2) cur = mulmod(cur, r2, t), best = std::min(best, cur);
        return best;
    }

    CC cc_;
    PK pk_;
    lbcrypto::Plaintext template_;
    u64 q_ = 0, t_ = 0, neg_q_t_ = 0, neg_q_t_s_ = 0, t_inv_q_ = 0, t_inv_q_s_ = 0;
    Ntt nttq_, ntt_t_;
#if defined(__ARM_NEON)
    InttNeon intt_neon_;
    bool neon_t_ = false;
#endif
    Gaussian gauss_;
    std::array<uint32_t, N> perm_{};
    std::array<std::array<u64, N>, 2> pk_v_{}, pk_s_{};
};

}  // namespace grayskull
