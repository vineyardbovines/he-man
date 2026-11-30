#include <math/distributiongenerator.h>
#include <array>
#include <atomic>
#include <barrier>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

using lbcrypto::PseudoRandomNumberGenerator;
// Test-only engine, in a separate executable which never creates keys.
class Marker final:public PRNG {
 public:
  result_type operator()() override{return 0x12345678;}
};
PRNG* marker(){return new Marker;}
void check(bool ok){if(!ok)throw std::runtime_error("Factory regression check failed");}
int main(int argc,char** argv) try {
  const std::string mode=argc>1?argv[1]:"race";
  if(mode=="early")PseudoRandomNumberGenerator::SetPRNGFactory(marker);
  if(mode=="late")PseudoRandomNumberGenerator::InitPRNGEngine();
  std::barrier start(17);
  std::array<bool,16> custom{};
  std::atomic<bool> accepted{false};
  std::vector<std::thread> workers;
  for(size_t i=0;i<custom.size();++i)workers.emplace_back([&,i]{
    start.arrive_and_wait();
    auto& engine=PseudoRandomNumberGenerator::GetPRNG();
    custom[i]=dynamic_cast<Marker*>(&engine)!=nullptr;
    for(unsigned j=0;j<1024;++j)(void)engine();
  });
  start.arrive_and_wait();
  try {PseudoRandomNumberGenerator::SetPRNGFactory(marker);accepted=true;}
  catch(const std::exception&){}
  for(auto& worker:workers)worker.join();
  for(bool selected:custom)check(selected==accepted.load());
  if(mode=="early")check(accepted);
  if(mode=="late")check(!accepted);
  bool rejected=false;
  try {PseudoRandomNumberGenerator::SetPRNGFactory(nullptr);}catch(const std::exception&){rejected=true;}
  check(rejected);
  std::cout<<"Factory "<<mode<<" passed; all threads selected "<<(accepted?"custom":"default")<<'\n';
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
