#include "he.hpp"
#include "adapter.hpp"
#include <algorithm>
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

using Clock = std::chrono::steady_clock;
constexpr unsigned Rows = heir_adapter::rows, Lanes = heir_adapter::lanes;
constexpr uint64_t PlainMod = heir_adapter::plaintext_modulus;
using Input = std::vector<std::vector<int64_t>>;
struct Measurements {
  std::vector<double> encrypt, aggregate, decrypt, total;
};
template<class F> double timed(F action) {
  auto begin=Clock::now(); action();
  return std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
}
void check(bool ok,const char* reason) { if(!ok) throw std::runtime_error(reason); }
double median(std::vector<double> values) {
  std::sort(values.begin(),values.end());
  auto i=values.size()/2;
  return values.size()%2 ? values[i] : (values[i-1]+values[i])/2;
}
void save(Measurements& m, double e,double a,double d,double t) {
  m.encrypt.push_back(e);m.aggregate.push_back(a);m.decrypt.push_back(d);m.total.push_back(t);
}
void array(std::ostream& out,const std::vector<double>& values) {
  out<<'[';
  for(size_t i=0;i<values.size();++i) { if(i)out<<',';out<<values[i]; }
  out<<']';
}
void report(std::ostream& out,const Measurements& m) {
  out<<"{\"encrypt_ms\":";array(out,m.encrypt);
  out<<",\"aggregate_ms\":";array(out,m.aggregate);
  out<<",\"decrypt_ms\":";array(out,m.decrypt);
  out<<",\"end_to_end_ms\":";array(out,m.total);out<<'}';
}
std::string hardware() {
#ifdef __APPLE__
  char value[256]{};size_t size=sizeof(value);
  if(sysctlbyname("machdep.cpu.brand_string",value,&size,nullptr,0)==0)return value;
#endif
  return "unknown";
}
int main(int argc,char** argv) try {
  unsigned samples=9,trials=3;
  std::string output;
  for(int i=1;i<argc;++i) {
    std::string arg=argv[i];
    if(arg=="--help") { std::cout<<"[--samples 9] [--trials 3] [--json path]\n";return 0; }
    if(i+1==argc)throw std::invalid_argument("Missing option value");
    std::string value=argv[++i];
    if(arg=="--json") {output=value;continue;}
    size_t used=0;unsigned long n=std::stoul(value,&used);
    if(used!=value.size() || n>31 || n==0 || value[0]=='-')throw std::invalid_argument("Invalid count");
    if(arg=="--samples")samples=static_cast<unsigned>(n);
    else if(arg=="--trials")trials=static_cast<unsigned>(n);
    else throw std::invalid_argument("Unknown option");
  }
  check(samples<=31 && trials<=10,"Run dimensions too large");
  std::cout<<"HE-MAN vs HEIR/OpenFHE BGV: "<<Rows<<" rows x "<<Lanes<<" lanes\n"
           <<hardware()<<"; public-key encryption; one thread; nominal 128-bit classical target\n"<<std::flush;
  Measurements he,heir,direct;
  std::vector<double> he_setup,fhe_setup;
  std::vector<unsigned> rings,q_bits,limbs;
  uint64_t coefficient_bytes=0;
  for(unsigned trial=0;trial<trials;++trial) {
    auto begin=Clock::now();
    auto keys=he_man::KeyPair::generate(3072);
    he_setup.push_back(std::chrono::duration<double,std::milli>(Clock::now()-begin).count());
    // The executed circuit sums Rows inputs. Match that bound in both schemes.
    const he_man::Packing packing(keys.public_key,Lanes,16,Rows);
    begin=Clock::now();
    auto cc=sum_rows__generate_crypto_context();
    auto params=std::dynamic_pointer_cast<CryptoParametersBGVRNS>(cc->GetCryptoParameters());
    check(bool(params),"Expected BGV parameters");
    check(params->GetStdLevel()==HEStd_128_classic,"OpenFHE security checks must remain enabled");
    check(cc->GetCryptoParameters()->GetPlaintextModulus()==PlainMod,"Plaintext modulus mismatch");
    auto fhe_keys=cc->KeyGen();
    check(fhe_keys.good(),"OpenFHE key generation failed");
    cc=sum_rows__configure_crypto_context(cc,fhe_keys.secretKey);
    fhe_setup.push_back(std::chrono::duration<double,std::milli>(Clock::now()-begin).count());
    rings.push_back(cc->GetRingDimension());
    check((PlainMod-1)%(2*rings.back())==0,"Plaintext modulus must support the selected batch dimension");
    q_bits.push_back(cc->GetCryptoParameters()->GetElementParams()->GetModulus().GetMSB());
    limbs.push_back(static_cast<unsigned>(cc->GetCryptoParameters()->GetElementParams()->GetParams().size()));
    coefficient_bytes=uint64_t{2}*rings.back()*limbs.back()*sizeof(uint64_t);
    std::cout<<"Trial "<<trial+1<<": ring "<<rings.back()<<", log2(Q) rounded up "<<q_bits.back()
             <<", "<<limbs.back()<<" RNS primes\n"<<std::flush;
    std::mt19937_64 rng(42+trial);
    Input input(Rows,std::vector<int64_t>(Lanes));
    std::vector<int64_t> expected(Lanes);
    auto set_input=[&](int mode) {
      std::fill(expected.begin(),expected.end(),0);
      for(auto& row:input)for(unsigned lane=0;lane<Lanes;++lane) {
        row[lane]=mode==0 ? 0 : mode==1 ? 65535 : static_cast<int64_t>(rng()&65535);
        expected[lane]+=row[lane];
      }
    };
    auto run_he=[&](bool record) {
      double e=0,a=0,d=0;std::vector<uint64_t> answer;
      double total=timed([&] {
        std::vector<he_man::PackedCiphertext> ciphertexts;ciphertexts.reserve(Rows);
        e=timed([&] {
          for(const auto& row:input) {
            std::vector<uint64_t> unsigned_row(row.begin(),row.end());
            ciphertexts.push_back(packing.encrypt(unsigned_row));
          }
        });
        auto sum=ciphertexts.front();
        a=timed([&] {for(unsigned i=1;i<Rows;++i)sum=sum.add(ciphertexts[i]);});
        d=timed([&] {answer=packing.decrypt(keys.secret_key,sum);});
      });
      check(std::equal(answer.begin(),answer.end(),expected.begin(),expected.end()),"HE-MAN incorrect sum");
      if(record)save(he,e,a,d,total);
    };
    auto run_fhe=[&](bool generated,bool record) {
      double e=0,a=0,d=0;std::vector<int64_t> answer;
      double total=timed([&] {
        heir_adapter::Matrix ciphertexts(Rows);
        e=timed([&] {
          for(unsigned i=0;i<Rows;++i) {
            if(generated) {
              ciphertexts[i]=heir_adapter::encryptors[i](cc,input[i],fhe_keys.publicKey);
            } else {
              auto plaintext=cc->MakePackedPlaintext(input[i]);
              ciphertexts[i]={cc->Encrypt(fhe_keys.publicKey,plaintext)};
            }
            check(ciphertexts[i].size()==1,"Expected one independent ciphertext per contributor");
            check(ciphertexts[i].front()->GetElements().size()==2,"Unexpected ciphertext dimension");
          }
        });
        heir_adapter::Row sum;
        a=timed([&] {
          if(generated)sum=heir_adapter::evaluate(cc,ciphertexts);
          else {
            auto accumulator=ciphertexts.front().front();
            for(unsigned i=1;i<Rows;++i)cc->EvalAddInPlace(accumulator,ciphertexts[i].front());
            sum={accumulator};
          }
        });
        d=timed([&] {
          if(generated)answer=heir_adapter::decrypt(cc,sum,fhe_keys.secretKey);
          else {
            Plaintext plaintext;cc->Decrypt(fhe_keys.secretKey,sum.front(),&plaintext);
            plaintext->SetLength(Lanes);answer=plaintext->GetPackedValue();
          }
        });
      });
      check(answer==expected,generated?"HEIR incorrect sum":"Direct OpenFHE incorrect sum");
      if(record)save(generated?heir:direct,e,a,d,total);
    };
    // Fresh ciphertexts for each invocation: HEIR emits destructive EvalAddInPlace.
    // Untimed checks cover zero and worst-case bounded inputs for every fresh key.
    for(int mode:{0,1}) {set_input(mode);run_he(false);run_fhe(true,false);run_fhe(false,false);}
    set_input(2);
    run_he(false);run_fhe(true,false);run_fhe(false,false); // warmup
    for(unsigned sample=0;sample<samples;++sample) {
      for(unsigned offset=0;offset<3;++offset) {
        switch((sample+trial+offset)%3) {
          case 0:run_he(true);break;
          case 1:run_fhe(true,true);break;
          case 2:run_fhe(false,true);break;
        }
      }
    }
    std::cout<<"Trial "<<trial+1<<": all samples and boundary cases verified\n"<<std::flush;
  }
  std::cout<<std::fixed<<std::setprecision(4)
           <<"\nMedian milliseconds       HE-MAN       HEIR BGV     Direct BGV\n";
  auto line=[&](const char* name,const auto& x,const auto& y,const auto& z) {
    std::cout<<std::left<<std::setw(25)<<name<<std::right<<std::setw(11)<<median(x)
             <<std::setw(15)<<median(y)<<std::setw(15)<<median(z)<<'\n';
  };
  line("Encrypt all inputs",he.encrypt,heir.encrypt,direct.encrypt);
  line("Aggregate",he.aggregate,heir.aggregate,direct.aggregate);
  line("Decrypt + unpack",he.decrypt,heir.decrypt,direct.decrypt);
  line("End to end",he.total,heir.total,direct.total);
  std::cout<<"HEIR end-to-end speedup over HE-MAN: "<<median(he.total)/median(heir.total)<<"x\n"
           <<"Paillier raw ciphertext: 768 bytes; BGV native coefficient storage: "<<coefficient_bytes
           <<" bytes per contributor (not serialized wire formats)\n";
  if(!output.empty()) {
    std::ofstream json(output);if(!json)throw std::runtime_error("Cannot open result file");
    json<<std::setprecision(12)<<"{\n\"hardware\":"<<std::quoted(hardware())
        <<",\n\"compiler\":"<<std::quoted(__VERSION__)<<",\n\"rows\":"<<Rows<<",\n\"lanes\":"<<Lanes
        <<",\n\"samples_per_key\":"<<samples<<",\n\"key_trials\":"<<trials
        <<",\n\"paillier_bits\":3072,\n\"security_target\":\"128-bit classical (conventional estimates)\","
        <<"\n\"openfhe_security\":\"HEStd_128_classic\",\n\"plaintext_modulus\":"<<PlainMod
        <<",\n\"threads\":1,\n\"openmp\":false,\n\"public_key_encryption\":true,"
        <<"\n\"independent_contributor_ciphertexts\":true,\n\"sum_budget\":"<<Rows
        <<",\n\"ring_dimension\":"<<rings.front()<<",\n\"ciphertext_modulus_bits\":"<<q_bits.front()
        <<",\n\"rns_primes\":"<<limbs.front()<<",\n\"bgv_native_coefficient_bytes\":"<<coefficient_bytes
        <<",\n\"paillier_raw_ciphertext_bytes\":768,\n\"he_man_setup_ms\":";array(json,he_setup);
    json<<",\n\"heir_setup_ms\":";array(json,fhe_setup);
    json<<",\n\"he_man\":";report(json,he);
    json<<",\n\"heir_bgv\":";report(json,heir);
    json<<",\n\"direct_bgv\":";report(json,direct);
    json<<",\n\"verified\":true,\n\"zero_and_maximum_verified\":true\n}\n";
    json.close();if(!json)throw std::runtime_error("Result write failed");
  }
  return 0;
}catch(const std::exception& error){std::cerr<<"error: "<<error.what()<<'\n';return 1;}
