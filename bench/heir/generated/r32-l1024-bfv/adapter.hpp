#pragma once
#include "sum_rows.h"
#include <array>
namespace heir_adapter {
constexpr unsigned rows = 32, lanes = 1024;
constexpr uint64_t plaintext_modulus = 5308417ULL;
using Row = std::vector<CiphertextT>;
using Matrix = std::vector<Row>;
using Encrypt = Row(*)(CryptoContextT, std::vector<int64_t>, PublicKeyT);
inline const std::array<Encrypt, rows> encryptors = {
sum_rows__encrypt__arg0,
sum_rows__encrypt__arg1,
sum_rows__encrypt__arg2,
sum_rows__encrypt__arg3,
sum_rows__encrypt__arg4,
sum_rows__encrypt__arg5,
sum_rows__encrypt__arg6,
sum_rows__encrypt__arg7,
sum_rows__encrypt__arg8,
sum_rows__encrypt__arg9,
sum_rows__encrypt__arg10,
sum_rows__encrypt__arg11,
sum_rows__encrypt__arg12,
sum_rows__encrypt__arg13,
sum_rows__encrypt__arg14,
sum_rows__encrypt__arg15,
sum_rows__encrypt__arg16,
sum_rows__encrypt__arg17,
sum_rows__encrypt__arg18,
sum_rows__encrypt__arg19,
sum_rows__encrypt__arg20,
sum_rows__encrypt__arg21,
sum_rows__encrypt__arg22,
sum_rows__encrypt__arg23,
sum_rows__encrypt__arg24,
sum_rows__encrypt__arg25,
sum_rows__encrypt__arg26,
sum_rows__encrypt__arg27,
sum_rows__encrypt__arg28,
sum_rows__encrypt__arg29,
sum_rows__encrypt__arg30,
sum_rows__encrypt__arg31
};
inline Row evaluate(CryptoContextT cc, Matrix& values) {
  return sum_rows(cc, values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7], values[8], values[9], values[10], values[11], values[12], values[13], values[14], values[15], values[16], values[17], values[18], values[19], values[20], values[21], values[22], values[23], values[24], values[25], values[26], values[27], values[28], values[29], values[30], values[31]);
}
inline std::vector<int64_t> decrypt(CryptoContextT cc, Row value, PrivateKeyT sk) {
  return sum_rows__decrypt__result0(cc, value, sk);
}
}
