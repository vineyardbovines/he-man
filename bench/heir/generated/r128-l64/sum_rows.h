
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
using CCParamsT = CCParams<CryptoContextBGVRNS>;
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

std::vector<CiphertextT> sum_rows(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3, std::vector<CiphertextT> v4, std::vector<CiphertextT> v5, std::vector<CiphertextT> v6, std::vector<CiphertextT> v7, std::vector<CiphertextT> v8, std::vector<CiphertextT> v9, std::vector<CiphertextT> v10, std::vector<CiphertextT> v11, std::vector<CiphertextT> v12, std::vector<CiphertextT> v13, std::vector<CiphertextT> v14, std::vector<CiphertextT> v15, std::vector<CiphertextT> v16, std::vector<CiphertextT> v17, std::vector<CiphertextT> v18, std::vector<CiphertextT> v19, std::vector<CiphertextT> v20, std::vector<CiphertextT> v21, std::vector<CiphertextT> v22, std::vector<CiphertextT> v23, std::vector<CiphertextT> v24, std::vector<CiphertextT> v25, std::vector<CiphertextT> v26, std::vector<CiphertextT> v27, std::vector<CiphertextT> v28, std::vector<CiphertextT> v29, std::vector<CiphertextT> v30, std::vector<CiphertextT> v31, std::vector<CiphertextT> v32, std::vector<CiphertextT> v33, std::vector<CiphertextT> v34, std::vector<CiphertextT> v35, std::vector<CiphertextT> v36, std::vector<CiphertextT> v37, std::vector<CiphertextT> v38, std::vector<CiphertextT> v39, std::vector<CiphertextT> v40, std::vector<CiphertextT> v41, std::vector<CiphertextT> v42, std::vector<CiphertextT> v43, std::vector<CiphertextT> v44, std::vector<CiphertextT> v45, std::vector<CiphertextT> v46, std::vector<CiphertextT> v47, std::vector<CiphertextT> v48, std::vector<CiphertextT> v49, std::vector<CiphertextT> v50, std::vector<CiphertextT> v51, std::vector<CiphertextT> v52, std::vector<CiphertextT> v53, std::vector<CiphertextT> v54, std::vector<CiphertextT> v55, std::vector<CiphertextT> v56, std::vector<CiphertextT> v57, std::vector<CiphertextT> v58, std::vector<CiphertextT> v59, std::vector<CiphertextT> v60, std::vector<CiphertextT> v61, std::vector<CiphertextT> v62, std::vector<CiphertextT> v63, std::vector<CiphertextT> v64, std::vector<CiphertextT> v65, std::vector<CiphertextT> v66, std::vector<CiphertextT> v67, std::vector<CiphertextT> v68, std::vector<CiphertextT> v69, std::vector<CiphertextT> v70, std::vector<CiphertextT> v71, std::vector<CiphertextT> v72, std::vector<CiphertextT> v73, std::vector<CiphertextT> v74, std::vector<CiphertextT> v75, std::vector<CiphertextT> v76, std::vector<CiphertextT> v77, std::vector<CiphertextT> v78, std::vector<CiphertextT> v79, std::vector<CiphertextT> v80, std::vector<CiphertextT> v81, std::vector<CiphertextT> v82, std::vector<CiphertextT> v83, std::vector<CiphertextT> v84, std::vector<CiphertextT> v85, std::vector<CiphertextT> v86, std::vector<CiphertextT> v87, std::vector<CiphertextT> v88, std::vector<CiphertextT> v89, std::vector<CiphertextT> v90, std::vector<CiphertextT> v91, std::vector<CiphertextT> v92, std::vector<CiphertextT> v93, std::vector<CiphertextT> v94, std::vector<CiphertextT> v95, std::vector<CiphertextT> v96, std::vector<CiphertextT> v97, std::vector<CiphertextT> v98, std::vector<CiphertextT> v99, std::vector<CiphertextT> v100, std::vector<CiphertextT> v101, std::vector<CiphertextT> v102, std::vector<CiphertextT> v103, std::vector<CiphertextT> v104, std::vector<CiphertextT> v105, std::vector<CiphertextT> v106, std::vector<CiphertextT> v107, std::vector<CiphertextT> v108, std::vector<CiphertextT> v109, std::vector<CiphertextT> v110, std::vector<CiphertextT> v111, std::vector<CiphertextT> v112, std::vector<CiphertextT> v113, std::vector<CiphertextT> v114, std::vector<CiphertextT> v115, std::vector<CiphertextT> v116, std::vector<CiphertextT> v117, std::vector<CiphertextT> v118, std::vector<CiphertextT> v119, std::vector<CiphertextT> v120, std::vector<CiphertextT> v121, std::vector<CiphertextT> v122, std::vector<CiphertextT> v123, std::vector<CiphertextT> v124, std::vector<CiphertextT> v125, std::vector<CiphertextT> v126, std::vector<CiphertextT> v127);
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
std::vector<CiphertextT> sum_rows__encrypt__arg32(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg33(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg34(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg35(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg36(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg37(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg38(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg39(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg40(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg41(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg42(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg43(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg44(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg45(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg46(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg47(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg48(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg49(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg50(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg51(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg52(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg53(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg54(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg55(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg56(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg57(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg58(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg59(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg60(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg61(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg62(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg63(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg64(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg65(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg66(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg67(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg68(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg69(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg70(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg71(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg72(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg73(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg74(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg75(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg76(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg77(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg78(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg79(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg80(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg81(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg82(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg83(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg84(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg85(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg86(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg87(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg88(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg89(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg90(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg91(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg92(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg93(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg94(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg95(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg96(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg97(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg98(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg99(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg100(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg101(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg102(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg103(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg104(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg105(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg106(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg107(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg108(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg109(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg110(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg111(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg112(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg113(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg114(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg115(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg116(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg117(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg118(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg119(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg120(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg121(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg122(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg123(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg124(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg125(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg126(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<CiphertextT> sum_rows__encrypt__arg127(CryptoContextT cc, std::vector<int64_t> v0, PublicKeyT pk);
std::vector<int64_t> sum_rows__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk);
CryptoContextT sum_rows__generate_crypto_context();
CryptoContextT sum_rows__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk);
