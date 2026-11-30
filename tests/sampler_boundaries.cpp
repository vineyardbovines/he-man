#include "counters.hpp"
#include <openfhe/pke/openfhe.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <random>

using Sampler=lbcrypto::DiscreteGaussianGeneratorImpl<lbcrypto::NativeVector>;
// Test-only access to actual CDF state, without changing the production class.
// Sampling itself goes through the public GenerateInt(PRNG&) implementation.
template<class Tag,typename Tag::Type member> struct Access {
  friend typename Tag::Type access(Tag){return member;}
};
struct Cdf {using Type=std::vector<double> Sampler::*;friend Type access(Cdf);};
struct Offset {using Type=double Sampler::*;friend Type access(Offset);};
template struct Access<Cdf,&Sampler::m_vals>;
template struct Access<Offset,&Sampler::m_a>;
class PairStream final:public PRNG {
 public:
  explicit PairStream(uint64_t bits):words{static_cast<uint32_t>(bits),static_cast<uint32_t>(bits>>32)}{}
  result_type operator()() override{return words.at(used++);}
  std::array<uint32_t,2> words;
  unsigned used=0;
};
unsigned checks=0;
void check(bool ok){++checks;if(!ok)throw std::runtime_error("Sampler boundary check failed");}
void sample(const Sampler& sampler,uint64_t bits){
  PairStream reference(bits),production(bits);
  // Independent reference: standard-library conversion and full lower_bound.
  // Dev explicitly clamps the rare rounded-to-one value on libc++ as well.
  double u=std::min(std::uniform_real_distribution<double>(0,1)(reference),std::nextafter(1.0,0.0));
  double seed=u-0.5,tmp=std::abs(seed)-(sampler.*access(Offset{}))/2;
  const auto& values=sampler.*access(Cdf{});
  auto position=std::lower_bound(values.begin(),values.end(),tmp);
  bool expected_throw=tmp>0 && position==values.end();
  int64_t expected=tmp<=0?0:static_cast<int64_t>(position-values.begin()+1)*(seed>0?1:-1);
  bool threw=false;int64_t actual=0;
  try {actual=sampler.GenerateInt(production);}catch(const std::exception&){threw=true;}
  check(threw==expected_throw && (threw || actual==expected));
  check(production.used==2);
}
void around(const Sampler& sampler,double u){
  for(double v:{std::nextafter(u,-INFINITY),u,std::nextafter(u,INFINITY)}){
    if(v<0 || v>1)continue;
    const uint64_t bits=v==1?UINT64_MAX:static_cast<uint64_t>(std::ldexp(static_cast<long double>(v),64));
    sample(sampler,bits);
    if(bits)sample(sampler,bits-1);
    if(bits<UINT64_MAX)sample(sampler,bits+1);
  }
}
void table(const Sampler& sampler){
  for(double u:{0.,0.25,0.5,0.75,1.})around(sampler,u);
  const double offset=(sampler.*access(Offset{}))/2;
  for(double v:sampler.*access(Cdf{}))for(double sign:{-1.,1.})around(sampler,0.5+sign*(offset+v));
}
int main() try {
  for(double sigma:{0.,1.1,3.2,10.,100.,299.})table(Sampler(sigma));
  Sampler synthetic(3.2);synthetic.*access(Offset{})=0;
  for(unsigned n=0;n<=34;++n){
    auto& values=synthetic.*access(Cdf{});values.clear();
    for(unsigned i=0;i<n;++i)values.push_back(static_cast<double>(i/3)/64);
    table(synthetic); // Empty/short tables, duplicate plateaus, 16-entry head/tail.
    // Exact CDF equality and adjacent doubles at every position in the head
    // and tail, using a magnitude exactly reachable from the supplied words.
    const uint64_t bits=0xc000000000000000ULL; // u=.75, magnitude=.25.
    for(unsigned split=0;split<n;++split){
      values.assign(n,std::nextafter(0.25,INFINITY));
      std::fill_n(values.begin(),split,std::nextafter(0.25,-INFINITY));
      values[split]=0.25;
      sample(synthetic,bits);
      if(split+1<n){values[split+1]=0.25;sample(synthetic,bits);}
    }
  }
  auto keys=he_man::counters::KeyPair::generate();
  for(double sigma:{300.,301.,1000.}){
    Sampler sampler(sigma);auto values=sampler.GenerateIntVector(1024);
    check(values.size()==1024);
    check(std::any_of(values.begin(),values.end(),[](auto v){return v!=0;}));
    for(auto v:values)check(std::abs(static_cast<double>(v))<30*sigma);
  }
  std::cout<<checks<<" production sampler boundary and dispatch checks passed\n";
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
