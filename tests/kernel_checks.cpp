#include "counters.hpp"
#include <openfhe/pke/openfhe.h>
#include <openssl/evp.h>
#include <array>
#include <iomanip>
#include <iostream>
#include <memory>

using namespace lbcrypto;
unsigned checks=0;
void check(bool v){++checks;if(!v)throw std::runtime_error("Kernel check failed");}
// Only for differential sampler testing. Never registered as an encryption RNG.
class TestStream final:public PRNG {
 public:
  uint64_t state=0x123456789abcdef0ULL;
  result_type operator()() override {
    state^=state<<13;state^=state>>7;state^=state<<17;
    return static_cast<uint32_t>(state>>32);
  }
};
int main() try {
  auto digest=std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)>(EVP_MD_CTX_new(),EVP_MD_CTX_free);
  check(bool(digest) && EVP_DigestInit_ex(digest.get(),EVP_sha256(),nullptr)==1);
  TestStream stream;
  for(double sigma:{1.1,3.2,10.0,100.0}) {
    DiscreteGaussianGeneratorImpl<NativeVector> sampler(sigma);
    for(unsigned i=0;i<1000000;++i) {
      auto value=sampler.GenerateInt(stream);
      // Canonical little-endian digest across architectures.
      std::array<unsigned char,8> bytes{};
      for(unsigned j=0;j<8;++j)bytes[j]=static_cast<unsigned char>(static_cast<uint64_t>(value)>>(8*j));
      if(EVP_DigestUpdate(digest.get(),bytes.data(),bytes.size())!=1)throw std::runtime_error("Digest failed");
    }
  }
  std::array<unsigned char,32> hash{};unsigned size=0;
  check(EVP_DigestFinal_ex(digest.get(),hash.data(),&size)==1 && size==32);
  std::cout<<"sampler_sha256=";
  for(auto b:hash)std::cout<<std::hex<<std::setw(2)<<std::setfill('0')<<static_cast<unsigned>(b);
  std::cout<<std::dec<<'\n';
  // Initialize the optional RNG through the real API before direct OpenFHE use.
  auto counter_keys=he_man::counters::KeyPair::generate();
  for(auto encryption:{STANDARD,EXTENDED})for(unsigned depth:{0,1}) {
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);p.SetPlaintextModulus(65537);
    p.SetMultiplicativeDepth(depth);p.SetEvalAddCount(depth?0:32);
    p.SetKeySwitchTechnique(BV);p.SetDigitSize(20);p.SetScalingModSize(54);
    p.SetEncryptionTechnique(encryption);
    auto cc=GenCryptoContext(p);cc->Enable(PKE);cc->Enable(LEVELEDSHE);
    for(unsigned trial=0;trial<3;++trial) {
      auto keys=cc->KeyGen();check(keys.good());
      std::vector<int64_t> values{1,2,3,4};
      auto pt=cc->MakePackedPlaintext(values);
      for(bool symmetric:{false,true}) {
        auto ct=symmetric?cc->Encrypt(keys.secretKey,pt):cc->Encrypt(keys.publicKey,pt);
        // The removed transforms are exact identities on each sampled element.
        for(const auto& original:ct->GetElements()) {
          auto copy=original;
          check(copy.GetFormat()==Format::EVALUATION);
          copy.SetFormat(Format::COEFFICIENT);copy.SetFormat(Format::EVALUATION);
          check(copy==original);
        }
        auto verify=[&](const auto& c,const std::vector<int64_t>& expected) {
          Plaintext decoded;auto result=cc->Decrypt(keys.secretKey,c,&decoded);
          decoded->SetLength(expected.size());
          check(result.isValid && decoded->GetPackedValue()==expected);
        };
        verify(ct,values);verify(cc->EvalAdd(ct,ct),{2,4,6,8});
        if(depth)verify(cc->EvalMultNoRelin(ct,ct),{1,4,9,16});
      }
    }
  }
  // Wider RNS coverage, including encryption of level-reduced plaintexts.
  for(unsigned bits:{20,30,40,50,60})for(auto technique:{HPS,BEHZ,HPSPOVERQ,HPSPOVERQLEVELED})
  for(auto encryption:{STANDARD,EXTENDED}) {
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);p.SetPlaintextModulus(65537);
    p.SetMultiplicativeDepth(1);p.SetKeySwitchTechnique(BV);p.SetDigitSize(20);
    p.SetScalingModSize(bits);p.SetMultiplicationTechnique(technique);p.SetEncryptionTechnique(encryption);
    auto cc=GenCryptoContext(p);cc->Enable(PKE);
    auto keys=cc->KeyGen();check(keys.good());
    const bool reduced=encryption==STANDARD && (technique==HPSPOVERQ || technique==HPSPOVERQLEVELED);
    for(unsigned level=0;level<=(reduced?1U:0U);++level) {
      auto pt=cc->MakePackedPlaintext({1,2,3,4},1,level);
      for(bool symmetric:{false,true}) {
        auto ct=symmetric?cc->Encrypt(keys.secretKey,pt):cc->Encrypt(keys.publicKey,pt);
        for(const auto& original:ct->GetElements()) {
          auto copy=original;copy.SetFormat(Format::COEFFICIENT);copy.SetFormat(Format::EVALUATION);
          check(copy==original);
        }
        Plaintext decoded;auto result=cc->Decrypt(keys.secretKey,ct,&decoded);decoded->SetLength(4);
        check(result.isValid && decoded->GetPackedValue()==std::vector<int64_t>({1,2,3,4}));
        if(level) {
          auto params=std::dynamic_pointer_cast<CryptoParametersBFVRNS>(cc->GetCryptoParameters());
          check(ct->GetElements()[0].GetNumOfElements()+level==params->GetElementParams()->GetParams().size());
        }
      }
    }
  }
  std::cout<<checks<<" kernel checks passed\n";
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
