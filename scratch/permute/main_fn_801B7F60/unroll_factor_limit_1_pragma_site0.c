#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_801B7F60(void *arg0) {
    s32 temp_r0;
    s32 temp_r5_5;
    s32 temp_r0_11;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_7;
    s32 temp_r0_9;
    s32 temp_r10;
    u32 temp_r8_7;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r10_7;
    s32 temp_r10_8;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_10;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r5_10;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r0_10;
    s32 temp_r5_6;
    s32 temp_r5_8;
    s32 temp_r5_9;
    s32 temp_r8_10;
    s32 temp_r8_11;
    s32 temp_r8_12;
    s32 temp_r8_4;
    s32 temp_r8_6;
    s32 temp_r8_8;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_5;
    s32 temp_r9_6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r7;
    u32 temp_r0_6;
    u32 temp_r0_8;
    u32 temp_r5_11;
    u32 temp_r5_12;
    u32 temp_r5_4;
    u32 temp_r5_7;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r8_5;
    s32 temp_r10_2;
    u32 temp_r8_9;
    u32 temp_r9_3;
    u32 temp_r9_4;
    u32 temp_r9_7;
    u32 temp_r9_8;
    u8 *var_r7_4;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 *var_r6;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u8 *temp_r7;

    var_r7 = M2C_FIELD(arg0, s32 *, 0x24);
    var_r6 = M2C_FIELD(arg0, void **, 0x18);
    temp_r0 = var_r7 & 3;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_r0 == 2) {
        goto block_13;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if (temp_r0 >= 0) {
        goto block_10;
    }
    return;
block_5:
    if (temp_r0 >= 4) {
        goto block_20;
    }
    goto block_16;
block_7:
    var_ctr = 4;
loop_8:
    M2C_PREFETCH(var_r7 + temp_r3);
    temp_r4 = M2C_FIELD(var_r7, s32 *, 0);
    temp_r8 = M2C_FIELD(var_r7, u32 *, 4);
    temp_r5 = (temp_r8 >> 0x18U) | ((temp_r4 << 8));
    temp_r9 = (temp_r8 << 8) | (M2C_FIELD(var_r7, u8 *, 8) & ~0xFFFFFF00);
    temp_r10 = temp_r4 ^ temp_r5;
    temp_r7 = (unsigned char *) (var_r7 + temp_r3);
    temp_r0_2 = temp_r8 ^ temp_r9;
    M2C_FIELD(var_r6, s32 *, 0) = (s32) ((temp_r4 & temp_r5) + (temp_r10 & 0x01010101) + ((u32) (temp_r10 & 0xFEFEFEFE) >> 1U));
    M2C_FIELD(var_r6, s32 *, 4) = (s32) ((temp_r8 & temp_r9) + (temp_r0_2 & 0x01010101) + ((u32) (temp_r0_2 & 0xFEFEFEFE) >> 1U));
    M2C_PREFETCH(temp_r7 + temp_r3);
    temp_r4_2 = M2C_FIELD(temp_r7, s32 *, 0);
    temp_r8_2 = M2C_FIELD(temp_r7, u32 *, 4);
    temp_r5_2 = ((temp_r4_2 << 8) & ~0xFF) | (temp_r8_2 >> 0x18U);
    temp_r9_2 = (temp_r8_2 << 8) | (M2C_FIELD(temp_r7, u8 *, 8) & ~0xFFFFFF00);
    temp_r10_2 = temp_r4_2 ^ temp_r5_2;
    var_r7 = (s32) (temp_r7 + temp_r3);
    temp_r0_3 = temp_r8_2 ^ temp_r9_2;
    M2C_FIELD(var_r6, s32 *, 8) = (s32) ((temp_r4_2 & temp_r5_2) + (temp_r10_2 & 0x01010101) + ((u32) (temp_r10_2 & 0xFEFEFEFE) >> 1U));
    M2C_FIELD(var_r6, s32 *, 0xC) = (s32) ((temp_r8_2 & temp_r9_2) + (temp_r0_3 & 0x01010101) + ((u32) (temp_r0_3 & 0xFEFEFEFE) >> 1U));
    var_r6 += 0x10;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    return;
block_10:
    var_ctr_2 = 4;
    var_r7_2 = (unsigned char *) (var_r7 - 1);
loop_11:
    M2C_PREFETCH(var_r7_2 + temp_r3);
    temp_r8_3 = M2C_FIELD(var_r7_2, u32 *, 4);
    temp_r5_3 = M2C_FIELD(var_r7_2, s32 *, 0);
    temp_r4_3 = ((temp_r8_3 >> 0x18U) & ~0xFFFFFF00) | (temp_r5_3 << 8);
    temp_r5_4 = (temp_r8_3 & 0xFFFF0000) | (temp_r5_3);
  temp_r9_3 = (M2C_FIELD(var_r7_2, u16 *, 8) & ~0xFFFF0000) | (temp_r8_3 << 0x10);
     temp_r5_5 = (temp_r5_4 << 0x10) | (temp_r5_4 >> 0x10U);
    temp_r10_3 = temp_r4_3 ^ temp_r5_5;
    temp_r8_4 = ((temp_r8_3 << 8) & ~0xFF) | ((temp_r9_3 >> 8U) & 0xFF);
    temp_r0_4 = temp_r8_4 ^ temp_r9_3;
    M2C_FIELD(var_r6, s32 *, 0) = (s32) ((temp_r4_3 & temp_r5_5) + (temp_r10_3 & 0x01010101) + ((u32) (temp_r10_3 & 0xFEFEFEFE) >> 1U));
    temp_r7_2 = var_r7_2 + temp_r3;
    M2C_FIELD(var_r6, s32 *, 4) = (s32) ((temp_r8_4 & temp_r9_3) + (temp_r0_4 & 0x01010101) + ((u32) (temp_r0_4 & 0xFEFEFEFE) >> 1U));
    M2C_PREFETCH(temp_r7_2 + temp_r3);
    temp_r8_5 = M2C_FIELD(temp_r7_2, u32 *, 4);
    temp_r5_6 = M2C_FIELD(temp_r7_2, s32 *, 0);
    temp_r9_4 = (M2C_FIELD(temp_r7_2, u16 *, 8) & ~0xFFFF0000) | (temp_r8_5 << 0x10);
    var_r7_2 = temp_r7_2 + temp_r3;
    temp_r4_4 = ((temp_r8_5 >> 0x18U) & ~0xFFFFFF00) | (temp_r5_6 << 8);
    temp_r5_7 = (temp_r5_6 & ~0xFFFF0000) | (temp_r8_5 & 0xFFFF0000);
    temp_r5_8 = (temp_r5_7 << 0x10) | (temp_r5_7 >> 0x10U);
    temp_r10_4 = temp_r4_4 ^ temp_r5_8;
    temp_r8_6 = ((temp_r8_5 << 8) & ~0xFF) | ((temp_r9_4 >> 8U) & 0xFF);
    temp_r0_5 = temp_r8_6 ^ temp_r9_4;
    M2C_FIELD(var_r6, s32 *, 8) = (s32) ((temp_r4_4 & temp_r5_8) + (temp_r10_4 & 0x01010101) + ((u32) (temp_r10_4 & ~0x1010101) >> 1U));
    M2C_FIELD(var_r6, s32 *, 0xC) = (s32) ((temp_r8_6 & temp_r9_4) + (temp_r0_5 & 0x01010101) + ((u32) (temp_r0_5 & 0xFEFEFEFE) >> 1U));
    var_r6 += 0x10;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_11;
    }
    return;
block_13:
    var_ctr_3 = 4;
    var_r7_3 = (unsigned char *) (var_r7 - 2);
loop_14:
    M2C_PREFETCH(var_r7_3 + temp_r3);
    temp_r4_5 = M2C_FIELD(var_r7_3, s32 *, 0);
    temp_r8_7 = M2C_FIELD(var_r7_3, u32 *, 4);
    temp_r0_6 = M2C_FIELD(var_r7_3, u32 *, 8);
    temp_r5_9 = ((temp_r4_5 << 0x18) & ~0xFFFFFF) | (temp_r8_7 >> 8U);
    temp_r4_6 = ((temp_r4_5 << 0x10) & ~0xFFFF) | (temp_r8_7 >> 0x10U);
    temp_r10_5 = temp_r4_6 ^ temp_r5_9;
    temp_r9_5 = ((temp_r8_7 << 0x18) & ~0xFFFFFF) | (temp_r0_6 >> 8U);
    temp_r8_8 = ((temp_r8_7 << 0x10) & ~0xFFFF) | (temp_r0_6 >> 0x10U);
    temp_r7_3 = var_r7_3 + temp_r3;
    temp_r0_7 = temp_r8_8 ^ temp_r9_5;
    M2C_FIELD(var_r6, s32 *, 0) = (s32) ((temp_r4_6 & temp_r5_9) + (temp_r10_5 & 0x01010101) + ((u32) (temp_r10_5 & 0xFEFEFEFE) >> 1U));
    M2C_FIELD(var_r6, s32 *, 4) = (s32) ((temp_r8_8 & temp_r9_5) + (temp_r0_7 & 0x01010101) + ((u32) (temp_r0_7 & 0xFEFEFEFE) >> 1U));
    M2C_PREFETCH(temp_r7_3 + temp_r3);
    temp_r4_7 = M2C_FIELD(temp_r7_3, s32 *, 0);
    temp_r8_9 = M2C_FIELD(temp_r7_3, u32 *, 4);
    temp_r0_8 = M2C_FIELD(temp_r7_3, u32 *, 8);
    temp_r5_10 = ((temp_r4_7 << 0x18) & ~0xFFFFFF) | (temp_r8_9 >> 8U);
    temp_r4_8 = ((temp_r4_7 << 0x10) & ~0xFFFF) | (temp_r8_9 >> 0x10U);
    temp_r10_6 = temp_r4_8 ^ temp_r5_10;
    temp_r9_6 = ((temp_r8_9 << 0x18) & ~0xFFFFFF) | (temp_r0_8 >> 8U);
    temp_r8_10 = ((temp_r8_9 << 0x10) & ~0xFFFF) | (temp_r0_8 >> 0x10U);
    var_r7_3 = temp_r7_3 + temp_r3;
    temp_r0_9 = temp_r8_10 ^ temp_r9_6;
    M2C_FIELD(var_r6, s32 *, 8) = (s32) ((temp_r4_8 & temp_r5_10) + (temp_r10_6 & 0x01010101) + ((u32) (temp_r10_6 & 0xFEFEFEFE) >> 1U));
    M2C_FIELD(var_r6, s32 *, 0xC) = (s32) ((temp_r8_10 & temp_r9_6) + (temp_r0_9 & 0x01010101) + ((u32) (temp_r0_9 & 0xFEFEFEFE) >> 1U));
    var_r6 += 0x10;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_14;
    }
    return;
block_16:
    var_ctr_4 = 4;
    var_r7_4 = (unsigned char *) (var_r7 - 3);
loop_17:
    M2C_PREFETCH(var_r7_4 + temp_r3);
    temp_r5_11 = M2C_FIELD(var_r7_4, u32 *, 4);
    temp_r4_9 = (((s32)0) & ~0xFFFFFF) | (temp_r5_11 >> 8U);
    temp_r9_7 = M2C_FIELD(var_r7_4, u32 *, 8);
    temp_r10_7 = temp_r4_9 ^ temp_r5_11;
    temp_r8_11 = ((temp_r5_11 << 0x18) & ~0xFFFFFF) | (temp_r9_7 >> 8U);
    temp_r0_10 = temp_r8_11 ^ temp_r9_7;
    M2C_FIELD(var_r6, s32 *, 0) = (s32) ((temp_r4_9 & temp_r5_11) + (temp_r10_7 & 0x01010101) + ((u32) (temp_r10_7 & 0xFEFEFEFE) >> 1U));
    temp_r7_4 = var_r7_4 + temp_r3;
    M2C_FIELD(var_r6, s32 *, 4) = (s32) ((temp_r8_11 & temp_r9_7) + (temp_r0_10 & 0x01010101) + ((u32) (temp_r0_10 & 0xFEFEFEFE) >> 1U));
    M2C_PREFETCH(temp_r7_4 + temp_r3);
    temp_r5_12 = M2C_FIELD(temp_r7_4, u32 *, 4);
    temp_r4_10 = (((s32)0) & ~0xFFFFFF) | (temp_r5_12 >> 8U);
    temp_r9_8 = M2C_FIELD(temp_r7_4, u32 *, 8);
    temp_r10_8 = temp_r4_10 ^ temp_r5_12;
    temp_r8_12 = ((temp_r5_12 << 0x18) & ~0xFFFFFF) | (temp_r9_8 >> 8U);
    temp_r0_11 = temp_r8_12 ^ temp_r9_8;
    M2C_FIELD(var_r6, s32 *, 8) = (s32) ((temp_r4_10 & temp_r5_12) + (temp_r10_8 & 0x01010101) + ((u32) (temp_r10_8 & 0xFEFEFEFE) >> 1U));
    var_r7_4 = temp_r7_4 + temp_r3;
    M2C_FIELD(var_r6, s32 *, 0xC) = (s32) ((temp_r8_12 & temp_r9_8) + (temp_r0_11 & 0x01010101) + ((u32) (temp_r0_11 & 0xFEFEFEFE) >> 1U));
    var_r6 += 0x10;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_17;
    }
    return;
block_20:
    return;
}
