!cc = !openfhe.crypto_context
!ct = !openfhe.ciphertext
!params = !openfhe.cc_params
!pk = !openfhe.public_key
!pt = !openfhe.plaintext
!sk = !openfhe.private_key
#layout = #tensor_ext.layout<"{ [i0] -> [ct, slot] : ct = 0 and (-i0 + slot) mod 1024 = 0 and 0 <= i0 <= 1023 and 0 <= slot <= 1023 }">
#original_type = #tensor_ext.original_type<originalType = tensor<1024xi64>, layout = #layout>
module attributes {backend.openfhe, scheme.actual_slot_count = 8192 : i64, scheme.bfv, scheme.requested_slot_count = 1024 : i64} {
  func.func @sum_rows(%cc: !cc, %arg0: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg1: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg2: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg3: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg4: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg5: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg6: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg7: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg8: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg9: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg10: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg11: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg12: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg13: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg14: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg15: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg16: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg17: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg18: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg19: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg20: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg21: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg22: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg23: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg24: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg25: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg26: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg27: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg28: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg29: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg30: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}, %arg31: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1024>}, tensor_ext.original_type = #original_type}) -> (tensor<1x!ct> {tensor_ext.original_type = #original_type}) attributes {heir.interface = {func_name = "sum_rows", input_types = [tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>, tensor<1024xi64>], result_types = [tensor<1024xi64>], roles = ["entry", "server.evaluate"]}} {
    %c0 = arith.constant 0 : index
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %extracted_0 = tensor.extract %arg1[%c0] : tensor<1x!ct>
    %ct = openfhe.add_inplace %cc, %extracted, %extracted_0 : (!cc, !ct, !ct) -> !ct
    %extracted_1 = tensor.extract %arg2[%c0] : tensor<1x!ct>
    %extracted_2 = tensor.extract %arg3[%c0] : tensor<1x!ct>
    %ct_3 = openfhe.add_inplace %cc, %extracted_1, %extracted_2 : (!cc, !ct, !ct) -> !ct
    %ct_4 = openfhe.add_inplace %cc, %ct, %ct_3 : (!cc, !ct, !ct) -> !ct
    %extracted_5 = tensor.extract %arg4[%c0] : tensor<1x!ct>
    %extracted_6 = tensor.extract %arg5[%c0] : tensor<1x!ct>
    %ct_7 = openfhe.add_inplace %cc, %extracted_5, %extracted_6 : (!cc, !ct, !ct) -> !ct
    %extracted_8 = tensor.extract %arg6[%c0] : tensor<1x!ct>
    %extracted_9 = tensor.extract %arg7[%c0] : tensor<1x!ct>
    %ct_10 = openfhe.add_inplace %cc, %extracted_8, %extracted_9 : (!cc, !ct, !ct) -> !ct
    %ct_11 = openfhe.add_inplace %cc, %ct_7, %ct_10 : (!cc, !ct, !ct) -> !ct
    %ct_12 = openfhe.add_inplace %cc, %ct_4, %ct_11 : (!cc, !ct, !ct) -> !ct
    %extracted_13 = tensor.extract %arg8[%c0] : tensor<1x!ct>
    %extracted_14 = tensor.extract %arg9[%c0] : tensor<1x!ct>
    %ct_15 = openfhe.add_inplace %cc, %extracted_13, %extracted_14 : (!cc, !ct, !ct) -> !ct
    %extracted_16 = tensor.extract %arg10[%c0] : tensor<1x!ct>
    %extracted_17 = tensor.extract %arg11[%c0] : tensor<1x!ct>
    %ct_18 = openfhe.add_inplace %cc, %extracted_16, %extracted_17 : (!cc, !ct, !ct) -> !ct
    %ct_19 = openfhe.add_inplace %cc, %ct_15, %ct_18 : (!cc, !ct, !ct) -> !ct
    %extracted_20 = tensor.extract %arg12[%c0] : tensor<1x!ct>
    %extracted_21 = tensor.extract %arg13[%c0] : tensor<1x!ct>
    %ct_22 = openfhe.add_inplace %cc, %extracted_20, %extracted_21 : (!cc, !ct, !ct) -> !ct
    %extracted_23 = tensor.extract %arg14[%c0] : tensor<1x!ct>
    %extracted_24 = tensor.extract %arg15[%c0] : tensor<1x!ct>
    %ct_25 = openfhe.add_inplace %cc, %extracted_23, %extracted_24 : (!cc, !ct, !ct) -> !ct
    %ct_26 = openfhe.add_inplace %cc, %ct_22, %ct_25 : (!cc, !ct, !ct) -> !ct
    %ct_27 = openfhe.add_inplace %cc, %ct_19, %ct_26 : (!cc, !ct, !ct) -> !ct
    %ct_28 = openfhe.add_inplace %cc, %ct_12, %ct_27 : (!cc, !ct, !ct) -> !ct
    %extracted_29 = tensor.extract %arg16[%c0] : tensor<1x!ct>
    %extracted_30 = tensor.extract %arg17[%c0] : tensor<1x!ct>
    %ct_31 = openfhe.add_inplace %cc, %extracted_29, %extracted_30 : (!cc, !ct, !ct) -> !ct
    %extracted_32 = tensor.extract %arg18[%c0] : tensor<1x!ct>
    %extracted_33 = tensor.extract %arg19[%c0] : tensor<1x!ct>
    %ct_34 = openfhe.add_inplace %cc, %extracted_32, %extracted_33 : (!cc, !ct, !ct) -> !ct
    %ct_35 = openfhe.add_inplace %cc, %ct_31, %ct_34 : (!cc, !ct, !ct) -> !ct
    %extracted_36 = tensor.extract %arg20[%c0] : tensor<1x!ct>
    %extracted_37 = tensor.extract %arg21[%c0] : tensor<1x!ct>
    %ct_38 = openfhe.add_inplace %cc, %extracted_36, %extracted_37 : (!cc, !ct, !ct) -> !ct
    %extracted_39 = tensor.extract %arg22[%c0] : tensor<1x!ct>
    %extracted_40 = tensor.extract %arg23[%c0] : tensor<1x!ct>
    %ct_41 = openfhe.add_inplace %cc, %extracted_39, %extracted_40 : (!cc, !ct, !ct) -> !ct
    %ct_42 = openfhe.add_inplace %cc, %ct_38, %ct_41 : (!cc, !ct, !ct) -> !ct
    %ct_43 = openfhe.add_inplace %cc, %ct_35, %ct_42 : (!cc, !ct, !ct) -> !ct
    %extracted_44 = tensor.extract %arg24[%c0] : tensor<1x!ct>
    %extracted_45 = tensor.extract %arg25[%c0] : tensor<1x!ct>
    %ct_46 = openfhe.add_inplace %cc, %extracted_44, %extracted_45 : (!cc, !ct, !ct) -> !ct
    %extracted_47 = tensor.extract %arg26[%c0] : tensor<1x!ct>
    %extracted_48 = tensor.extract %arg27[%c0] : tensor<1x!ct>
    %ct_49 = openfhe.add_inplace %cc, %extracted_47, %extracted_48 : (!cc, !ct, !ct) -> !ct
    %ct_50 = openfhe.add_inplace %cc, %ct_46, %ct_49 : (!cc, !ct, !ct) -> !ct
    %extracted_51 = tensor.extract %arg28[%c0] : tensor<1x!ct>
    %extracted_52 = tensor.extract %arg29[%c0] : tensor<1x!ct>
    %ct_53 = openfhe.add_inplace %cc, %extracted_51, %extracted_52 : (!cc, !ct, !ct) -> !ct
    %extracted_54 = tensor.extract %arg30[%c0] : tensor<1x!ct>
    %extracted_55 = tensor.extract %arg31[%c0] : tensor<1x!ct>
    %ct_56 = openfhe.add_inplace %cc, %extracted_54, %extracted_55 : (!cc, !ct, !ct) -> !ct
    %ct_57 = openfhe.add_inplace %cc, %ct_53, %ct_56 : (!cc, !ct, !ct) -> !ct
    %ct_58 = openfhe.add_inplace %cc, %ct_50, %ct_57 : (!cc, !ct, !ct) -> !ct
    %ct_59 = openfhe.add_inplace %cc, %ct_43, %ct_58 : (!cc, !ct, !ct) -> !ct
    %0 = tensor.empty() : tensor<1x!ct>
    %ct_60 = openfhe.add_inplace %cc, %ct_28, %ct_59 : (!cc, !ct, !ct) -> !ct
    %inserted = tensor.insert %ct_60 into %0[%c0] : tensor<1x!ct>
    return %inserted : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg0(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 0 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg1(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 1 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg2(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 2 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg3(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 3 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg4(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 4 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg5(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 5 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg6(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 6 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg7(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 7 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg8(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 8 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg9(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 9 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg10(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 10 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg11(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 11 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg12(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 12 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg13(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 13 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg14(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 14 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg15(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 15 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg16(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 16 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg17(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 17 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg18(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 18 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg19(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 19 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg20(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 20 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg21(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 21 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg22(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 22 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg23(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 23 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg24(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 24 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg25(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 25 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg26(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 26 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg27(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 27 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg28(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 28 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg29(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 29 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg30(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 30 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg31(%cc: !cc, %arg0: tensor<1024xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 31 : i64, roles = ["client.encrypt"]}} {
    %c1024_i32 = arith.constant 1024 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x1024xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x1024xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<1024xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x1024xi64>
      scf.yield %inserted : tensor<1x1024xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 1024] [1, 1] : tensor<1x1024xi64> to tensor<1024xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<1024xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__decrypt__result0(%cc: !cc, %arg0: tensor<1x!ct>, %sk: !sk) -> tensor<1024xi64> attributes {heir.interface = {func_name = "sum_rows", index = 0 : i64, roles = ["client.decrypt"]}} {
    %cst = arith.constant dense<0> : tensor<1024xi64>
    %c0_i32 = arith.constant 0 : i32
    %c1023_i32 = arith.constant 1023 : i32
    %c1_i32 = arith.constant 1 : i32
    %c1024_i32 = arith.constant 1024 : i32
    %c0 = arith.constant 0 : index
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %pt = openfhe.decrypt %cc, %extracted, %sk : (!cc, !ct, !sk) -> !pt
    %0 = openfhe.decode %pt : !pt -> tensor<1x1024xi64>
    %1 = scf.for %arg1 = %c0_i32 to %c1024_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1024xi64>)  : i32 {
      %2 = arith.subi %c1023_i32, %arg1 : i32
      %3 = arith.index_cast %2 : i32 to index
      %extracted_0 = tensor.extract %0[%c0, %3] : tensor<1x1024xi64>
      %inserted = tensor.insert %extracted_0 into %arg2[%3] : tensor<1024xi64>
      scf.yield %inserted : tensor<1024xi64>
    }
    return %1 : tensor<1024xi64>
  }
  func.func @sum_rows__generate_crypto_context() -> !cc {
    %params = openfhe.gen_params  <mulDepth = 0, plainMod = 5308417, evalAddCount = 32> : () -> !params
    %cc = openfhe.gen_context %params <supportFHE = false> : (!params) -> !cc
    return %cc : !cc
  }
  func.func @sum_rows__configure_crypto_context(%cc: !cc, %sk: !sk) -> !cc {
    return %cc : !cc
  }
}

