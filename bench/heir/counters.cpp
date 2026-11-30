#include "counters.hpp"
#include "adapter.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

using Clock=std::chrono::steady_clock;
constexpr unsigned Rows=heir_adapter::rows,Lanes=heir_adapter::lanes;
namespace counters=he_man::counters;
const std::array<const char*,4> Names{"he_man_bfv","heir_bfv_tuned","direct_bfv_tuned","heir_bfv_default"};
struct Samples {std::vector<double> encrypt,add,decrypt,total;};
template<class F> double timed(F f) {
  auto start=Clock::now();f();
  return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
double median(std::vector<double> a) {
  std::sort(a.begin(),a.end());size_t n=a.size();
  return n%2?a[n/2]:(a[n/2-1]+a[n/2])/2;
}
void array(std::ostream& out,const std::vector<double>& a) {
  out<<'[';for(size_t i=0;i<a.size();++i){if(i)out<<',';out<<a[i];}out<<']';
}
void report(std::ostream& out,const Samples& s) {
  out<<"{\"encrypt_ms\":";array(out,s.encrypt);
  out<<",\"aggregate_ms\":";array(out,s.add);
  out<<",\"decrypt_ms\":";array(out,s.decrypt);
  out<<",\"end_to_end_ms\":";array(out,s.total);out<<'}';
}
std::string hardware() {
#ifdef __APPLE__
  char value[256]{};size_t size=sizeof(value);
  if(sysctlbyname("machdep.cpu.brand_string",value,&size,nullptr,0)==0)return value;
#endif
  return "unknown";
}
struct Fhe {
  CryptoContextT cc;
  lbcrypto::KeyPair<DCRTPoly> keys;
  counters::Statistics stats;
};
Fhe context(bool tuned) {
  CryptoContextT cc;
  if(tuned) {
    // Same scheme and configuration as the counter API. Only context generation
    // is replaced; HEIR's encryption/evaluation/decryption C++ is unmodified.
    CCParams<CryptoContextBFVRNS> p;
    p.SetSecurityLevel(HEStd_128_classic);
    p.SetMultiplicativeDepth(0);
    p.SetPlaintextModulus(heir_adapter::plaintext_modulus);
    p.SetEvalAddCount(Rows);
    p.SetKeySwitchTechnique(BV);
    p.SetDigitSize(20);
    p.SetScalingModSize(54);
    cc=GenCryptoContext(p);
    cc->Enable(PKE);cc->Enable(LEVELEDSHE);
  } else cc=sum_rows__generate_crypto_context();
  auto params=std::dynamic_pointer_cast<CryptoParametersBFVRNS>(cc->GetCryptoParameters());
  check(params && params->GetStdLevel()==HEStd_128_classic,"Expected BFV with automatic 128-bit security selection");
  auto ep=params->GetElementParams();
  auto ring=cc->GetRingDimension();
  auto limbs=static_cast<unsigned>(ep->GetParams().size());
  auto t=params->GetPlaintextModulus();
  check(t==heir_adapter::plaintext_modulus && (t-1)%(2*uint64_t{ring})==0,"Incompatible plaintext modulus");
  // This HEIR emitter fills only N/2 packed slots, even for BFV.
  check(Lanes<=ring/2,"HEIR generated packing needs at least twice as many ring slots as logical lanes");
  auto keys=cc->KeyGen();check(keys.good(),"Key generation failed");
  cc=sum_rows__configure_crypto_context(cc,keys.secretKey);
  return {cc,keys,{t,ring,ep->GetModulus().GetMSB(),limbs,2*uint64_t{ring}*limbs*sizeof(uint64_t)}};
}
void stats(std::ostream& out,const counters::Statistics& s) {
  out<<"{\"plaintext_modulus\":"<<s.plaintext_modulus<<",\"ring_dimension\":"<<s.ring_dimension
     <<",\"ciphertext_modulus_bits\":"<<s.ciphertext_modulus_bits<<",\"rns_primes\":"<<s.rns_primes
     <<",\"native_coefficient_bytes\":"<<s.native_coefficient_bytes<<'}';
}
int main(int argc,char** argv) try {
  unsigned samples=9,trials=3;std::string output;
  for(int i=1;i<argc;++i) {
    std::string arg=argv[i];
    if(arg=="--help"){std::cout<<"[--samples 9] [--trials 3] [--json path]\n";return 0;}
    if(i+1==argc)throw std::invalid_argument("Missing option value");
    std::string value=argv[++i];
    if(arg=="--json"){output=value;continue;}
    size_t used=0;auto n=std::stoul(value,&used);
    if(value.empty() || value[0]=='-' || used!=value.size() || n<1 || n>31)
      throw std::invalid_argument("Invalid count");
    if(arg=="--samples")samples=static_cast<unsigned>(n);
    else if(arg=="--trials")trials=static_cast<unsigned>(n);
    else throw std::invalid_argument("Unknown option");
  }
  check(trials<=10,"Too many key trials");
  std::cout<<"Addition-only BFV: "<<Rows<<" x "<<Lanes<<"; "<<hardware()<<"; one thread\n"<<std::flush;
  std::array<Samples,4> measurements;
  std::array<std::vector<double>,3> setups;
  counters::Statistics tuned_stats{},default_stats{};
  for(unsigned trial=0;trial<trials;++trial) {
    auto start=Clock::now();
    auto keys=counters::KeyPair::generate({Lanes,16,Rows});
    setups[0].push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
    start=Clock::now();auto tuned=context(true);
    setups[1].push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
    start=Clock::now();auto defaults=context(false);
    setups[2].push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
    tuned_stats=keys.public_key.statistics();default_stats=defaults.stats;
    check(tuned_stats.plaintext_modulus==tuned.stats.plaintext_modulus &&
          tuned_stats.ring_dimension==tuned.stats.ring_dimension &&
          tuned_stats.ciphertext_modulus_bits==tuned.stats.ciphertext_modulus_bits &&
          tuned_stats.rns_primes==tuned.stats.rns_primes,"Counter and baseline parameters differ");
    std::vector<std::vector<int64_t>> input(Rows,std::vector<int64_t>(Lanes));
    std::vector<int64_t> expected(Lanes);
    std::mt19937_64 rng(100+trial);
    auto set_input=[&](int mode) {
      std::fill(expected.begin(),expected.end(),0);
      for(unsigned i=0;i<Rows;++i)for(unsigned j=0;j<Lanes;++j) {
        auto value=mode==0?0:mode==1?65535:mode==2?((i+j)%2?65535:0):static_cast<int64_t>(rng()&65535);
        input[i][j]=value;expected[j]+=value;
      }
    };
    auto run=[&](unsigned path,bool record) {
      double e=0,a=0,d=0;
      std::vector<int64_t> answer;
      double total=timed([&] {
        if(path==0) {
          std::vector<counters::Ciphertext> ciphertexts;ciphertexts.reserve(Rows);
          e=timed([&] {
            for(const auto& row:input) {
              std::vector<uint64_t> unsigned_row(row.begin(),row.end());
              ciphertexts.push_back(keys.public_key.encrypt(unsigned_row));
            }
          });
          // Construction happens inside the timed expression without a dummy sum.
          auto begin=Clock::now();
          auto sum=keys.public_key.sum(ciphertexts);
          a=std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
          d=timed([&] {
            auto result=keys.secret_key.decrypt(sum);
            answer.assign(result.begin(),result.end());
          });
        } else {
          const auto& f=path==3?defaults:tuned;
          heir_adapter::Matrix ciphertexts(Rows);
          e=timed([&] {
            for(unsigned i=0;i<Rows;++i) {
              if(path==2) {
                auto pt=f.cc->MakePackedPlaintext(input[i]);
                ciphertexts[i]={f.cc->Encrypt(f.keys.publicKey,pt)};
              } else ciphertexts[i]=heir_adapter::encryptors[i](f.cc,input[i],f.keys.publicKey);
              check(ciphertexts[i].size()==1 && ciphertexts[i][0]->GetElements().size()==2,"Unexpected ciphertext shape");
            }
          });
          heir_adapter::Row sum;
          a=timed([&] {
            if(path==2) {
              auto accumulator=ciphertexts.front().front();
              for(unsigned i=1;i<Rows;++i)f.cc->EvalAddInPlace(accumulator,ciphertexts[i][0]);
              sum={accumulator};
            } else sum=heir_adapter::evaluate(f.cc,ciphertexts);
          });
          d=timed([&] {
            if(path==2) {
              Plaintext pt;auto result=f.cc->Decrypt(f.keys.secretKey,sum[0],&pt);
              check(result.isValid,"Direct BFV decryption failed");
              pt->SetLength(Lanes);answer=pt->GetPackedValue();
            } else answer=heir_adapter::decrypt(f.cc,sum,f.keys.secretKey);
          });
        }
      });
      check(answer==expected,"Incorrect counter sum");
      if(record) {
        auto& m=measurements[path];
        m.encrypt.push_back(e);m.add.push_back(a);m.decrypt.push_back(d);m.total.push_back(total);
      }
    };
    for(int mode:{0,1,2,3}){set_input(mode);for(unsigned path=0;path<4;++path)run(path,false);}
    for(unsigned sample=0;sample<samples;++sample) {
      set_input(3);
      for(unsigned offset=0;offset<4;++offset)run((sample+trial+offset)%4,true);
    }
    std::cout<<"Trial "<<trial+1<<": all outputs verified; tuned N="<<tuned_stats.ring_dimension
             <<", Q bits="<<tuned_stats.ciphertext_modulus_bits<<"; default N="<<default_stats.ring_dimension<<'\n'<<std::flush;
  }
  std::cout<<std::fixed<<std::setprecision(4);
  for(size_t i=0;i<4;++i)std::cout<<Names[i]<<": "<<median(measurements[i].total)<<" ms end to end\n";
  std::cout<<"HE-MAN input counters/s: "<<Rows*double(Lanes)*1000/median(measurements[0].total)<<'\n';
  if(!output.empty()) {
    std::ofstream out(output);if(!out)throw std::runtime_error("Cannot open results");
    out<<std::setprecision(12)<<"{\n\"hardware\":"<<std::quoted(hardware())
       <<",\n\"compiler\":"<<std::quoted(__VERSION__)<<",\n\"rows\":"<<Rows<<",\n\"lanes\":"<<Lanes
       <<",\n\"samples_per_key\":"<<samples<<",\n\"key_trials\":"<<trials
       <<",\n\"openfhe_security\":\"HEStd_128_classic\",\n\"threads\":1,\n\"openmp\":false"
       <<",\n\"public_key_encryption\":true,\n\"sum_budget\":"<<Rows
       <<",\n\"tuned_parameters\":";stats(out,tuned_stats);
    out<<",\n\"default_parameters\":";stats(out,default_stats);
    out<<",\n\"he_man_setup_ms\":";array(out,setups[0]);
    out<<",\n\"tuned_heir_setup_ms\":";array(out,setups[1]);
    out<<",\n\"default_heir_setup_ms\":";array(out,setups[2]);
    for(size_t i=0;i<4;++i){out<<",\n"<<std::quoted(Names[i])<<':';report(out,measurements[i]);}
    out<<",\n\"verified\":true,\n\"zero_maximum_alternating_verified\":true\n}\n";
    out.close();if(!out)throw std::runtime_error("Failed to write results");
  }
  return 0;
}catch(const std::exception& e){std::cerr<<"error: "<<e.what()<<'\n';return 1;}
