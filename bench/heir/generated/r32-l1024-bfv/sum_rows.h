
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>
#include "openfhe/pke/openfhe.h"  // from @openfhe

using namespace lbcrypto;
using CiphertextT = Ciphertext<DCRTPoly>;
using ConstCiphertextT = ConstCiphertext<DCRTPoly>;
using CCParamsT = CCParams<CryptoContextBFVRNS>;
using CryptoContextT = CryptoContext<DCRTPoly>;
using EvalKeyT = EvalKey<DCRTPoly>;
using PlaintextT = Plaintext;
using PrivateKeyT = PrivateKey<DCRTPoly>;
using PublicKeyT = PublicKey<DCRTPoly>;

// Assumes a little-endian target.
template <typename T>
std::vector<T> load_resource(const std::string& path, size_t size) {
  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Failed to open file: " << path << std::endl;
    std::abort();
  }
  std::vector<T> data(size);
  file.read(reinterpret_cast<char*>(data.data()), size * sizeof(T));
  if (!file) {
    std::cerr << "Failed to read expected number of bytes from: " << path << std::endl;
    std::abort();
  }
  return data;
}

// Specialization for bool to avoid std::vector<bool>::data() compilation failure.
template <>
inline std::vector<bool> load_resource<bool>(const std::string& path, size_t size) {
  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Failed to open file: " << path << std::endl;
    std::abort();
  }
  std::vector<char> temp(size);
  file.read(temp.data(), size);
  if (!file) {
    std::cerr << "Failed to read expected number of bytes from: " << path << std::endl;
    std::abort();
  }
  std::vector<bool> data(size);
  for (size_t i = 0; i < size; ++i) {
    data[i] = temp[i] != 0;
  }
  return data;
}

std::vector<CiphertextT> sum_rows(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3, std::vector<CiphertextT> v4, std::vector<CiphertextT> v5, std::vector<CiphertextT> v6, std::vector<CiphertextT> v7, std::vector<CiphertextT> v8, std::vector<CiphertextT> v9, std::vector<CiphertextT> v10, std::vector<CiphertextT> v11, std::vector<CiphertextT> v12, std::vector<CiphertextT> v13, std::vector<CiphertextT> v14, std::vector<CiphertextT> v15, std::vector<CiphertextT> v16, std::vector<CiphertextT> v17, std::vector<CiphertextT> v18, std::vector<CiphertextT> v19, std::vector<CiphertextT> v20, std::vector<CiphertextT> v21, std::vector<CiphertextT> v22, std::vector<CiphertextT> v23, std::vector<CiphertextT> v24, std::vector<CiphertextT> v25, std::vector<CiphertextT> v26, std::vector<CiphertextT> v27, std::vector<CiphertextT> v28, std::vector<CiphertextT> v29, std::vector<CiphertextT> v30, std::vector<CiphertextT> v31);
std::vector<CiphertextT> sum_rows__encrypt__arg0(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg1(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg2(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg3(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg4(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg5(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg6(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg7(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg8(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg9(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg10(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg11(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg12(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg13(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg14(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg15(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg16(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg17(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg18(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg19(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg20(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg21(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg22(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg23(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg24(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg25(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg26(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg27(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg28(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg29(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg30(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg31(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<int64_t> sum_rows__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk);
CryptoContextT sum_rows__generate_crypto_context();
CryptoContextT sum_rows__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk);
