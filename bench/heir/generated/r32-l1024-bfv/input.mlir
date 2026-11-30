func.func @sum_rows(%r0: tensor<1024xi64> {secret.secret}, %r1: tensor<1024xi64> {secret.secret}, %r2: tensor<1024xi64> {secret.secret}, %r3: tensor<1024xi64> {secret.secret}, %r4: tensor<1024xi64> {secret.secret}, %r5: tensor<1024xi64> {secret.secret}, %r6: tensor<1024xi64> {secret.secret}, %r7: tensor<1024xi64> {secret.secret}, %r8: tensor<1024xi64> {secret.secret}, %r9: tensor<1024xi64> {secret.secret}, %r10: tensor<1024xi64> {secret.secret}, %r11: tensor<1024xi64> {secret.secret}, %r12: tensor<1024xi64> {secret.secret}, %r13: tensor<1024xi64> {secret.secret}, %r14: tensor<1024xi64> {secret.secret}, %r15: tensor<1024xi64> {secret.secret}, %r16: tensor<1024xi64> {secret.secret}, %r17: tensor<1024xi64> {secret.secret}, %r18: tensor<1024xi64> {secret.secret}, %r19: tensor<1024xi64> {secret.secret}, %r20: tensor<1024xi64> {secret.secret}, %r21: tensor<1024xi64> {secret.secret}, %r22: tensor<1024xi64> {secret.secret}, %r23: tensor<1024xi64> {secret.secret}, %r24: tensor<1024xi64> {secret.secret}, %r25: tensor<1024xi64> {secret.secret}, %r26: tensor<1024xi64> {secret.secret}, %r27: tensor<1024xi64> {secret.secret}, %r28: tensor<1024xi64> {secret.secret}, %r29: tensor<1024xi64> {secret.secret}, %r30: tensor<1024xi64> {secret.secret}, %r31: tensor<1024xi64> {secret.secret}) -> tensor<1024xi64> {
  %s1 = arith.addi %r0, %r1 : tensor<1024xi64>
  %s2 = arith.addi %s1, %r2 : tensor<1024xi64>
  %s3 = arith.addi %s2, %r3 : tensor<1024xi64>
  %s4 = arith.addi %s3, %r4 : tensor<1024xi64>
  %s5 = arith.addi %s4, %r5 : tensor<1024xi64>
  %s6 = arith.addi %s5, %r6 : tensor<1024xi64>
  %s7 = arith.addi %s6, %r7 : tensor<1024xi64>
  %s8 = arith.addi %s7, %r8 : tensor<1024xi64>
  %s9 = arith.addi %s8, %r9 : tensor<1024xi64>
  %s10 = arith.addi %s9, %r10 : tensor<1024xi64>
  %s11 = arith.addi %s10, %r11 : tensor<1024xi64>
  %s12 = arith.addi %s11, %r12 : tensor<1024xi64>
  %s13 = arith.addi %s12, %r13 : tensor<1024xi64>
  %s14 = arith.addi %s13, %r14 : tensor<1024xi64>
  %s15 = arith.addi %s14, %r15 : tensor<1024xi64>
  %s16 = arith.addi %s15, %r16 : tensor<1024xi64>
  %s17 = arith.addi %s16, %r17 : tensor<1024xi64>
  %s18 = arith.addi %s17, %r18 : tensor<1024xi64>
  %s19 = arith.addi %s18, %r19 : tensor<1024xi64>
  %s20 = arith.addi %s19, %r20 : tensor<1024xi64>
  %s21 = arith.addi %s20, %r21 : tensor<1024xi64>
  %s22 = arith.addi %s21, %r22 : tensor<1024xi64>
  %s23 = arith.addi %s22, %r23 : tensor<1024xi64>
  %s24 = arith.addi %s23, %r24 : tensor<1024xi64>
  %s25 = arith.addi %s24, %r25 : tensor<1024xi64>
  %s26 = arith.addi %s25, %r26 : tensor<1024xi64>
  %s27 = arith.addi %s26, %r27 : tensor<1024xi64>
  %s28 = arith.addi %s27, %r28 : tensor<1024xi64>
  %s29 = arith.addi %s28, %r29 : tensor<1024xi64>
  %s30 = arith.addi %s29, %r30 : tensor<1024xi64>
  %s31 = arith.addi %s30, %r31 : tensor<1024xi64>
  return %s31 : tensor<1024xi64>
}
