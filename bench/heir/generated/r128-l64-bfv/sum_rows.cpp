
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

std::vector<CiphertextT> sum_rows(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3, std::vector<CiphertextT> v4, std::vector<CiphertextT> v5, std::vector<CiphertextT> v6, std::vector<CiphertextT> v7, std::vector<CiphertextT> v8, std::vector<CiphertextT> v9, std::vector<CiphertextT> v10, std::vector<CiphertextT> v11, std::vector<CiphertextT> v12, std::vector<CiphertextT> v13, std::vector<CiphertextT> v14, std::vector<CiphertextT> v15, std::vector<CiphertextT> v16, std::vector<CiphertextT> v17, std::vector<CiphertextT> v18, std::vector<CiphertextT> v19, std::vector<CiphertextT> v20, std::vector<CiphertextT> v21, std::vector<CiphertextT> v22, std::vector<CiphertextT> v23, std::vector<CiphertextT> v24, std::vector<CiphertextT> v25, std::vector<CiphertextT> v26, std::vector<CiphertextT> v27, std::vector<CiphertextT> v28, std::vector<CiphertextT> v29, std::vector<CiphertextT> v30, std::vector<CiphertextT> v31, std::vector<CiphertextT> v32, std::vector<CiphertextT> v33, std::vector<CiphertextT> v34, std::vector<CiphertextT> v35, std::vector<CiphertextT> v36, std::vector<CiphertextT> v37, std::vector<CiphertextT> v38, std::vector<CiphertextT> v39, std::vector<CiphertextT> v40, std::vector<CiphertextT> v41, std::vector<CiphertextT> v42, std::vector<CiphertextT> v43, std::vector<CiphertextT> v44, std::vector<CiphertextT> v45, std::vector<CiphertextT> v46, std::vector<CiphertextT> v47, std::vector<CiphertextT> v48, std::vector<CiphertextT> v49, std::vector<CiphertextT> v50, std::vector<CiphertextT> v51, std::vector<CiphertextT> v52, std::vector<CiphertextT> v53, std::vector<CiphertextT> v54, std::vector<CiphertextT> v55, std::vector<CiphertextT> v56, std::vector<CiphertextT> v57, std::vector<CiphertextT> v58, std::vector<CiphertextT> v59, std::vector<CiphertextT> v60, std::vector<CiphertextT> v61, std::vector<CiphertextT> v62, std::vector<CiphertextT> v63, std::vector<CiphertextT> v64, std::vector<CiphertextT> v65, std::vector<CiphertextT> v66, std::vector<CiphertextT> v67, std::vector<CiphertextT> v68, std::vector<CiphertextT> v69, std::vector<CiphertextT> v70, std::vector<CiphertextT> v71, std::vector<CiphertextT> v72, std::vector<CiphertextT> v73, std::vector<CiphertextT> v74, std::vector<CiphertextT> v75, std::vector<CiphertextT> v76, std::vector<CiphertextT> v77, std::vector<CiphertextT> v78, std::vector<CiphertextT> v79, std::vector<CiphertextT> v80, std::vector<CiphertextT> v81, std::vector<CiphertextT> v82, std::vector<CiphertextT> v83, std::vector<CiphertextT> v84, std::vector<CiphertextT> v85, std::vector<CiphertextT> v86, std::vector<CiphertextT> v87, std::vector<CiphertextT> v88, std::vector<CiphertextT> v89, std::vector<CiphertextT> v90, std::vector<CiphertextT> v91, std::vector<CiphertextT> v92, std::vector<CiphertextT> v93, std::vector<CiphertextT> v94, std::vector<CiphertextT> v95, std::vector<CiphertextT> v96, std::vector<CiphertextT> v97, std::vector<CiphertextT> v98, std::vector<CiphertextT> v99, std::vector<CiphertextT> v100, std::vector<CiphertextT> v101, std::vector<CiphertextT> v102, std::vector<CiphertextT> v103, std::vector<CiphertextT> v104, std::vector<CiphertextT> v105, std::vector<CiphertextT> v106, std::vector<CiphertextT> v107, std::vector<CiphertextT> v108, std::vector<CiphertextT> v109, std::vector<CiphertextT> v110, std::vector<CiphertextT> v111, std::vector<CiphertextT> v112, std::vector<CiphertextT> v113, std::vector<CiphertextT> v114, std::vector<CiphertextT> v115, std::vector<CiphertextT> v116, std::vector<CiphertextT> v117, std::vector<CiphertextT> v118, std::vector<CiphertextT> v119, std::vector<CiphertextT> v120, std::vector<CiphertextT> v121, std::vector<CiphertextT> v122, std::vector<CiphertextT> v123, std::vector<CiphertextT> v124, std::vector<CiphertextT> v125, std::vector<CiphertextT> v126, std::vector<CiphertextT> v127) {
  [[maybe_unused]] size_t v128 = 0;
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
  cc->EvalAddInPlace(ct, ct31);
  auto ct63 = v32[0];
  const auto& ct64 = v33[0];
  cc->EvalAddInPlace(ct63, ct64);
  auto ct66 = v34[0];
  const auto& ct67 = v35[0];
  cc->EvalAddInPlace(ct66, ct67);
  cc->EvalAddInPlace(ct63, ct66);
  auto ct70 = v36[0];
  const auto& ct71 = v37[0];
  cc->EvalAddInPlace(ct70, ct71);
  auto ct73 = v38[0];
  const auto& ct74 = v39[0];
  cc->EvalAddInPlace(ct73, ct74);
  cc->EvalAddInPlace(ct70, ct73);
  cc->EvalAddInPlace(ct63, ct70);
  auto ct78 = v40[0];
  const auto& ct79 = v41[0];
  cc->EvalAddInPlace(ct78, ct79);
  auto ct81 = v42[0];
  const auto& ct82 = v43[0];
  cc->EvalAddInPlace(ct81, ct82);
  cc->EvalAddInPlace(ct78, ct81);
  auto ct85 = v44[0];
  const auto& ct86 = v45[0];
  cc->EvalAddInPlace(ct85, ct86);
  auto ct88 = v46[0];
  const auto& ct89 = v47[0];
  cc->EvalAddInPlace(ct88, ct89);
  cc->EvalAddInPlace(ct85, ct88);
  cc->EvalAddInPlace(ct78, ct85);
  cc->EvalAddInPlace(ct63, ct78);
  auto ct94 = v48[0];
  const auto& ct95 = v49[0];
  cc->EvalAddInPlace(ct94, ct95);
  auto ct97 = v50[0];
  const auto& ct98 = v51[0];
  cc->EvalAddInPlace(ct97, ct98);
  cc->EvalAddInPlace(ct94, ct97);
  auto ct101 = v52[0];
  const auto& ct102 = v53[0];
  cc->EvalAddInPlace(ct101, ct102);
  auto ct104 = v54[0];
  const auto& ct105 = v55[0];
  cc->EvalAddInPlace(ct104, ct105);
  cc->EvalAddInPlace(ct101, ct104);
  cc->EvalAddInPlace(ct94, ct101);
  auto ct109 = v56[0];
  const auto& ct110 = v57[0];
  cc->EvalAddInPlace(ct109, ct110);
  auto ct112 = v58[0];
  const auto& ct113 = v59[0];
  cc->EvalAddInPlace(ct112, ct113);
  cc->EvalAddInPlace(ct109, ct112);
  auto ct116 = v60[0];
  const auto& ct117 = v61[0];
  cc->EvalAddInPlace(ct116, ct117);
  auto ct119 = v62[0];
  const auto& ct120 = v63[0];
  cc->EvalAddInPlace(ct119, ct120);
  cc->EvalAddInPlace(ct116, ct119);
  cc->EvalAddInPlace(ct109, ct116);
  cc->EvalAddInPlace(ct94, ct109);
  cc->EvalAddInPlace(ct63, ct94);
  cc->EvalAddInPlace(ct, ct63);
  auto ct127 = v64[0];
  const auto& ct128 = v65[0];
  cc->EvalAddInPlace(ct127, ct128);
  auto ct130 = v66[0];
  const auto& ct131 = v67[0];
  cc->EvalAddInPlace(ct130, ct131);
  cc->EvalAddInPlace(ct127, ct130);
  auto ct134 = v68[0];
  const auto& ct135 = v69[0];
  cc->EvalAddInPlace(ct134, ct135);
  auto ct137 = v70[0];
  const auto& ct138 = v71[0];
  cc->EvalAddInPlace(ct137, ct138);
  cc->EvalAddInPlace(ct134, ct137);
  cc->EvalAddInPlace(ct127, ct134);
  auto ct142 = v72[0];
  const auto& ct143 = v73[0];
  cc->EvalAddInPlace(ct142, ct143);
  auto ct145 = v74[0];
  const auto& ct146 = v75[0];
  cc->EvalAddInPlace(ct145, ct146);
  cc->EvalAddInPlace(ct142, ct145);
  auto ct149 = v76[0];
  const auto& ct150 = v77[0];
  cc->EvalAddInPlace(ct149, ct150);
  auto ct152 = v78[0];
  const auto& ct153 = v79[0];
  cc->EvalAddInPlace(ct152, ct153);
  cc->EvalAddInPlace(ct149, ct152);
  cc->EvalAddInPlace(ct142, ct149);
  cc->EvalAddInPlace(ct127, ct142);
  auto ct158 = v80[0];
  const auto& ct159 = v81[0];
  cc->EvalAddInPlace(ct158, ct159);
  auto ct161 = v82[0];
  const auto& ct162 = v83[0];
  cc->EvalAddInPlace(ct161, ct162);
  cc->EvalAddInPlace(ct158, ct161);
  auto ct165 = v84[0];
  const auto& ct166 = v85[0];
  cc->EvalAddInPlace(ct165, ct166);
  auto ct168 = v86[0];
  const auto& ct169 = v87[0];
  cc->EvalAddInPlace(ct168, ct169);
  cc->EvalAddInPlace(ct165, ct168);
  cc->EvalAddInPlace(ct158, ct165);
  auto ct173 = v88[0];
  const auto& ct174 = v89[0];
  cc->EvalAddInPlace(ct173, ct174);
  auto ct176 = v90[0];
  const auto& ct177 = v91[0];
  cc->EvalAddInPlace(ct176, ct177);
  cc->EvalAddInPlace(ct173, ct176);
  auto ct180 = v92[0];
  const auto& ct181 = v93[0];
  cc->EvalAddInPlace(ct180, ct181);
  auto ct183 = v94[0];
  const auto& ct184 = v95[0];
  cc->EvalAddInPlace(ct183, ct184);
  cc->EvalAddInPlace(ct180, ct183);
  cc->EvalAddInPlace(ct173, ct180);
  cc->EvalAddInPlace(ct158, ct173);
  cc->EvalAddInPlace(ct127, ct158);
  auto ct190 = v96[0];
  const auto& ct191 = v97[0];
  cc->EvalAddInPlace(ct190, ct191);
  auto ct193 = v98[0];
  const auto& ct194 = v99[0];
  cc->EvalAddInPlace(ct193, ct194);
  cc->EvalAddInPlace(ct190, ct193);
  auto ct197 = v100[0];
  const auto& ct198 = v101[0];
  cc->EvalAddInPlace(ct197, ct198);
  auto ct200 = v102[0];
  const auto& ct201 = v103[0];
  cc->EvalAddInPlace(ct200, ct201);
  cc->EvalAddInPlace(ct197, ct200);
  cc->EvalAddInPlace(ct190, ct197);
  auto ct205 = v104[0];
  const auto& ct206 = v105[0];
  cc->EvalAddInPlace(ct205, ct206);
  auto ct208 = v106[0];
  const auto& ct209 = v107[0];
  cc->EvalAddInPlace(ct208, ct209);
  cc->EvalAddInPlace(ct205, ct208);
  auto ct212 = v108[0];
  const auto& ct213 = v109[0];
  cc->EvalAddInPlace(ct212, ct213);
  auto ct215 = v110[0];
  const auto& ct216 = v111[0];
  cc->EvalAddInPlace(ct215, ct216);
  cc->EvalAddInPlace(ct212, ct215);
  cc->EvalAddInPlace(ct205, ct212);
  cc->EvalAddInPlace(ct190, ct205);
  auto ct221 = v112[0];
  const auto& ct222 = v113[0];
  cc->EvalAddInPlace(ct221, ct222);
  auto ct224 = v114[0];
  const auto& ct225 = v115[0];
  cc->EvalAddInPlace(ct224, ct225);
  cc->EvalAddInPlace(ct221, ct224);
  auto ct228 = v116[0];
  const auto& ct229 = v117[0];
  cc->EvalAddInPlace(ct228, ct229);
  auto ct231 = v118[0];
  const auto& ct232 = v119[0];
  cc->EvalAddInPlace(ct231, ct232);
  cc->EvalAddInPlace(ct228, ct231);
  cc->EvalAddInPlace(ct221, ct228);
  auto ct236 = v120[0];
  const auto& ct237 = v121[0];
  cc->EvalAddInPlace(ct236, ct237);
  auto ct239 = v122[0];
  const auto& ct240 = v123[0];
  cc->EvalAddInPlace(ct239, ct240);
  cc->EvalAddInPlace(ct236, ct239);
  auto ct243 = v124[0];
  const auto& ct244 = v125[0];
  cc->EvalAddInPlace(ct243, ct244);
  auto ct246 = v126[0];
  const auto& ct247 = v127[0];
  cc->EvalAddInPlace(ct246, ct247);
  cc->EvalAddInPlace(ct243, ct246);
  cc->EvalAddInPlace(ct236, ct243);
  cc->EvalAddInPlace(ct221, ct236);
  cc->EvalAddInPlace(ct190, ct221);
  cc->EvalAddInPlace(ct127, ct190);
  std::vector<CiphertextT> v129(1);
  cc->EvalAddInPlace(ct, ct127);
  v129[0] = ct;
  return v129;
}
std::vector<CiphertextT> sum_rows__encrypt__arg0(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg32(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg33(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg34(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg35(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg36(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg37(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg38(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg39(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg40(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg41(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg42(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg43(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg44(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg45(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg46(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg47(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg48(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg49(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg50(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg51(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg52(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg53(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg54(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg55(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg56(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg57(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg58(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg59(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg60(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg61(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg62(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg63(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg64(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg65(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg66(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg67(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg68(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg69(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg70(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg71(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg72(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg73(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg74(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg75(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg76(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg77(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg78(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg79(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg80(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg81(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg82(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg83(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg84(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg85(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg86(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg87(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg88(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg89(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg90(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg91(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg92(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg93(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg94(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg95(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg96(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg97(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg98(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg99(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg100(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg101(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg102(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg103(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg104(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg105(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg106(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg107(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg108(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg109(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg110(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg111(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg112(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg113(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg114(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg115(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg116(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg117(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg118(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg119(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg120(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg121(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg122(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg123(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg124(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg125(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg126(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
std::vector<CiphertextT> sum_rows__encrypt__arg127(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<int64_t> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<int64_t> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    int64_t v10 = v0[v9];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<int64_t> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  std::vector<int64_t> v1(64, 0);
  [[maybe_unused]] int32_t v2 = 0;
  [[maybe_unused]] int32_t v3 = 63;
  [[maybe_unused]] int32_t v4 = 1;
  [[maybe_unused]] int32_t v5 = 64;
  [[maybe_unused]] size_t v6 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(64);
  const auto& v7_cast = pt->GetPackedValue();
  std::vector<int64_t> v7(std::begin(v7_cast), std::end(v7_cast));
  std::vector<int64_t> v8 = v1;
  for (auto v9 = 0; v9 < 64; v9 += 1) {
    int32_t v11 = v3 - v9;
    size_t v12 = static_cast<size_t>(v11);
    int64_t v13 = v7[v12 + 64 * (0)];
    v8[v12] = v13;
  }
  return v8;
}
CryptoContextT sum_rows__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(0);
  params.SetPlaintextModulus(17367041);
  params.SetEvalAddCount(128);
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
