#include "counters.hpp"
#include <openfhe/pke/openfhe.h>
#include <stdexcept>
#include <utility>
#ifdef HE_OPENSSL_PRNG
#include "openssl_prng.hpp"
#endif
#ifdef HE_GRAYSKULL
#include "grayskull.hpp"
#endif

namespace he_man::counters {
const char* randomness_backend() noexcept {
#ifdef HE_OPENSSL_PRNG
  return "OpenSSL private EVP_RAND, buffered (configured backend)";
#else
  return "OpenFHE default BLAKE2";
#endif
}
namespace detail {
struct Context {
  lbcrypto::CryptoContext<lbcrypto::DCRTPoly> crypto;
  lbcrypto::PublicKey<lbcrypto::DCRTPoly> public_key;
  Parameters parameters;
  Statistics statistics;
#ifdef HE_GRAYSKULL
  std::shared_ptr<const grayskull::Encryptor> grayskull;  /* null unless the ring is Grayskull's */
#endif
};
struct Value {
  std::shared_ptr<const Context> context;
  lbcrypto::Ciphertext<lbcrypto::DCRTPoly> ciphertext;
  unsigned terms;
};
struct Secret {
  std::shared_ptr<const Context> context;
  lbcrypto::PrivateKey<lbcrypto::DCRTPoly> private_key;
};
}
namespace {
using namespace lbcrypto;
uint64_t max_input(const Parameters& p) { return (uint64_t{1} << p.input_bits)-1; }

// Inputs to this helper never exceed 2^33. Trial division is deterministic and
// cheap at setup time; this prime is public, not cryptographic randomness.
bool prime(uint64_t n) {
  if(n<2 || n%2==0)return n==2;
  for(uint64_t d=3;d<=n/d;d+=2)if(n%d==0)return false;
  return true;
}
uint64_t plaintext_modulus(const Parameters& p) {
  uint64_t n=((2*max_input(p)*p.max_terms)/65536+1)*65536+1;
  while(!prime(n))n+=65536;
  return n;
}
void valid(const std::shared_ptr<const detail::Context>& context) {
  if(!context)throw std::invalid_argument("Moved-from counter key");
}
void valid(const std::shared_ptr<const detail::Value>& value) {
  if(!value)throw std::invalid_argument("Moved-from counter ciphertext");
}
unsigned combined_terms(unsigned a,unsigned b,unsigned limit) {
  if(b>limit || a>limit-b)throw std::overflow_error("Counter sum exceeds max_terms");
  return a+b;
}
#ifdef HE_GRAYSKULL
// Grayskull's words come from the same provider OpenFHE uses in this build. With
// the OpenSSL backend: the same private DRBG call as the adapter, one request per
// encryption into a per-call buffer that Grayskull wipes, so no state outlives
// the call or survives a fork. Otherwise: OpenFHE's own engine, word by word.
void grayskull_words(void*,uint32_t* out,size_t n) {
#ifdef HE_OPENSSL_PRNG
  auto* private_drbg=RAND_get0_private(nullptr);
  if(!private_drbg || EVP_RAND_generate(private_drbg,reinterpret_cast<unsigned char*>(out),
                                        n*sizeof(uint32_t),256,0,nullptr,0)!=1)
    throw std::runtime_error("OpenSSL private DRBG failed");
#else
  auto& engine=PseudoRandomNumberGenerator::GetPRNG();
  for(size_t i=0;i<n;++i)out[i]=engine();
#endif
}
#endif
}

Ciphertext::Ciphertext(std::shared_ptr<const detail::Value> value):value_(std::move(value)) {}
PublicKey::PublicKey(std::shared_ptr<const detail::Context> context):context_(std::move(context)) {}
SecretKey::SecretKey(std::shared_ptr<const detail::Secret> secret):secret_(std::move(secret)) {}

KeyPair KeyPair::generate(Parameters p) {
  if(p.lanes<1 || p.lanes>2048 || p.input_bits<1 || p.input_bits>16 ||
     p.max_terms<1 || p.max_terms>32768)
    throw std::invalid_argument("Supported counter parameters: lanes 1..2048, input_bits 1..16, max_terms 1..32768");
#ifdef HE_OPENSSL_PRNG
  PseudoRandomNumberGenerator::SetPRNGFactory(he_man::detail::make_openssl_random);
#endif
  auto t=plaintext_modulus(p);
  CCParams<CryptoContextBFVRNS> config;
  config.SetSecurityLevel(HEStd_128_classic);
  config.SetMultiplicativeDepth(0);
  config.SetPlaintextModulus(t);
  config.SetEvalAddCount(p.max_terms);
  // No rotation, multiplication, relinearization or key switching is exposed.
  // HYBRID's auxiliary modulus raises the selected ring size for unused work.
  config.SetKeySwitchTechnique(BV);
  config.SetDigitSize(20);
  // 54-bit RNS primes avoid the default 60-bit prime forcing a larger ring for
  // small sums. OpenFHE still selects as many primes and as large a ring as its
  // noise and HEStd_128_classic security calculations require.
  config.SetScalingModSize(54);
  auto cc=GenCryptoContext(config);
  auto crypto=std::dynamic_pointer_cast<CryptoParametersBFVRNS>(cc->GetCryptoParameters());
  if(!crypto || crypto->GetStdLevel()!=HEStd_128_classic)
    throw std::runtime_error("OpenFHE security selection must be enabled");
  auto ring=cc->GetRingDimension();
  if(p.lanes>ring || (t-1)%(2*uint64_t{ring})!=0)
    throw std::runtime_error("Selected OpenFHE ring is incompatible with counter packing");
  cc->Enable(PKE);
  cc->Enable(LEVELEDSHE);
  auto keys=cc->KeyGen();
  if(!keys.good())throw std::runtime_error("OpenFHE key generation failed");
  auto ep=crypto->GetElementParams();
  auto limbs=static_cast<unsigned>(ep->GetParams().size());
  Statistics stats{t,ring,ep->GetModulus().GetMSB(),limbs,2*uint64_t{ring}*limbs*sizeof(uint64_t),false};
  auto context=std::make_shared<detail::Context>();
  context->crypto=cc,context->public_key=keys.publicKey,context->parameters=p,context->statistics=stats;
#ifdef HE_GRAYSKULL
  try {  /* Grayskull checks every parameter itself and refuses anything but its ring */
    context->grayskull=std::make_shared<const grayskull::Encryptor>(cc,keys.publicKey);
    context->statistics.grayskull=true;
  } catch(const std::invalid_argument&) {}
#endif
  auto secret=std::make_shared<detail::Secret>(detail::Secret{context,keys.secretKey});
  return {PublicKey(context),SecretKey(secret)};
}

Parameters PublicKey::parameters() const {valid(context_);return context_->parameters;}
Statistics PublicKey::statistics() const {valid(context_);return context_->statistics;}
unsigned Ciphertext::terms() const {valid(value_);return value_->terms;}

Ciphertext PublicKey::encrypt(std::span<const uint64_t> values) const {
  valid(context_);
  const auto& p=context_->parameters;
  if(values.size()!=p.lanes)throw std::invalid_argument("Counter lane count mismatch");
  std::vector<int64_t> input;input.reserve(values.size());
  for(auto value:values) {
    if(value>max_input(p))throw std::out_of_range("Counter input exceeds input_bits");
    input.push_back(static_cast<int64_t>(value));
  }
#ifdef HE_GRAYSKULL
  if(context_->grayskull) {
    grayskull::Words words(grayskull_words,nullptr);
    auto ciphertext=context_->grayskull->encrypt(input,words);
    return Ciphertext(std::make_shared<detail::Value>(detail::Value{context_,std::move(ciphertext),1}));
  }
#endif
  auto plaintext=context_->crypto->MakePackedPlaintext(input);
  auto ciphertext=context_->crypto->Encrypt(context_->public_key,plaintext);
  return Ciphertext(std::make_shared<detail::Value>(detail::Value{context_,std::move(ciphertext),1}));
}

Ciphertext Ciphertext::add(const Ciphertext& other) const {
  valid(value_);valid(other.value_);
  if(value_->context!=other.value_->context)throw std::invalid_argument("Counter key mismatch");
  const auto& context=value_->context;
  auto count=combined_terms(value_->terms,other.value_->terms,context->parameters.max_terms);
  auto ciphertext=value_->ciphertext->Clone();
  context->crypto->EvalAddInPlace(ciphertext,other.value_->ciphertext);
  return Ciphertext(std::make_shared<detail::Value>(detail::Value{context,std::move(ciphertext),count}));
}

Ciphertext PublicKey::sum(std::span<const Ciphertext> values) const {
  valid(context_);
  if(values.empty())throw std::invalid_argument("Counter sum needs at least one input");
  unsigned count=0;
  // Validate the complete operation before cloning or evaluating anything.
  for(const auto& value:values) {
    valid(value.value_);
    if(value.value_->context!=context_)throw std::invalid_argument("Counter key mismatch");
    count=combined_terms(count,value.value_->terms,context_->parameters.max_terms);
  }
  auto ciphertext=values.front().value_->ciphertext->Clone();
  for(size_t i=1;i<values.size();++i)
    context_->crypto->EvalAddInPlace(ciphertext,values[i].value_->ciphertext);
  return Ciphertext(std::make_shared<detail::Value>(detail::Value{context_,std::move(ciphertext),count}));
}

std::vector<uint64_t> SecretKey::decrypt(const Ciphertext& value) const {
  if(!secret_)throw std::invalid_argument("Moved-from counter secret key");
  valid(value.value_);
  if(value.value_->context!=secret_->context)throw std::invalid_argument("Counter key mismatch");
  Plaintext plaintext;
  auto result=secret_->context->crypto->Decrypt(secret_->private_key,value.value_->ciphertext,&plaintext);
  if(!result.isValid)throw std::runtime_error("OpenFHE decryption failed");
  const auto& p=secret_->context->parameters;
  plaintext->SetLength(p.lanes);
  const auto& decoded=plaintext->GetPackedValue();
  if(decoded.size()!=p.lanes)throw std::runtime_error("Unexpected decoded lane count");
  std::vector<uint64_t> output;output.reserve(p.lanes);
  for(auto n:decoded) {
    if(n<0 || static_cast<uint64_t>(n)>max_input(p)*value.value_->terms)
      throw std::runtime_error("Decrypted counter outside declared bounds");
    output.push_back(static_cast<uint64_t>(n));
  }
  return output;
}
}
