#include "counters.hpp"
#include <array>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>

using namespace he_man::counters;
unsigned checks=0;
void check(bool ok) {++checks;if(!ok)throw std::runtime_error("Counter correctness check failed");}
template<class E=std::invalid_argument,class F> void rejects(F f) {
  bool caught=false;
  try {f();}catch(const E&){caught=true;}
  check(caught);
}
int main() try {
  std::mt19937_64 rng(43);
  for(auto p:std::array<Parameters,6>{{{1,1,1},{64,16,32},{64,16,128},
                                      {2048,16,32},{64,16,32768},{7,8,5}}}) {
    auto keys=KeyPair::generate(p);
    auto pk=keys.public_key;auto sk=keys.secret_key;
    auto stats=pk.statistics();
    check(stats.plaintext_modulus>2*((uint64_t{1}<<p.input_bits)-1)*p.max_terms);
    check(stats.ring_dimension>=p.lanes);
    check((stats.plaintext_modulus-1)%(2*stats.ring_dimension)==0);
#ifdef HE_GRAYSKULL
    // Grayskull encrypts exactly when OpenFHE selected its ring; OpenFHE does otherwise.
    check(stats.grayskull==(stats.ring_dimension==2048 && stats.rns_primes==1));
#endif
    check(pk.parameters().max_terms==p.max_terms);
    std::vector<uint64_t> row(p.lanes,(uint64_t{1}<<p.input_bits)-1);
    auto original=pk.encrypt(row);
    check(sk.decrypt(original)==row);
    auto doubled=original;
    unsigned terms=1;
    while(terms<=p.max_terms/2) {
      doubled=doubled.add(doubled);terms*=2;
      check(doubled.terms()==terms);
    }
    check(sk.decrypt(original)==row); // shared-pointer aliases must be immutable
    auto expected=row;
    for(auto& n:expected)n*=terms;
    check(sk.decrypt(doubled)==expected);
    rejects<std::overflow_error>([&]{doubled.add(doubled);});
    // Exact declared maximum, including a non-power-of-two budget.
    auto maximum=doubled;
    while(maximum.terms()<p.max_terms)maximum=maximum.add(original);
    for(size_t i=0;i<row.size();++i)expected[i]=row[i]*p.max_terms;
    check(sk.decrypt(maximum)==expected);
    rejects<std::overflow_error>([&]{maximum.add(original);});
    std::array excessive{maximum,original};
    rejects<std::overflow_error>([&]{pk.sum(excessive);});
    // Fresh independent encryptions exercise noise, including mixed aggregation.
    std::vector<Ciphertext> ciphertexts;
    std::fill(expected.begin(),expected.end(),0);
    unsigned count=std::min(p.max_terms,128u);
    for(unsigned i=0;i<count;++i) {
      for(size_t j=0;j<row.size();++j) {
        row[j]=rng()&((uint64_t{1}<<p.input_bits)-1);
        expected[j]+=row[j];
      }
      ciphertexts.push_back(pk.encrypt(row));
    }
    auto sum=pk.sum(ciphertexts);
    check(sum.terms()==count);
    check(sk.decrypt(sum)==expected);
    check(sk.decrypt(ciphertexts.back())==row);
    check(sk.decrypt(pk.sum(ciphertexts))==expected); // inputs were not consumed
    std::fill(row.begin(),row.end(),0);
    check(sk.decrypt(pk.encrypt(row))==row);
    row[0]=uint64_t{1}<<p.input_bits;
    rejects<std::out_of_range>([&]{pk.encrypt(row);});
    row.pop_back();
    rejects([&]{pk.encrypt(row);});
    rejects([&]{pk.sum({});});
  }
  auto a=KeyPair::generate(), b=KeyPair::generate();
  std::vector<uint64_t> row(64,7);
  auto ac=a.public_key.encrypt(row),bc=b.public_key.encrypt(row);
  rejects([&]{ac.add(bc);});
  rejects([&]{b.secret_key.decrypt(ac);});
  std::array mixed{ac,bc};
  rejects([&]{a.public_key.sum(mixed);});
  auto moved=std::move(ac);
  rejects([&]{ac.terms();});
  rejects([&]{ac.add(moved);});
  check(a.secret_key.decrypt(moved)==row);
  auto moved_pk=std::move(a.public_key);
  rejects([&]{a.public_key.encrypt(row);});
  check(moved_pk.parameters().lanes==64);
  auto moved_sk=std::move(a.secret_key);
  rejects([&]{a.secret_key.decrypt(moved);});
  check(moved_sk.decrypt(moved)==row);
  for(auto p:std::array<Parameters,6>{{{0,16,32},{2049,16,32},{64,0,32},
                                      {64,17,32},{64,16,0},{64,16,32769}}})
    rejects([&]{KeyPair::generate(p);});
  std::cout<<checks<<" counter correctness checks passed\n";
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
