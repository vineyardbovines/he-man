#include "counters.hpp"
#include <seal/seal.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

namespace hc=he_man::counters;
using Clock=std::chrono::steady_clock;
struct Samples {std::vector<double> encrypt,add,decrypt,total;};
template<class F> double timed(F f) {
  auto start=Clock::now();f();
  return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
void check(bool v,const char* msg){if(!v)throw std::runtime_error(msg);}
double median(std::vector<double> a){std::sort(a.begin(),a.end());auto n=a.size();return n%2?a[n/2]:(a[n/2-1]+a[n/2])/2;}
void array(std::ostream& o,const std::vector<double>& v){o<<'[';for(size_t i=0;i<v.size();++i){if(i)o<<',';o<<v[i];}o<<']';}
void report(std::ostream& o,const Samples& s){
  o<<"{\"encrypt_ms\":";array(o,s.encrypt);o<<",\"aggregate_ms\":";array(o,s.add);
  o<<",\"decrypt_ms\":";array(o,s.decrypt);o<<",\"end_to_end_ms\":";array(o,s.total);o<<'}';
}
int main(int argc,char** argv) try {
  unsigned rows=32,lanes=1024,samples=9,trials=3,profile=0,sym_ring=4096,modbits=54;
  bool symmetric=false;std::string output;
  for(int i=1;i<argc;++i){
    std::string a=argv[i];
    if(a=="--symmetric"){symmetric=true;continue;}
    if(i+1==argc)throw std::invalid_argument("Missing argument");
    std::string v=argv[++i];
    if(a=="--json"){output=v;continue;}
    size_t used=0;auto n=std::stoul(v,&used);
    if(used!=v.size() || v.empty() || v[0]=='-' || n>32768)throw std::invalid_argument("Invalid number");
    if(a=="--rows")rows=static_cast<unsigned>(n);
    else if(a=="--lanes")lanes=static_cast<unsigned>(n);
    else if(a=="--samples")samples=static_cast<unsigned>(n);
    else if(a=="--trials")trials=static_cast<unsigned>(n);
    else if(a=="--profile-seconds")profile=static_cast<unsigned>(n);
    else if(a=="--ring")sym_ring=static_cast<unsigned>(n);
    else if(a=="--modbits")modbits=static_cast<unsigned>(n);
    else throw std::invalid_argument("Unknown option");
  }
  check(rows>=2 && rows<=128 && lanes>=1 && lanes<=2048 && samples>=1 && samples<=31 &&
        trials>=1 && trials<=10 && profile<=60,"Unsupported dimensions");
  check((symmetric && (sym_ring==2048 || sym_ring==4096) && modbits>=40 && modbits<=54) ||
        (!symmetric && modbits==54 && sym_ring==4096),"Only the symmetric track accepts parameter overrides");
  std::array<Samples,2> measurements;
  std::array<std::vector<double>,2> setups;
  int minimum_noise=10000;uint64_t t=0,q=0;unsigned n=0;
  for(unsigned trial=0;trial<trials;++trial) {
    auto start=Clock::now();
    auto keys=hc::KeyPair::generate({lanes,16,rows});
    setups[0].push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
    auto stats=keys.public_key.statistics();
    check(stats.rns_primes==1 && stats.ciphertext_modulus_bits==54,"Expected single-prime counter parameters");
    t=stats.plaintext_modulus;n=symmetric?sym_ring:stats.ring_dimension;
    start=Clock::now();
    seal::EncryptionParameters parms(seal::scheme_type::bfv);
    parms.set_poly_modulus_degree(n);
    parms.set_coeff_modulus(seal::CoeffModulus::Create(n,{static_cast<int>(modbits)}));
    parms.set_plain_modulus(t);
    seal::SEALContext context(parms,false,seal::sec_level_type::tc128);
    check(context.parameters_set(),"SEAL rejected parameters");
    check(context.first_context_data()->qualifiers().using_batching,"SEAL SIMD encoding unavailable");
    check(context.first_context_data()->parms().coeff_modulus().size()==1,"Unexpected SEAL data modulus");
    q=parms.coeff_modulus()[0].value();
    seal::KeyGenerator generator(context);
    seal::PublicKey pk;generator.create_public_key(pk);
    seal::Encryptor encryptor(context,pk);
    if(symmetric)encryptor.set_secret_key(generator.secret_key());
    seal::Decryptor decryptor(context,generator.secret_key());
    seal::Evaluator evaluator(context);seal::BatchEncoder encoder(context);
    setups[1].push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
    std::vector<std::vector<uint64_t>> input(rows,std::vector<uint64_t>(lanes));
    std::vector<uint64_t> expected(lanes);
    uint64_t state=100+trial;
    auto set_input=[&](unsigned mode){
      std::fill(expected.begin(),expected.end(),0);
      for(unsigned i=0;i<rows;++i)for(unsigned j=0;j<lanes;++j){
        // Same portable input generator used by the Swift harness, not crypto RNG.
        state=state*6364136223846793005ULL+1442695040888963407ULL;
        auto value=mode==0?0:mode==1?65535:mode==2?((i+j)%2?65535:0):(state>>32)&65535;
        input[i][j]=value;expected[j]+=value;
      }
    };
    auto run=[&](unsigned path,bool record){
      double e=0,a=0,d=0;std::vector<uint64_t> answer;
      int noise=-1;
      double total=timed([&]{
        if(path==0){
          std::vector<hc::Ciphertext> ciphertexts;ciphertexts.reserve(rows);
          e=timed([&]{for(const auto& row:input)ciphertexts.push_back(keys.public_key.encrypt(row));});
          auto begin=Clock::now();auto sum=keys.public_key.sum(ciphertexts);
          a=std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
          d=timed([&]{answer=keys.secret_key.decrypt(sum);});
        }else{
          std::vector<seal::Ciphertext> ciphertexts(rows);
          e=timed([&]{for(unsigned i=0;i<rows;++i){
            seal::Plaintext pt;encoder.encode(input[i],pt);
            if(symmetric)encryptor.encrypt_symmetric(pt,ciphertexts[i]);
            else encryptor.encrypt(pt,ciphertexts[i]);
          }});
          seal::Ciphertext sum;
          a=timed([&]{sum=ciphertexts.front();for(unsigned i=1;i<rows;++i)evaluator.add_inplace(sum,ciphertexts[i]);});
          d=timed([&]{seal::Plaintext pt;decryptor.decrypt(sum,pt);encoder.decode(pt,answer);answer.resize(lanes);});
          // Noise inspection is exclusively local and outside reported performance
          // runs. It cannot be exposed to an untrusted evaluator.
          if(!record)noise=decryptor.invariant_noise_budget(sum);
        }
      });
      check(answer==expected,"Incorrect sum");
      if(noise>=0){minimum_noise=std::min(minimum_noise,noise);check(noise>0,"SEAL exhausted noise budget");}
      if(record){auto& m=measurements[path];m.encrypt.push_back(e);m.add.push_back(a);m.decrypt.push_back(d);m.total.push_back(total);}
    };
    for(unsigned mode:{0,1,2,3}){set_input(mode);if(!symmetric)run(0,false);run(1,false);}
    if(profile){
      auto until=Clock::now()+std::chrono::seconds(profile);
      while(Clock::now()<until)run(0,false);
      return 0;
    }
    for(unsigned sample=0;sample<samples;++sample){
      set_input(3);
      if(symmetric)run(1,true);
      else for(unsigned offset=0;offset<2;++offset)run((sample+trial+offset)%2,true);
    }
    std::cout<<"Trial "<<trial+1<<": verified "<<rows<<" x "<<lanes<<'\n'<<std::flush;
  }
  std::cout<<std::fixed<<std::setprecision(4);
  if(!symmetric)std::cout<<"HE-MAN: "<<median(measurements[0].total)<<" ms; ";
  std::cout<<"SEAL "<<(symmetric?"symmetric":"public-key")<<": "<<median(measurements[1].total)<<" ms\n";
  if(!output.empty()){
    std::ofstream o(output);check(bool(o),"Cannot open output");o<<std::setprecision(12);
    o<<"{\"rows\":"<<rows<<",\"lanes\":"<<lanes<<",\"samples_per_key\":"<<samples<<",\"key_trials\":"<<trials
     <<",\"public_key_encryption\":"<<(symmetric?"false":"true")<<",\"threads\":1,\"ring_dimension\":"<<n
     <<",\"plaintext_modulus\":"<<t<<",\"seal_ciphertext_prime\":"<<q<<",\"ciphertext_modulus_bits\":"<<modbits
     <<",\"seal_security\":\"tc128\",\"seal_min_boundary_noise_budget_bits\":"<<minimum_noise
     <<",\"he_man_randomness\":"<<std::quoted(hc::randomness_backend())
     <<",\"compiler\":"<<std::quoted(__VERSION__)<<",\"he_man_setup_ms\":";array(o,setups[0]);
    o<<",\"seal_setup_ms\":";array(o,setups[1]);
    if(!symmetric){o<<",\"he_man\":";report(o,measurements[0]);}
    o<<",\"seal\":";report(o,measurements[1]);
    o<<",\"verified\":true,\"zero_maximum_alternating_verified\":true}\n";
    o.close();check(bool(o),"Failed output write");
  }
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
