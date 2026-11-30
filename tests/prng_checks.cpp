#include "openssl_prng.hpp"
#include <array>
#include <iostream>
#include <cstring>
#include <csignal>
#include <pthread.h>
#include <set>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
#include <vector>
#include <string>
#ifdef HE_TEST_DENY_WIPE
#include <cerrno>
extern "C" int __wrap_madvise(void*,size_t,int){errno=EINVAL;return -1;}
#endif
using he_man::detail::OpenSSLRandom;
using he_man::detail::ForkProtection;
ForkProtection protection=ForkProtection::automatic;
using Block=std::array<uint32_t,32>;
Block block(OpenSSLRandom& rng){Block b{};for(auto& v:b)v=rng();return b;}
void check(bool ok){if(!ok)throw std::runtime_error("Randomness regression check failed");}
OpenSSLRandom* inherited=nullptr;
int child_fd=-1;
void early_child_handler(){
  alarm(10);
  if(!inherited)return;
  try {
    auto b=block(*inherited);
    if(write(child_fd,b.data(),sizeof(b))!=static_cast<ssize_t>(sizeof(b)))_exit(4);
  }catch(...){_exit(5);}
}
#ifndef OPENSSL_NO_DEPRECATED_3_0
int fake_bytes(unsigned char* out,int count){std::memset(out,0x42,static_cast<size_t>(count));return 1;}
int fake_status(){return 1;}
#endif
int main(int argc,char** argv) try {
  const std::string mode=argc>1?argv[1]:"automatic";
  if(mode=="--pid")protection=ForkProtection::pid;
  else check(mode=="automatic" || mode=="--require-wipe" || mode=="--require-pid");
  // Register before engine construction. Continued RNG use here is tested only
  // with all workers joined: active-thread forks require exec, not RNG calls.
  check(pthread_atfork(nullptr,nullptr,early_child_handler)==0);
  OpenSSLRandom rng(protection);
  if(mode=="--require-wipe")check(rng.wipes_on_fork());
  if(mode=="--pid" || mode=="--require-pid")check(!rng.wipes_on_fork());
  std::set<Block> seen;
  // Cross buffer refill boundaries repeatedly.
  for(unsigned i=0;i<1024;++i)check(seen.insert(block(rng)).second);
  std::array<Block,8> parallel{};std::vector<std::thread> workers;
  for(size_t i=0;i<parallel.size();++i)workers.emplace_back([&,i]{OpenSSLRandom local(protection);parallel[i]=block(local);});
  for(auto& thread:workers)thread.join();
  for(const auto& b:parallel)check(seen.insert(b).second);
#ifndef OPENSSL_NO_DEPRECATED_3_0
  // A legacy override installed both before construction and after prior use
  // must not replace the private provider DRBG, including on buffer refills.
  const auto* original=RAND_get_rand_method();
  RAND_METHOD fake{nullptr,fake_bytes,nullptr,nullptr,fake_bytes,fake_status};
  check(RAND_set_rand_method(&fake)==1);
  std::array<unsigned char,32> legacy{};
  check(RAND_priv_bytes_ex(nullptr,legacy.data(),legacy.size(),256)==1);
  for(auto b:legacy)check(b==0x42); // Prove the adversarial override is active.
  OpenSSLRandom after_override(protection);
  Block constant{};constant.fill(0x42424242);
  for(unsigned i=0;i<256;++i){check(block(rng)!=constant);check(block(after_override)!=constant);}
  check(RAND_set_rand_method(original)==1);
#endif
  // Fork while a partially consumed entropy buffer is live. Parent and child
  // must not return the same unread bytes inherited from that buffer.
  (void)rng();
  int pipefd[2];check(pipe(pipefd)==0);
  inherited=&rng;child_fd=pipefd[1];
  pid_t child=fork();check(child>=0);
  if(child==0){
    close(pipefd[0]);
    try {
      // Also exercise construction after the quiescent fork; there are no
      // inherited HE-MAN once-flags or lazy atfork registrations.
      OpenSSLRandom fresh(protection);auto b=block(fresh);
      ssize_t sent=write(pipefd[1],b.data(),sizeof(b));
      _exit(sent==static_cast<ssize_t>(sizeof(b))?0:2);
    }catch(...){_exit(3);}
  }
  inherited=nullptr;close(pipefd[1]);auto parent=block(rng);std::array<Block,2> child_blocks{};
  size_t received=0;
  while(received<sizeof(child_blocks)) {
    auto n=read(pipefd[0],reinterpret_cast<char*>(child_blocks.data())+received,sizeof(child_blocks)-received);
    check(n>0);received+=static_cast<size_t>(n);
  }
  close(pipefd[0]);int status=0;check(waitpid(child,&status,0)==child);
  check(WIFEXITED(status) && WEXITSTATUS(status)==0);
  check(parent!=child_blocks[0] && parent!=child_blocks[1] && child_blocks[0]!=child_blocks[1]);
  // Repeated forks from one live engine and a grandchild exercise retained
  // kernel wipe flags as well as PID fallback beyond the first child handler.
  for(unsigned trial=0;trial<3;++trial) {
    int fds[2];check(pipe(fds)==0);
    auto first=fork();check(first>=0);
    if(first==0) {
      alarm(10);close(fds[0]);
      auto child_value=block(rng);
      if(write(fds[1],child_value.data(),sizeof(child_value))!=static_cast<ssize_t>(sizeof(child_value)))_exit(6);
      auto grandchild=fork();if(grandchild<0)_exit(7);
      if(grandchild==0){
        alarm(10);auto v=block(rng);
        _exit(write(fds[1],v.data(),sizeof(v))==static_cast<ssize_t>(sizeof(v))?0:8);
      }
      auto after=block(rng);int status=0;
      if(waitpid(grandchild,&status,0)!=grandchild || !WIFEXITED(status) || WEXITSTATUS(status)!=0)_exit(9);
      _exit(write(fds[1],after.data(),sizeof(after))==static_cast<ssize_t>(sizeof(after))?0:10);
    }
    close(fds[1]);auto parent_value=block(rng);std::array<Block,3> descendants{};
    size_t count=0;
    while(count<sizeof(descendants)) {
      auto n=read(fds[0],reinterpret_cast<char*>(descendants.data())+count,sizeof(descendants)-count);
      check(n>0);count+=static_cast<size_t>(n);
    }
    close(fds[0]);int status=0;check(waitpid(first,&status,0)==first);
    check(WIFEXITED(status) && WEXITSTATUS(status)==0);
    std::set<Block> unique{parent_value};for(const auto& v:descendants)check(unique.insert(v).second);
  }
  std::cout<<"Fork protection: "<<(rng.wipes_on_fork()?"MADV_WIPEONFORK":"PID fallback")<<'\n';
  std::cout<<"Buffer, thread, quiescent fork ordering, child construction, and legacy override checks passed\n";
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
