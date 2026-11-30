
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

std::vector<CiphertextT> sum_rows(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3, std::vector<CiphertextT> v4, std::vector<CiphertextT> v5, std::vector<CiphertextT> v6, std::vector<CiphertextT> v7, std::vector<CiphertextT> v8, std::vector<CiphertextT> v9, std::vector<CiphertextT> v10, std::vector<CiphertextT> v11, std::vector<CiphertextT> v12, std::vector<CiphertextT> v13, std::vector<CiphertextT> v14, std::vector<CiphertextT> v15, std::vector<CiphertextT> v16, std::vector<CiphertextT> v17, std::vector<CiphertextT> v18, std::vector<CiphertextT> v19, std::vector<CiphertextT> v20, std::vector<CiphertextT> v21, std::vector<CiphertextT> v22, std::vector<CiphertextT> v23, std::vector<CiphertextT> v24, std::vector<CiphertextT> v25, std::vector<CiphertextT> v26, std::vector<CiphertextT> v27, std::vector<CiphertextT> v28, std::vector<CiphertextT> v29, std::vector<CiphertextT> v30, std::vector<CiphertextT> v31) {
  [[maybe_unused]] size_t v32 = 0;
  auto ct = v0[0];
  const auto& ct1 = v1[0];
  cc->EvalAddInPlace(ct, ct1);
  auto ct3 = v2[0];
  const auto& ct4 = v3[0];
  cc->EvalAddInPlace(ct3, ct4);
  cc->EvalAddInPlace(ct, ct3);
  auto ct7 = v4[0];
  const auto& ct8 = v5[0];
  cc->EvalAddInPlace(ct7, ct8);
  auto ct10 = v6[0];
  const auto& ct11 = v7[0];
  cc->EvalAddInPlace(ct10, ct11);
  cc->EvalAddInPlace(ct7, ct10);
  cc->EvalAddInPlace(ct, ct7);
  auto ct15 = v8[0];
  const auto& ct16 = v9[0];
  cc->EvalAddInPlace(ct15, ct16);
  auto ct18 = v10[0];
  const auto& ct19 = v11[0];
  cc->EvalAddInPlace(ct18, ct19);
  cc->EvalAddInPlace(ct15, ct18);
  auto ct22 = v12[0];
  const auto& ct23 = v13[0];
  cc->EvalAddInPlace(ct22, ct23);
  auto ct25 = v14[0];
  const auto& ct26 = v15[0];
  cc->EvalAddInPlace(ct25, ct26);
  cc->EvalAddInPlace(ct22, ct25);
  cc->EvalAddInPlace(ct15, ct22);
  cc->EvalAddInPlace(ct, ct15);
  auto ct31 = v16[0];
  const auto& ct32 = v17[0];
  cc->EvalAddInPlace(ct31, ct32);
  auto ct34 = v18[0];
  const auto& ct35 = v19[0];
  cc->EvalAddInPlace(ct34, ct35);
  cc->EvalAddInPlace(ct31, ct34);
  auto ct38 = v20[0];
  const auto& ct39 = v21[0];
  cc->EvalAddInPlace(ct38, ct39);
  auto ct41 = v22[0];
  const auto& ct42 = v23[0];
  cc->EvalAddInPlace(ct41, ct42);
  cc->EvalAddInPlace(ct38, ct41);
  cc->EvalAddInPlace(ct31, ct38);
  auto ct46 = v24[0];
  const auto& ct47 = v25[0];
  cc->EvalAddInPlace(ct46, ct47);
  auto ct49 = v26[0];
  const auto& ct50 = v27[0];
  cc->EvalAddInPlace(ct49, ct50);
  cc->EvalAddInPlace(ct46, ct49);
  auto ct53 = v28[0];
  const auto& ct54 = v29[0];
  cc->EvalAddInPlace(ct53, ct54);
  auto ct56 = v30[0];
  const auto& ct57 = v31[0];
  cc->EvalAddInPlace(ct56, ct57);
  cc->EvalAddInPlace(ct53, ct56);
  cc->EvalAddInPlace(ct46, ct53);
  cc->EvalAddInPlace(ct31, ct46);
  std::vector<CiphertextT> v33(1);
  cc->EvalAddInPlace(ct, ct31);
  v33[0] = ct;
  return v33;
}
std::vector<CiphertextT> sum_rows__encrypt__arg0(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg1(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg2(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg3(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg4(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg5(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg6(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg7(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg8(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg9(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg10(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg11(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg12(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg13(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg14(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg15(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg16(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg17(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg18(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg19(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg20(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg21(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg22(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg23(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg24(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg25(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg26(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg27(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg28(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg29(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg30(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> sum_rows__encrypt__arg31(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 1024;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(1024, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 1024; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 1024 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 1024);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 1024; ++v12_i1) {
      v12[v12_i1 + 1024 * (v12_i0)] = v6[0 + v12_i1 * 1 + 1024 * (0 + v12_i0 * 1)];
    }
  }
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<int64_t> sum_rows__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  std::vector<int64_t> v1(1024, 0);
  [[maybe_unused]] int32_t v2 = 0;
  [[maybe_unused]] int32_t v3 = 1023;
  [[maybe_unused]] int32_t v4 = 1;
  [[maybe_unused]] int32_t v5 = 1024;
  [[maybe_unused]] size_t v6 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(1024);
  const auto& v7_cast = pt->GetPackedValue();
  std::vector<int64_t> v7(std::begin(v7_cast), std::end(v7_cast));
  std::vector<int64_t> v8 = v1;
  for (auto v9 = 0; v9 < 1024; v9 += 1) {
    int32_t v11 = v3 - v9;
    size_t v12 = static_cast<size_t>(v11);
    int64_t v13 = v7[v12 + 1024 * (0)];
    v8[v12] = v13;
  }
  return v8;
}
CryptoContextT sum_rows__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(0);
  params.SetPlaintextModulus(5308417);
  params.SetEvalAddCount(32);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  return cc;
}
CryptoContextT sum_rows__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  return cc;
}
