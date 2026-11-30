#pragma once
#include <utils/prng/prng.h>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <array>
#include <new>
#include <stdexcept>
#include <unistd.h>
#ifdef __linux__
#include <sys/mman.h>
#endif

namespace he_man::detail {
// Buffer an established private DRBG, not a new random-number algorithm.
// OpenFHE creates a distinct engine for each thread in our non-OpenMP build.
// Continued child use requires a single-threaded/quiescent fork. If other
// threads may be in OpenSSL or C++ runtime code, the child must exec instead.
// Kernel-cleared storage (Linux) or PID checks (fallback) cover even child
// handlers registered before engine construction. Neither path installs hooks.
enum class ForkProtection { automatic, pid };
class OpenSSLRandom final:public PRNG {
  struct Buffer {
    // The kernel can zero this independently of C++ stores during fork.
    volatile uint32_t valid=0;
    std::array<result_type,4096> words{};
  };
 public:
  explicit OpenSSLRandom(ForkProtection protection=ForkProtection::automatic) {
#if defined(__linux__) && defined(MADV_WIPEONFORK)
    if(protection==ForkProtection::automatic) {
      void* memory=mmap(nullptr,sizeof(Buffer),PROT_READ|PROT_WRITE,
                        MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
      if(memory!=MAP_FAILED) {
        if(madvise(memory,sizeof(Buffer),MADV_WIPEONFORK)==0) {
          buffer_=new(memory) Buffer{};
          wipes_on_fork_=true;
          return;
        }
        munmap(memory,sizeof(Buffer));
      }
    }
#else
    (void)protection;
#endif
    // Unsupported/denied madvise or mmap failure never disables fork checking.
    buffer_=new Buffer{};
  }
  OpenSSLRandom(const OpenSSLRandom&)=delete;
  OpenSSLRandom& operator=(const OpenSSLRandom&)=delete;
  ~OpenSSLRandom() override {
    OPENSSL_cleanse(buffer_->words.data(),sizeof(buffer_->words));
#ifdef __linux__
    if(wipes_on_fork_) {
      buffer_->~Buffer();
      munmap(buffer_,sizeof(Buffer));
      return;
    }
#endif
    delete buffer_;
  }
  bool wipes_on_fork() const noexcept {return wipes_on_fork_;}
  result_type operator()() override {
    if(wipes_on_fork_) {
      if(!buffer_->valid)cursor_=buffer_->words.size();
    }else {
      const auto pid=getpid();
      if(pid!=pid_) {
        OPENSSL_cleanse(buffer_->words.data(),sizeof(buffer_->words));
        cursor_=buffer_->words.size();pid_=pid;
      }
    }
    if(cursor_==buffer_->words.size()) {
      // Bypass RAND_priv_bytes_ex's legacy process-wide RAND_METHOD override.
      // Fetch on refill: OpenSSL owns this thread-local private DRBG context.
      auto* private_drbg=RAND_get0_private(nullptr);
      if(!private_drbg || EVP_RAND_generate(private_drbg,
          reinterpret_cast<unsigned char*>(buffer_->words.data()),sizeof(buffer_->words),256,0,nullptr,0)!=1) {
        OPENSSL_cleanse(buffer_->words.data(),sizeof(buffer_->words));
        throw std::runtime_error("OpenSSL private DRBG failed");
      }
      cursor_=0;
      buffer_->valid=1;
    }
    auto value=buffer_->words[cursor_];
    buffer_->words[cursor_++]=0;
    return value;
  }
 private:
  Buffer* buffer_=nullptr;
  size_t cursor_=4096;
  bool wipes_on_fork_=false;
  pid_t pid_=getpid();
};
inline PRNG* make_openssl_random(){return new OpenSSLRandom();}
}
