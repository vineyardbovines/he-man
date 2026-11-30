!cc = !openfhe.crypto_context
!ct = !openfhe.ciphertext
!params = !openfhe.cc_params
!pk = !openfhe.public_key
!pt = !openfhe.plaintext
!sk = !openfhe.private_key
#layout = #tensor_ext.layout<"{ [i0] -> [ct, slot] : ct = 0 and (-i0 + slot) mod 64 = 0 and 0 <= i0 <= 63 and 0 <= slot <= 63 }">
#original_type = #tensor_ext.original_type<originalType = tensor<64xi64>, layout = #layout>
module attributes {backend.openfhe, scheme.actual_slot_count = 4096 : i64, scheme.bgv, scheme.requested_slot_count = 64 : i64} {
  func.func @sum_rows(%cc: !cc, %arg0: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg1: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg2: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg3: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg4: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg5: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg6: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg7: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg8: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg9: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg10: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg11: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg12: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg13: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg14: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg15: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg16: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg17: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg18: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg19: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg20: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg21: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg22: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg23: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg24: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg25: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg26: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg27: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg28: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg29: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg30: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg31: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg32: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg33: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg34: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg35: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg36: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg37: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg38: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg39: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg40: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg41: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg42: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg43: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg44: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg45: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg46: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg47: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg48: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg49: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg50: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg51: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg52: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg53: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg54: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg55: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg56: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg57: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg58: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg59: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg60: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg61: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg62: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg63: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg64: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg65: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg66: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg67: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg68: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg69: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg70: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg71: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg72: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg73: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg74: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg75: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg76: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg77: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg78: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg79: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg80: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg81: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg82: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg83: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg84: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg85: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg86: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg87: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg88: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg89: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg90: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg91: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg92: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg93: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg94: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg95: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg96: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg97: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg98: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg99: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg100: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg101: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg102: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg103: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg104: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg105: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg106: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg107: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg108: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg109: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg110: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg111: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg112: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg113: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg114: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg115: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg116: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg117: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg118: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg119: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg120: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg121: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg122: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg123: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg124: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg125: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg126: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg127: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}) -> (tensor<1x!ct> {tensor_ext.original_type = #original_type}) attributes {heir.interface = {func_name = "sum_rows", input_types = [tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>, tensor<64xi64>], result_types = [tensor<64xi64>], roles = ["entry", "server.evaluate"]}} {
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
    %ct_60 = openfhe.add_inplace %cc, %ct_28, %ct_59 : (!cc, !ct, !ct) -> !ct
    %extracted_61 = tensor.extract %arg32[%c0] : tensor<1x!ct>
    %extracted_62 = tensor.extract %arg33[%c0] : tensor<1x!ct>
    %ct_63 = openfhe.add_inplace %cc, %extracted_61, %extracted_62 : (!cc, !ct, !ct) -> !ct
    %extracted_64 = tensor.extract %arg34[%c0] : tensor<1x!ct>
    %extracted_65 = tensor.extract %arg35[%c0] : tensor<1x!ct>
    %ct_66 = openfhe.add_inplace %cc, %extracted_64, %extracted_65 : (!cc, !ct, !ct) -> !ct
    %ct_67 = openfhe.add_inplace %cc, %ct_63, %ct_66 : (!cc, !ct, !ct) -> !ct
    %extracted_68 = tensor.extract %arg36[%c0] : tensor<1x!ct>
    %extracted_69 = tensor.extract %arg37[%c0] : tensor<1x!ct>
    %ct_70 = openfhe.add_inplace %cc, %extracted_68, %extracted_69 : (!cc, !ct, !ct) -> !ct
    %extracted_71 = tensor.extract %arg38[%c0] : tensor<1x!ct>
    %extracted_72 = tensor.extract %arg39[%c0] : tensor<1x!ct>
    %ct_73 = openfhe.add_inplace %cc, %extracted_71, %extracted_72 : (!cc, !ct, !ct) -> !ct
    %ct_74 = openfhe.add_inplace %cc, %ct_70, %ct_73 : (!cc, !ct, !ct) -> !ct
    %ct_75 = openfhe.add_inplace %cc, %ct_67, %ct_74 : (!cc, !ct, !ct) -> !ct
    %extracted_76 = tensor.extract %arg40[%c0] : tensor<1x!ct>
    %extracted_77 = tensor.extract %arg41[%c0] : tensor<1x!ct>
    %ct_78 = openfhe.add_inplace %cc, %extracted_76, %extracted_77 : (!cc, !ct, !ct) -> !ct
    %extracted_79 = tensor.extract %arg42[%c0] : tensor<1x!ct>
    %extracted_80 = tensor.extract %arg43[%c0] : tensor<1x!ct>
    %ct_81 = openfhe.add_inplace %cc, %extracted_79, %extracted_80 : (!cc, !ct, !ct) -> !ct
    %ct_82 = openfhe.add_inplace %cc, %ct_78, %ct_81 : (!cc, !ct, !ct) -> !ct
    %extracted_83 = tensor.extract %arg44[%c0] : tensor<1x!ct>
    %extracted_84 = tensor.extract %arg45[%c0] : tensor<1x!ct>
    %ct_85 = openfhe.add_inplace %cc, %extracted_83, %extracted_84 : (!cc, !ct, !ct) -> !ct
    %extracted_86 = tensor.extract %arg46[%c0] : tensor<1x!ct>
    %extracted_87 = tensor.extract %arg47[%c0] : tensor<1x!ct>
    %ct_88 = openfhe.add_inplace %cc, %extracted_86, %extracted_87 : (!cc, !ct, !ct) -> !ct
    %ct_89 = openfhe.add_inplace %cc, %ct_85, %ct_88 : (!cc, !ct, !ct) -> !ct
    %ct_90 = openfhe.add_inplace %cc, %ct_82, %ct_89 : (!cc, !ct, !ct) -> !ct
    %ct_91 = openfhe.add_inplace %cc, %ct_75, %ct_90 : (!cc, !ct, !ct) -> !ct
    %extracted_92 = tensor.extract %arg48[%c0] : tensor<1x!ct>
    %extracted_93 = tensor.extract %arg49[%c0] : tensor<1x!ct>
    %ct_94 = openfhe.add_inplace %cc, %extracted_92, %extracted_93 : (!cc, !ct, !ct) -> !ct
    %extracted_95 = tensor.extract %arg50[%c0] : tensor<1x!ct>
    %extracted_96 = tensor.extract %arg51[%c0] : tensor<1x!ct>
    %ct_97 = openfhe.add_inplace %cc, %extracted_95, %extracted_96 : (!cc, !ct, !ct) -> !ct
    %ct_98 = openfhe.add_inplace %cc, %ct_94, %ct_97 : (!cc, !ct, !ct) -> !ct
    %extracted_99 = tensor.extract %arg52[%c0] : tensor<1x!ct>
    %extracted_100 = tensor.extract %arg53[%c0] : tensor<1x!ct>
    %ct_101 = openfhe.add_inplace %cc, %extracted_99, %extracted_100 : (!cc, !ct, !ct) -> !ct
    %extracted_102 = tensor.extract %arg54[%c0] : tensor<1x!ct>
    %extracted_103 = tensor.extract %arg55[%c0] : tensor<1x!ct>
    %ct_104 = openfhe.add_inplace %cc, %extracted_102, %extracted_103 : (!cc, !ct, !ct) -> !ct
    %ct_105 = openfhe.add_inplace %cc, %ct_101, %ct_104 : (!cc, !ct, !ct) -> !ct
    %ct_106 = openfhe.add_inplace %cc, %ct_98, %ct_105 : (!cc, !ct, !ct) -> !ct
    %extracted_107 = tensor.extract %arg56[%c0] : tensor<1x!ct>
    %extracted_108 = tensor.extract %arg57[%c0] : tensor<1x!ct>
    %ct_109 = openfhe.add_inplace %cc, %extracted_107, %extracted_108 : (!cc, !ct, !ct) -> !ct
    %extracted_110 = tensor.extract %arg58[%c0] : tensor<1x!ct>
    %extracted_111 = tensor.extract %arg59[%c0] : tensor<1x!ct>
    %ct_112 = openfhe.add_inplace %cc, %extracted_110, %extracted_111 : (!cc, !ct, !ct) -> !ct
    %ct_113 = openfhe.add_inplace %cc, %ct_109, %ct_112 : (!cc, !ct, !ct) -> !ct
    %extracted_114 = tensor.extract %arg60[%c0] : tensor<1x!ct>
    %extracted_115 = tensor.extract %arg61[%c0] : tensor<1x!ct>
    %ct_116 = openfhe.add_inplace %cc, %extracted_114, %extracted_115 : (!cc, !ct, !ct) -> !ct
    %extracted_117 = tensor.extract %arg62[%c0] : tensor<1x!ct>
    %extracted_118 = tensor.extract %arg63[%c0] : tensor<1x!ct>
    %ct_119 = openfhe.add_inplace %cc, %extracted_117, %extracted_118 : (!cc, !ct, !ct) -> !ct
    %ct_120 = openfhe.add_inplace %cc, %ct_116, %ct_119 : (!cc, !ct, !ct) -> !ct
    %ct_121 = openfhe.add_inplace %cc, %ct_113, %ct_120 : (!cc, !ct, !ct) -> !ct
    %ct_122 = openfhe.add_inplace %cc, %ct_106, %ct_121 : (!cc, !ct, !ct) -> !ct
    %ct_123 = openfhe.add_inplace %cc, %ct_91, %ct_122 : (!cc, !ct, !ct) -> !ct
    %ct_124 = openfhe.add_inplace %cc, %ct_60, %ct_123 : (!cc, !ct, !ct) -> !ct
    %extracted_125 = tensor.extract %arg64[%c0] : tensor<1x!ct>
    %extracted_126 = tensor.extract %arg65[%c0] : tensor<1x!ct>
    %ct_127 = openfhe.add_inplace %cc, %extracted_125, %extracted_126 : (!cc, !ct, !ct) -> !ct
    %extracted_128 = tensor.extract %arg66[%c0] : tensor<1x!ct>
    %extracted_129 = tensor.extract %arg67[%c0] : tensor<1x!ct>
    %ct_130 = openfhe.add_inplace %cc, %extracted_128, %extracted_129 : (!cc, !ct, !ct) -> !ct
    %ct_131 = openfhe.add_inplace %cc, %ct_127, %ct_130 : (!cc, !ct, !ct) -> !ct
    %extracted_132 = tensor.extract %arg68[%c0] : tensor<1x!ct>
    %extracted_133 = tensor.extract %arg69[%c0] : tensor<1x!ct>
    %ct_134 = openfhe.add_inplace %cc, %extracted_132, %extracted_133 : (!cc, !ct, !ct) -> !ct
    %extracted_135 = tensor.extract %arg70[%c0] : tensor<1x!ct>
    %extracted_136 = tensor.extract %arg71[%c0] : tensor<1x!ct>
    %ct_137 = openfhe.add_inplace %cc, %extracted_135, %extracted_136 : (!cc, !ct, !ct) -> !ct
    %ct_138 = openfhe.add_inplace %cc, %ct_134, %ct_137 : (!cc, !ct, !ct) -> !ct
    %ct_139 = openfhe.add_inplace %cc, %ct_131, %ct_138 : (!cc, !ct, !ct) -> !ct
    %extracted_140 = tensor.extract %arg72[%c0] : tensor<1x!ct>
    %extracted_141 = tensor.extract %arg73[%c0] : tensor<1x!ct>
    %ct_142 = openfhe.add_inplace %cc, %extracted_140, %extracted_141 : (!cc, !ct, !ct) -> !ct
    %extracted_143 = tensor.extract %arg74[%c0] : tensor<1x!ct>
    %extracted_144 = tensor.extract %arg75[%c0] : tensor<1x!ct>
    %ct_145 = openfhe.add_inplace %cc, %extracted_143, %extracted_144 : (!cc, !ct, !ct) -> !ct
    %ct_146 = openfhe.add_inplace %cc, %ct_142, %ct_145 : (!cc, !ct, !ct) -> !ct
    %extracted_147 = tensor.extract %arg76[%c0] : tensor<1x!ct>
    %extracted_148 = tensor.extract %arg77[%c0] : tensor<1x!ct>
    %ct_149 = openfhe.add_inplace %cc, %extracted_147, %extracted_148 : (!cc, !ct, !ct) -> !ct
    %extracted_150 = tensor.extract %arg78[%c0] : tensor<1x!ct>
    %extracted_151 = tensor.extract %arg79[%c0] : tensor<1x!ct>
    %ct_152 = openfhe.add_inplace %cc, %extracted_150, %extracted_151 : (!cc, !ct, !ct) -> !ct
    %ct_153 = openfhe.add_inplace %cc, %ct_149, %ct_152 : (!cc, !ct, !ct) -> !ct
    %ct_154 = openfhe.add_inplace %cc, %ct_146, %ct_153 : (!cc, !ct, !ct) -> !ct
    %ct_155 = openfhe.add_inplace %cc, %ct_139, %ct_154 : (!cc, !ct, !ct) -> !ct
    %extracted_156 = tensor.extract %arg80[%c0] : tensor<1x!ct>
    %extracted_157 = tensor.extract %arg81[%c0] : tensor<1x!ct>
    %ct_158 = openfhe.add_inplace %cc, %extracted_156, %extracted_157 : (!cc, !ct, !ct) -> !ct
    %extracted_159 = tensor.extract %arg82[%c0] : tensor<1x!ct>
    %extracted_160 = tensor.extract %arg83[%c0] : tensor<1x!ct>
    %ct_161 = openfhe.add_inplace %cc, %extracted_159, %extracted_160 : (!cc, !ct, !ct) -> !ct
    %ct_162 = openfhe.add_inplace %cc, %ct_158, %ct_161 : (!cc, !ct, !ct) -> !ct
    %extracted_163 = tensor.extract %arg84[%c0] : tensor<1x!ct>
    %extracted_164 = tensor.extract %arg85[%c0] : tensor<1x!ct>
    %ct_165 = openfhe.add_inplace %cc, %extracted_163, %extracted_164 : (!cc, !ct, !ct) -> !ct
    %extracted_166 = tensor.extract %arg86[%c0] : tensor<1x!ct>
    %extracted_167 = tensor.extract %arg87[%c0] : tensor<1x!ct>
    %ct_168 = openfhe.add_inplace %cc, %extracted_166, %extracted_167 : (!cc, !ct, !ct) -> !ct
    %ct_169 = openfhe.add_inplace %cc, %ct_165, %ct_168 : (!cc, !ct, !ct) -> !ct
    %ct_170 = openfhe.add_inplace %cc, %ct_162, %ct_169 : (!cc, !ct, !ct) -> !ct
    %extracted_171 = tensor.extract %arg88[%c0] : tensor<1x!ct>
    %extracted_172 = tensor.extract %arg89[%c0] : tensor<1x!ct>
    %ct_173 = openfhe.add_inplace %cc, %extracted_171, %extracted_172 : (!cc, !ct, !ct) -> !ct
    %extracted_174 = tensor.extract %arg90[%c0] : tensor<1x!ct>
    %extracted_175 = tensor.extract %arg91[%c0] : tensor<1x!ct>
    %ct_176 = openfhe.add_inplace %cc, %extracted_174, %extracted_175 : (!cc, !ct, !ct) -> !ct
    %ct_177 = openfhe.add_inplace %cc, %ct_173, %ct_176 : (!cc, !ct, !ct) -> !ct
    %extracted_178 = tensor.extract %arg92[%c0] : tensor<1x!ct>
    %extracted_179 = tensor.extract %arg93[%c0] : tensor<1x!ct>
    %ct_180 = openfhe.add_inplace %cc, %extracted_178, %extracted_179 : (!cc, !ct, !ct) -> !ct
    %extracted_181 = tensor.extract %arg94[%c0] : tensor<1x!ct>
    %extracted_182 = tensor.extract %arg95[%c0] : tensor<1x!ct>
    %ct_183 = openfhe.add_inplace %cc, %extracted_181, %extracted_182 : (!cc, !ct, !ct) -> !ct
    %ct_184 = openfhe.add_inplace %cc, %ct_180, %ct_183 : (!cc, !ct, !ct) -> !ct
    %ct_185 = openfhe.add_inplace %cc, %ct_177, %ct_184 : (!cc, !ct, !ct) -> !ct
    %ct_186 = openfhe.add_inplace %cc, %ct_170, %ct_185 : (!cc, !ct, !ct) -> !ct
    %ct_187 = openfhe.add_inplace %cc, %ct_155, %ct_186 : (!cc, !ct, !ct) -> !ct
    %extracted_188 = tensor.extract %arg96[%c0] : tensor<1x!ct>
    %extracted_189 = tensor.extract %arg97[%c0] : tensor<1x!ct>
    %ct_190 = openfhe.add_inplace %cc, %extracted_188, %extracted_189 : (!cc, !ct, !ct) -> !ct
    %extracted_191 = tensor.extract %arg98[%c0] : tensor<1x!ct>
    %extracted_192 = tensor.extract %arg99[%c0] : tensor<1x!ct>
    %ct_193 = openfhe.add_inplace %cc, %extracted_191, %extracted_192 : (!cc, !ct, !ct) -> !ct
    %ct_194 = openfhe.add_inplace %cc, %ct_190, %ct_193 : (!cc, !ct, !ct) -> !ct
    %extracted_195 = tensor.extract %arg100[%c0] : tensor<1x!ct>
    %extracted_196 = tensor.extract %arg101[%c0] : tensor<1x!ct>
    %ct_197 = openfhe.add_inplace %cc, %extracted_195, %extracted_196 : (!cc, !ct, !ct) -> !ct
    %extracted_198 = tensor.extract %arg102[%c0] : tensor<1x!ct>
    %extracted_199 = tensor.extract %arg103[%c0] : tensor<1x!ct>
    %ct_200 = openfhe.add_inplace %cc, %extracted_198, %extracted_199 : (!cc, !ct, !ct) -> !ct
    %ct_201 = openfhe.add_inplace %cc, %ct_197, %ct_200 : (!cc, !ct, !ct) -> !ct
    %ct_202 = openfhe.add_inplace %cc, %ct_194, %ct_201 : (!cc, !ct, !ct) -> !ct
    %extracted_203 = tensor.extract %arg104[%c0] : tensor<1x!ct>
    %extracted_204 = tensor.extract %arg105[%c0] : tensor<1x!ct>
    %ct_205 = openfhe.add_inplace %cc, %extracted_203, %extracted_204 : (!cc, !ct, !ct) -> !ct
    %extracted_206 = tensor.extract %arg106[%c0] : tensor<1x!ct>
    %extracted_207 = tensor.extract %arg107[%c0] : tensor<1x!ct>
    %ct_208 = openfhe.add_inplace %cc, %extracted_206, %extracted_207 : (!cc, !ct, !ct) -> !ct
    %ct_209 = openfhe.add_inplace %cc, %ct_205, %ct_208 : (!cc, !ct, !ct) -> !ct
    %extracted_210 = tensor.extract %arg108[%c0] : tensor<1x!ct>
    %extracted_211 = tensor.extract %arg109[%c0] : tensor<1x!ct>
    %ct_212 = openfhe.add_inplace %cc, %extracted_210, %extracted_211 : (!cc, !ct, !ct) -> !ct
    %extracted_213 = tensor.extract %arg110[%c0] : tensor<1x!ct>
    %extracted_214 = tensor.extract %arg111[%c0] : tensor<1x!ct>
    %ct_215 = openfhe.add_inplace %cc, %extracted_213, %extracted_214 : (!cc, !ct, !ct) -> !ct
    %ct_216 = openfhe.add_inplace %cc, %ct_212, %ct_215 : (!cc, !ct, !ct) -> !ct
    %ct_217 = openfhe.add_inplace %cc, %ct_209, %ct_216 : (!cc, !ct, !ct) -> !ct
    %ct_218 = openfhe.add_inplace %cc, %ct_202, %ct_217 : (!cc, !ct, !ct) -> !ct
    %extracted_219 = tensor.extract %arg112[%c0] : tensor<1x!ct>
    %extracted_220 = tensor.extract %arg113[%c0] : tensor<1x!ct>
    %ct_221 = openfhe.add_inplace %cc, %extracted_219, %extracted_220 : (!cc, !ct, !ct) -> !ct
    %extracted_222 = tensor.extract %arg114[%c0] : tensor<1x!ct>
    %extracted_223 = tensor.extract %arg115[%c0] : tensor<1x!ct>
    %ct_224 = openfhe.add_inplace %cc, %extracted_222, %extracted_223 : (!cc, !ct, !ct) -> !ct
    %ct_225 = openfhe.add_inplace %cc, %ct_221, %ct_224 : (!cc, !ct, !ct) -> !ct
    %extracted_226 = tensor.extract %arg116[%c0] : tensor<1x!ct>
    %extracted_227 = tensor.extract %arg117[%c0] : tensor<1x!ct>
    %ct_228 = openfhe.add_inplace %cc, %extracted_226, %extracted_227 : (!cc, !ct, !ct) -> !ct
    %extracted_229 = tensor.extract %arg118[%c0] : tensor<1x!ct>
    %extracted_230 = tensor.extract %arg119[%c0] : tensor<1x!ct>
    %ct_231 = openfhe.add_inplace %cc, %extracted_229, %extracted_230 : (!cc, !ct, !ct) -> !ct
    %ct_232 = openfhe.add_inplace %cc, %ct_228, %ct_231 : (!cc, !ct, !ct) -> !ct
    %ct_233 = openfhe.add_inplace %cc, %ct_225, %ct_232 : (!cc, !ct, !ct) -> !ct
    %extracted_234 = tensor.extract %arg120[%c0] : tensor<1x!ct>
    %extracted_235 = tensor.extract %arg121[%c0] : tensor<1x!ct>
    %ct_236 = openfhe.add_inplace %cc, %extracted_234, %extracted_235 : (!cc, !ct, !ct) -> !ct
    %extracted_237 = tensor.extract %arg122[%c0] : tensor<1x!ct>
    %extracted_238 = tensor.extract %arg123[%c0] : tensor<1x!ct>
    %ct_239 = openfhe.add_inplace %cc, %extracted_237, %extracted_238 : (!cc, !ct, !ct) -> !ct
    %ct_240 = openfhe.add_inplace %cc, %ct_236, %ct_239 : (!cc, !ct, !ct) -> !ct
    %extracted_241 = tensor.extract %arg124[%c0] : tensor<1x!ct>
    %extracted_242 = tensor.extract %arg125[%c0] : tensor<1x!ct>
    %ct_243 = openfhe.add_inplace %cc, %extracted_241, %extracted_242 : (!cc, !ct, !ct) -> !ct
    %extracted_244 = tensor.extract %arg126[%c0] : tensor<1x!ct>
    %extracted_245 = tensor.extract %arg127[%c0] : tensor<1x!ct>
    %ct_246 = openfhe.add_inplace %cc, %extracted_244, %extracted_245 : (!cc, !ct, !ct) -> !ct
    %ct_247 = openfhe.add_inplace %cc, %ct_243, %ct_246 : (!cc, !ct, !ct) -> !ct
    %ct_248 = openfhe.add_inplace %cc, %ct_240, %ct_247 : (!cc, !ct, !ct) -> !ct
    %ct_249 = openfhe.add_inplace %cc, %ct_233, %ct_248 : (!cc, !ct, !ct) -> !ct
    %ct_250 = openfhe.add_inplace %cc, %ct_218, %ct_249 : (!cc, !ct, !ct) -> !ct
    %ct_251 = openfhe.add_inplace %cc, %ct_187, %ct_250 : (!cc, !ct, !ct) -> !ct
    %0 = tensor.empty() : tensor<1x!ct>
    %ct_252 = openfhe.add_inplace %cc, %ct_124, %ct_251 : (!cc, !ct, !ct) -> !ct
    %inserted = tensor.insert %ct_252 into %0[%c0] : tensor<1x!ct>
    return %inserted : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg0(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 0 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg1(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 1 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg2(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 2 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg3(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 3 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg4(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 4 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg5(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 5 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg6(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 6 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg7(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 7 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg8(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 8 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg9(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 9 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg10(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 10 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg11(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 11 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg12(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 12 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg13(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 13 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg14(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 14 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg15(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 15 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg16(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 16 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg17(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 17 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg18(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 18 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg19(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 19 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg20(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 20 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg21(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 21 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg22(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 22 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg23(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 23 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg24(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 24 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg25(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 25 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg26(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 26 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg27(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 27 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg28(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 28 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg29(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 29 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg30(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 30 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg31(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 31 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg32(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 32 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg33(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 33 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg34(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 34 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg35(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 35 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg36(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 36 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg37(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 37 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg38(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 38 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg39(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 39 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg40(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 40 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg41(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 41 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg42(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 42 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg43(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 43 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg44(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 44 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg45(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 45 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg46(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 46 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg47(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 47 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg48(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 48 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg49(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 49 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg50(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 50 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg51(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 51 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg52(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 52 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg53(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 53 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg54(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 54 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg55(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 55 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg56(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 56 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg57(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 57 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg58(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 58 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg59(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 59 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg60(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 60 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg61(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 61 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg62(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 62 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg63(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 63 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg64(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 64 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg65(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 65 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg66(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 66 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg67(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 67 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg68(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 68 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg69(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 69 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg70(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 70 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg71(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 71 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg72(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 72 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg73(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 73 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg74(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 74 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg75(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 75 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg76(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 76 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg77(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 77 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg78(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 78 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg79(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 79 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg80(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 80 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg81(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 81 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg82(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 82 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg83(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 83 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg84(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 84 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg85(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 85 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg86(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 86 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg87(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 87 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg88(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 88 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg89(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 89 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg90(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 90 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg91(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 91 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg92(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 92 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg93(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 93 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg94(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 94 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg95(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 95 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg96(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 96 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg97(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 97 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg98(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 98 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg99(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 99 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg100(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 100 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg101(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 101 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg102(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 102 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg103(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 103 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg104(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 104 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg105(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 105 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg106(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 106 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg107(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 107 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg108(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 108 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg109(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 109 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg110(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 110 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg111(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 111 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg112(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 112 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg113(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 113 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg114(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 114 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg115(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 115 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg116(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 116 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg117(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 117 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg118(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 118 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg119(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 119 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg120(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 120 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg121(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 121 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg122(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 122 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg123(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 123 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg124(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 124 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg125(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 125 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg126(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 126 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__encrypt__arg127(%cc: !cc, %arg0: tensor<64xi64>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "sum_rows", index = 127 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0> : tensor<1x64xi64>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xi64>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%1] : tensor<64xi64>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xi64>
      scf.yield %inserted : tensor<1x64xi64>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xi64> to tensor<64xi64>
    %pt = openfhe.make_packed_plaintext %cc, %extracted_slice : (!cc, tensor<64xi64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @sum_rows__decrypt__result0(%cc: !cc, %arg0: tensor<1x!ct>, %sk: !sk) -> tensor<64xi64> attributes {heir.interface = {func_name = "sum_rows", index = 0 : i64, roles = ["client.decrypt"]}} {
    %cst = arith.constant dense<0> : tensor<64xi64>
    %c0_i32 = arith.constant 0 : i32
    %c63_i32 = arith.constant 63 : i32
    %c1_i32 = arith.constant 1 : i32
    %c64_i32 = arith.constant 64 : i32
    %c0 = arith.constant 0 : index
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %pt = openfhe.decrypt %cc, %extracted, %sk : (!cc, !ct, !sk) -> !pt
    %0 = openfhe.decode %pt : !pt -> tensor<1x64xi64>
    %1 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<64xi64>)  : i32 {
      %2 = arith.subi %c63_i32, %arg1 : i32
      %3 = arith.index_cast %2 : i32 to index
      %extracted_0 = tensor.extract %0[%c0, %3] : tensor<1x64xi64>
      %inserted = tensor.insert %extracted_0 into %arg2[%3] : tensor<64xi64>
      scf.yield %inserted : tensor<64xi64>
    }
    return %1 : tensor<64xi64>
  }
  func.func @sum_rows__generate_crypto_context() -> !cc {
    %params = openfhe.gen_params  <mulDepth = 0, plainMod = 17367041, evalAddCount = 128> : () -> !params
    %cc = openfhe.gen_context %params <supportFHE = false> : (!params) -> !cc
    return %cc : !cc
  }
  func.func @sum_rows__configure_crypto_context(%cc: !cc, %sk: !sk) -> !cc {
    return %cc : !cc
  }
}

