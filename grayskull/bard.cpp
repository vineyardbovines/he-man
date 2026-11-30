// bard — word-count the complete works of Shakespeare without reading them.
//
// Every line is a contributor. It encrypts its own word counts over a public
// 2,048-word vocabulary with Grayskull, one BFV ciphertext per line. A server adds
// the ciphertexts together without the secret key, and never sees a word. The key
// holder decrypts one ciphertext and learns the totals for the complete works,
// which are checked lane by lane against an ordinary plaintext count.
//
//   bard [TEXT] [--race]     --race also times OpenFHE's own Encrypt
//
// TEXT is Project Gutenberg ebook #100, plain or gzipped; grayskull/fetch-bard.sh fetches it.
#include "grayskull.hpp"

#include <math/distributiongenerator.h>
#include <openssl/rand.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <thread>
#include <unordered_map>

#include <zlib.h>

#ifndef BARD_TEXT
#define BARD_TEXT "grayskull/data/shakespeare.txt"
#endif

using namespace lbcrypto;
using clk = std::chrono::steady_clock;

static void openssl_fill(void*, uint32_t* out, size_t n) {
    if (RAND_priv_bytes(reinterpret_cast<unsigned char*>(out), static_cast<int>(n * 4)) != 1) throw std::runtime_error("RAND_priv_bytes");
}
class OpenSSLRandom final : public PRNG { /* OpenFHE's randomness, for key generation and --race */
  public:
    result_type operator()() override {
        if (pos_ == buf_.size()) openssl_fill(nullptr, buf_.data(), buf_.size()), pos_ = 0;
        return buf_[pos_++];
    }

  private:
    std::array<uint32_t, 4096> buf_{};
    size_t pos_ = buf_.size();
};
static PRNG* make_openssl() { return new OpenSSLRandom(); }
static bool prime(uint64_t n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}
static double secs(clk::time_point t) { return std::chrono::duration<double>(clk::now() - t).count(); }
static std::string commas(uint64_t n) {
    std::string s = std::to_string(n);
    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(static_cast<size_t>(i), ",");
    return s;
}

// The lines of the works, from either Project Gutenberg edition of ebook #100, plain or
// gzipped: from the heading "THE SONNETS" (an indented table-of-contents entry doesn't
// match) to the end marker, skipping the older edition's <<...>> license blocks.
static std::vector<std::string> read_works(const std::string& path) {
    gzFile in = gzopen(path.c_str(), "rb"); /* zlib reads uncompressed files too */
    if (!in) throw std::runtime_error("cannot read " + path + " (run grayskull/fetch-bard.sh)");
    std::vector<std::string> lines;
    std::string line;
    bool started = false, notice = false;
    char buf[1 << 16];
    while (gzgets(in, buf, sizeof buf)) {
        line.assign(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        if (line.rfind("<<", 0) == 0) notice = true;
        if (notice) {
            if (line.find(">>") != std::string::npos) notice = false;
            continue;
        }
        if (line.rfind("*** END OF", 0) == 0 || line.rfind("End of this Etext", 0) == 0) break;
        if (!started) started = line == "THE SONNETS";
        if (started) lines.push_back(line);
    }
    gzclose(in);
    if (lines.empty()) throw std::runtime_error(path + " is not Project Gutenberg ebook #100");
    return lines;
}
static std::vector<std::string> words_of(std::string line) {
    for (const char* curly : {"\xE2\x80\x99", "\xE2\x80\x98"}) /* ’ and ‘ are apostrophes */
        for (size_t at; (at = line.find(curly)) != std::string::npos;) line.replace(at, 3, "'");
    std::vector<std::string> out;
    std::string w;
    auto flush = [&] {
        while (!w.empty() && w.back() == '\'') w.pop_back();
        size_t a = 0;
        while (a < w.size() && w[a] == '\'') a++;
        if (a < w.size()) out.push_back(w.substr(a));
        w.clear();
    };
    for (char c : line)
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '\'') w += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        else flush();
    flush();
    return out;
}

int main(int argc, char** argv) {
    std::string path = BARD_TEXT;
    bool race = false;
    for (int i = 1; i < argc; i++) std::string(argv[i]) == "--race" ? (void)(race = true) : (void)(path = argv[i]);
    PseudoRandomNumberGenerator::GRAYSKULL_SET_FACTORY(make_openssl);

    // ---- the text, and the public vocabulary: its 2,048 most frequent words
    auto lines = read_works(path);
    std::unordered_map<std::string, uint64_t> freq;
    std::vector<std::vector<std::string>> tok;
    uint64_t total_words = 0;
    for (auto& l : lines) {
        auto w = words_of(l);
        if (w.empty()) continue;
        for (auto& x : w) freq[x]++;
        total_words += w.size();
        tok.push_back(std::move(w));
    }
    std::vector<std::pair<std::string, uint64_t>> byfreq(freq.begin(), freq.end());
    std::sort(byfreq.begin(), byfreq.end(), [](auto& a, auto& b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    const size_t L = grayskull::N;
    std::unordered_map<std::string, uint32_t> lane;
    std::vector<std::string> vocab;
    for (size_t i = 0; i < L && i < byfreq.size(); i++) lane[byfreq[i].first] = static_cast<uint32_t>(i), vocab.push_back(byfreq[i].first);

    // each line's histogram (sparse), and the plaintext answer
    std::vector<std::vector<std::pair<uint32_t, uint32_t>>> hist(tok.size());
    std::vector<uint64_t> truth(L, 0);
    uint64_t covered = 0;
    uint32_t most = 0;
    for (size_t k = 0; k < tok.size(); k++) {
        std::map<uint32_t, uint32_t> h;
        for (auto& x : tok[k])
            if (auto it = lane.find(x); it != lane.end()) h[it->second]++, truth[it->second]++, covered++;
        for (auto& [l, c] : h) hist[k].push_back({l, c}), most = std::max(most, c);
    }
    const size_t n = hist.size();
    std::cout << "the complete works: " << commas(n) << " lines, " << commas(total_words) << " words, " << commas(freq.size())
              << " distinct; the 2,048-word vocabulary covers " << (100.0 * static_cast<double>(covered) / static_cast<double>(total_words))
              << "% of them\n";

    // ---- he-man counter parameters: 4-bit inputs (a word appears at most 15 times in a line),
    //      131,072 terms (one per line). OpenFHE lands on Grayskull's ring.
    const unsigned bits = 4, terms = 131072;
    if (most > (1u << bits) - 1 || n > terms) throw std::runtime_error("a line or the line count exceeds the declared bounds");
    uint64_t t = ((2 * ((uint64_t{1} << bits) - 1) * terms) / 65536 + 1) * 65536 + 1;
    while (!prime(t)) t += 65536;
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);
    p.SetMultiplicativeDepth(0);
    p.SetPlaintextModulus(t);
    p.SetEvalAddCount(terms);
    p.SetKeySwitchTechnique(BV);
    p.SetDigitSize(20);
    p.SetScalingModSize(54);
    auto cc = GenCryptoContext(p);
    cc->Enable(PKE);
    cc->Enable(LEVELEDSHE);
    auto keys = cc->KeyGen();
    grayskull::Encryptor gs(cc, keys.publicKey);
    const uint64_t q = gs.q();
    std::cout << "BFV, N=2048, one " << 64 - __builtin_clzll(q) << "-bit prime, t=" << t << ", HEStd_128_classic, " << commas(terms)
              << "-term budget\n\n";

    // ---- contributors encrypt, the server adds: every core, one Grayskull ciphertext per line
    const unsigned T = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::array<std::vector<uint64_t>, 2>> acc(T);
    std::atomic<size_t> next{0};
    auto t0 = clk::now();
    std::vector<std::thread> th;
    for (unsigned w = 0; w < T; w++)
        th.emplace_back([&, w] {
            acc[w][0].assign(L, 0), acc[w][1].assign(L, 0);
            alignas(64) uint64_t v[grayskull::N], c0[grayskull::N], c1[grayskull::N];
            for (size_t k; (k = next.fetch_add(64)) < n;)
                for (size_t j = k; j < std::min(n, k + 64); j++) {
                    std::fill(v, v + L, 0);
                    for (auto& [l, c] : hist[j]) v[l] = c;
                    grayskull::Words words(openssl_fill, nullptr);
                    gs.encrypt_raw(v, L, words, c0, c1); /* the contributor */
                    for (size_t i = 0; i < L; i++) {      /* the server: EvalAdd, coefficient by coefficient */
                        uint64_t a = acc[w][0][i] + c0[i], b = acc[w][1][i] + c1[i];
                        acc[w][0][i] = a >= q ? a - q : a, acc[w][1][i] = b >= q ? b - q : b;
                    }
                }
        });
    for (auto& x : th) x.join();
    double t_gs = secs(t0);

    // the server's total, as an OpenFHE ciphertext; the key holder decrypts it with OpenFHE
    std::vector<int64_t> zero(L, 0);
    grayskull::Words carrier_words(openssl_fill, nullptr);
    auto total = gs.encrypt(zero, carrier_words); /* a fresh encryption of zero carries the sum */
    {
        auto el = total->GetElements();
        for (int k = 0; k < 2; k++) {
            auto poly = el[k].GetElementAtIndex(0);
            auto vals = poly.GetValues();
            for (size_t i = 0; i < L; i++) {
                uint64_t s = vals[i].ConvertToInt<uint64_t>();
                for (unsigned w = 0; w < T; w++) s = (s + acc[w][k][i]) % q;
                vals[i] = NativeInteger(s);
            }
            poly.SetValues(std::move(vals), Format::EVALUATION);
            el[k].SetElementAtIndex(0, std::move(poly));
        }
        total->SetElements(std::move(el));
    }
    Plaintext pt;
    cc->Decrypt(keys.secretKey, total, &pt);
    pt->SetLength(L);
    auto got = pt->GetPackedValue();
    size_t right = 0;
    for (size_t i = 0; i < L; i++) right += static_cast<uint64_t>(got[i]) == truth[i];

    // spot check: some single-line ciphertexts, decrypted on their own
    std::mt19937_64 r(std::random_device{}());
    int spot_ok = 0;
    for (int s = 0; s < 100; s++) {
        size_t j = r() % n;
        std::vector<int64_t> v(L, 0);
        for (auto& [l, c] : hist[j]) v[l] = c;
        grayskull::Words words(openssl_fill, nullptr);
        Plaintext one;
        cc->Decrypt(keys.secretKey, gs.encrypt(v, words), &one);
        one->SetLength(L);
        spot_ok += one->GetPackedValue() == v;
    }

    std::cout << commas(n) << " lines encrypted one at a time and summed under encryption: " << t_gs << " s on " << T << " threads ("
              << commas(static_cast<uint64_t>(static_cast<double>(n) / t_gs)) << " ciphertexts/s)\n"
              << "decrypted total matches the plaintext count in " << right << " of 2,048 words; " << spot_ok
              << " of 100 random single lines decrypt to their own counts\n";

    if (race) {
        std::vector<Ciphertext<DCRTPoly>> part(T);
        next = 0;
        cc->MakePackedPlaintext(zero); /* warm OpenFHE's static encoding tables before threads */
        auto t1 = clk::now();
        th.clear();
        for (unsigned w = 0; w < T; w++)
            th.emplace_back([&, w] {
                std::vector<int64_t> v(L);
                for (size_t k; (k = next.fetch_add(64)) < n;)
                    for (size_t j = k; j < std::min(n, k + 64); j++) {
                        std::fill(v.begin(), v.end(), 0);
                        for (auto& [l, c] : hist[j]) v[l] = c;
                        auto ct = cc->Encrypt(keys.publicKey, cc->MakePackedPlaintext(v));
                        if (part[w]) cc->EvalAddInPlace(part[w], ct);
                        else part[w] = ct;
                    }
            });
        for (auto& x : th) x.join();
        double t_of = secs(t1);
        std::cout << "the same with OpenFHE's Encrypt: " << t_of << " s (Grayskull is " << t_of / t_gs << "x faster)\n";
    }

    std::cout << "\nthe server added " << commas(n) << " ciphertexts and learned nothing. the key holder learned:\n";
    auto show = [&](const std::string& w) {
        auto it = lane.find(w);
        if (it == lane.end()) return;
        std::cout << "  " << w << std::string(12 - std::min<size_t>(11, w.size()), ' ') << commas(static_cast<uint64_t>(got[it->second])) << "\n";
    };
    for (size_t i = 0; i < 5; i++) show(vocab[i]);
    std::cout << "  ...\n";
    for (const char* w : {"love", "death", "king", "fool", "blood", "wherefore", "sweet", "villain", "ay", "nay"}) show(w);
    return right == L && spot_ok == 100 ? 0 : 1;
}
