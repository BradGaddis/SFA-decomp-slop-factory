#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801BD788(u32 arg0) {
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r11_3;
    s32 temp_r11_4;
    s32 temp_r11_5;
    s32 temp_r11_6;
    s32 temp_r11_7;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r12_3;
    s32 temp_r12_4;
    s32 temp_r17;
    s32 temp_r17_2;
    s32 temp_r17_3;
    s32 temp_r8_8;
    s32 temp_r17_5;
    s32 temp_r18;
    s32 temp_r18_2;
    s32 temp_r18_3;
    s32 temp_r18_4;
    s32 temp_r18_5;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r21_3;
    s32 temp_r21_4;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r22_3;
    s32 temp_r22_4;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r25;
    s32 var_r9_2;
    s32 temp_r26_3;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r28_3;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r30_3;
    s32 temp_r31;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_4;
    s32 temp_r8_6;
    s32 temp_r17_4;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r10;
    s32 var_r3;
    s32 var_r5;
    s32 var_r9;
    s32 temp_r25_2;
    s32 var_r9_3;
    u32 temp_r23_2;
    u32 temp_r23_3;
    u32 temp_r23_4;
    u32 temp_r24_2;
    u32 temp_r24_3;
    u32 temp_r24_4;
    u32 temp_r25_3;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r27_3;
    u32 temp_r28;
    u32 temp_r28_2;
    u32 temp_r29_4;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r31_2;
    u32 temp_r31_3;
    u32 temp_r8_3;
    u32 temp_r8_5;
    u32 temp_r8_7;
    u32 temp_r8_9;
    u8 *var_r4;
    u8 *var_r5_2;
    u8 *var_r5_3;
    u8 *var_r5_4;
    u8 *var_r6;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 *var_r6_4;

    var_r6 = M2C_FIELD(arg0, void **, 0x28);
    var_r5 = M2C_FIELD(arg0, s32 *, 0x24);
    var_r4 = M2C_FIELD(arg0, void **, 0x18);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_PREFETCH(var_r6);
    var_r3 = var_r5 & 3;
    if (var_r3 == 2) {
        goto block_17;
    }
    if (var_r3 >= 2) {
        goto block_5;
    }
    if (var_r3 == 0) {
        goto block_7;
    }
    if (var_r3 >= 0) {
        goto block_12;
    }
    return (u32) var_r3;
block_5:
    if (var_r3 >= 4) {
        goto block_26;
    }
    goto block_22;
block_7:
    var_r10 = 0;
    var_ctr = 0x10;
loop_8:
    M2C_PREFETCH(var_r6 + temp_r0);
    temp_r17 = M2C_FIELD(var_r5, s32 *, 0);
    temp_r18 = M2C_FIELD(var_r6, s32 *, 0);
    temp_r11 = M2C_FIELD(var_r5, s32 *, 4);
    temp_r9 = temp_r17 ^ temp_r18;
    temp_r12 = M2C_FIELD(var_r6, s32 *, 4);
    temp_r21 = M2C_FIELD(var_r5, s32 *, 8);
    temp_r29 = temp_r11 ^ temp_r12;
    temp_r22 = M2C_FIELD(var_r6, s32 *, 8);
    temp_r23 = M2C_FIELD(var_r5, s32 *, 0xC);
    temp_r24 = M2C_FIELD(var_r6, s32 *, 0xC);
    temp_r8 = temp_r21 ^ temp_r22;
    temp_r9_2 = temp_r23 ^ temp_r24;
    M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r17 & temp_r18) + (((u32) (temp_r9 & 0xFEFEFEFE) >> 1U) + (temp_r9 & 0x01010101)));
    M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r11 & temp_r12) + (((u32) (temp_r29 & 0xFEFEFEFE) >> 1U) + (temp_r29 & 0x01010101)));
    M2C_FIELD(var_r4, s32 *, 0x40) = (s32) ((temp_r21 & temp_r22) + (((u32) (temp_r8 & 0xFEFEFEFE) >> 1U) + (temp_r8 & 0x01010101)));
    temp_r9_3 = temp_r23 & temp_r24;
    temp_r8_2 = ((u32) (temp_r9_2 & 0xFEFEFEFE) >> 1U) + (temp_r9_2 & 0x01010101);
    var_r5 += temp_r0;
    var_r6 += temp_r0;
    M2C_FIELD(var_r4, s32 *, 0x44) = (s32) (temp_r9_3 + temp_r8_2);
    var_r4 += 8;
    if (var_r10 != 7) {
        goto block_10;
    }
    var_r4 += 0x40;
block_10:
    var_r10 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    return 0xFEFEFEFEU;
block_12:
    var_r9 = 0;
    var_ctr_2 = 0x10;
    var_r5_2 = (unsigned char *) (var_r5 - 1);
    var_r6_2 = var_r6 - 1;
loop_13:
    M2C_PREFETCH(var_r6_2 + temp_r0);
    temp_r8_3 = M2C_FIELD(var_r5_2, u32 *, 4);
    temp_r30 = M2C_FIELD(var_r6_2, u32 *, 4);
    temp_r28 = M2C_FIELD(var_r5_2, u32 *, 8);
    temp_r26 = M2C_FIELD(var_r6_2, u32 *, 8);
    temp_r10 = ((temp_r8_3 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(var_r5_2, s32 *, 0) << 8);
    temp_r11_2 = ((temp_r30 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(var_r6_2, s32 *, 0) << 8);
    temp_r24_2 = M2C_FIELD(var_r5_2, u32 *, 0xC);
    temp_r31 = temp_r10 ^ temp_r11_2;
    temp_r23_2 = M2C_FIELD(var_r6_2, u32 *, 0xC);
    temp_r29_2 = ((temp_r26 >> 0x18U) & ~0xFFFFFF00) | (temp_r30 << 8);
    temp_r12_2 = ((temp_r28 >> 0x18U) & ~0xFFFFFF00) | (temp_r8_3 << 8);
    temp_r27 = ((temp_r24_2 >> 0x18U) & ~0xFFFFFF00) | (temp_r28 << 8);
    temp_r18_2 = temp_r12_2 ^ temp_r29_2;
    temp_r25 = ((temp_r23_2 >> 0x18U) & ~0xFFFFFF00) | (temp_r26 << 8);
    temp_r8_4 = temp_r27 ^ temp_r25;
    temp_r22_2 = (M2C_FIELD(var_r5_2, u8 *, 0x10) & ~0xFFFFFF00) | (temp_r24_2 << 8);
    temp_r21_2 = (M2C_FIELD(var_r6_2, u8 *, 0x10) & ~0xFFFFFF00) | (temp_r23_2 << 8);
    M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r10 & temp_r11_2) + (((u32) (temp_r31 & 0xFEFEFEFE) >> 1U) + (temp_r31 & 0x01010101)));
    temp_r18_3 = temp_r22_2 ^ temp_r21_2;
    M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r12_2 & temp_r29_2) + (((u32) (temp_r18_2 & 0xFEFEFEFE) >> 1U) + (temp_r18_2 & 0x01010101)));
    temp_r8_5 = (u32) (temp_r18_3 & 0xFEFEFEFE) >> 1U;
    temp_r11_3 = temp_r18_3 & 0x01010101;
    M2C_FIELD(var_r4, s32 *, 0x40) = (s32) ((temp_r27 & temp_r25) + (((u32) (temp_r8_4 & 0xFEFEFEFE) >> 1U) + (temp_r8_4 & 0x01010101)));
    temp_r10_2 = temp_r22_2 & temp_r21_2;
    var_r5_2 += temp_r0;
    var_r6_2 += temp_r0;
    M2C_FIELD(var_r4, s32 *, 0x44) = (s32) (temp_r10_2 + (temp_r8_5 + temp_r11_3));
    var_r4 += 8;
    if (var_r9 != 7) {
        goto block_15;
    }
    var_r4 += 0x40;
block_15:
    var_r9 += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_13;
    }
    return 0xFEFEFEFEU;
block_17:
    var_r9_2 = 0;
    var_ctr_3 = 0x10;
    var_r5_3 = (unsigned char *) (var_r5 - 2);
    var_r6_3 = var_r6 - 2;
loop_18:
    M2C_PREFETCH(var_r6_3 + temp_r0);
    temp_r31_2 = M2C_FIELD(var_r5_3, u32 *, 4);
    temp_r30_2 = M2C_FIELD(var_r6_3, u32 *, 4);
    temp_r28_2 = M2C_FIELD(var_r5_3, u32 *, 8);
    temp_r26_2 = M2C_FIELD(var_r6_3, u32 *, 8);
    temp_r10_3 = ((temp_r31_2 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(var_r5_3, s32 *, 0) << 0x10);
    temp_r11_4 = ((temp_r30_2 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(var_r6_3, s32 *, 0) << 0x10);
    temp_r24_3 = M2C_FIELD(var_r5_3, u32 *, 0xC);
    temp_r18_4 = temp_r10_3 ^ temp_r11_4;
    temp_r23_3 = M2C_FIELD(var_r6_3, u32 *, 0xC);
    temp_r12_3 = ((temp_r28_2 >> 0x10U) & ~0xFFFF0000) | (temp_r31_2 << 0x10);
    temp_r29_3 = ((temp_r26_2 >> 0x10U) & ~0xFFFF0000) | (temp_r30_2 << 0x10);
    temp_r17_2 = temp_r12_3 ^ temp_r29_3;
    temp_r25_2 = ((temp_r23_3 >> 0x10U) & ~0xFFFF0000) | (temp_r26_2 << 0x10);
    temp_r27_2 = ((temp_r24_3 >> 0x10U) & ~0xFFFF0000) | (temp_r28_2 << 0x10);
    temp_r8_6 = temp_r27_2 ^ temp_r25_2;
    temp_r22_3 = (M2C_FIELD(var_r5_3, u16 *, 0x10) & ~0xFFFF0000) | (temp_r24_3 << 0x10);
    temp_r21_3 = (M2C_FIELD(var_r6_3, u16 *, 0x10) & ~0xFFFF0000) | (temp_r23_3 << 0x10);
    M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r10_3 & temp_r11_4) + (((u32) (temp_r18_4 & 0xFEFEFEFE) >> 1U) + (temp_r18_4 & 0x01010101)));
    temp_r17_3 = temp_r22_3 ^ temp_r21_3;
    M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r12_3 & temp_r29_3) + (((u32) (temp_r17_2 & 0xFEFEFEFE) >> 1U) + (temp_r17_2 & 0x01010101)));
    temp_r8_7 = (u32) (temp_r17_3 & 0xFEFEFEFE) >> 1U;
    temp_r11_5 = temp_r17_3 & 0x01010101;
    M2C_FIELD(var_r4, s32 *, 0x40) = (s32) ((temp_r27_2 & temp_r25_2) + (((u32) (temp_r8_6 & 0xFEFEFEFE) >> 1U) + (temp_r8_6 & 0x01010101)));
    temp_r10_4 = temp_r22_3 & temp_r21_3;
    var_r5_3 += temp_r0;
    var_r6_3 += temp_r0;
    M2C_FIELD(var_r4, s32 *, 0x44) = (s32) (temp_r10_4 + (temp_r8_7 + temp_r11_5));
    var_r4 += 8;
    if (var_r9_2 != 7) {
        goto block_20;
    }
    var_r4 += 0x40;
block_20:
    var_r9_2 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_18;
    }
    return 0xFEFEFEFEU;
block_22:
    var_r9_3 = 0;
    var_r3 = 0xFEFEFEFE;
    var_ctr_4 = 0x10;
    var_r5_4 = (unsigned char *) (var_r5 - 3);
    var_r6_4 = var_r6 - 3;
loop_23:
    M2C_PREFETCH(var_r6_4 + temp_r0);
    temp_r31_3 = M2C_FIELD(var_r5_4, u32 *, 4);
    temp_r29_4 = M2C_FIELD(var_r6_4, u32 *, 4);
    temp_r27_3 = M2C_FIELD(var_r5_4, u32 *, 8);
    temp_r25_3 = M2C_FIELD(var_r6_4, u32 *, 8);
    temp_r10_5 = ((temp_r31_3 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r5_4, s32 *, 0) << 0x18);
    temp_r11_6 = ((temp_r29_4 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r6_4, s32 *, 0) << 0x18);
    temp_r23_4 = M2C_FIELD(var_r6_4, u32 *, 0xC);
    temp_r24_4 = M2C_FIELD(var_r5_4, u32 *, 0xC);
    temp_r17_4 = temp_r10_5 ^ temp_r11_6;
    temp_r26_3 = ((temp_r23_4 >> 8U) & ~0xFF000000) | (temp_r25_3 << 0x18);
    temp_r28_3 = ((temp_r24_4 >> 8U) & ~0xFF000000) | (temp_r27_3 << 0x18);
    temp_r12_4 = ((temp_r27_3 >> 8U) & ~0xFF000000) | (temp_r31_3 << 0x18);
    temp_r30_3 = ((temp_r25_3 >> 8U) & ~0xFF000000) | (temp_r29_4 << 0x18);
    temp_r18_5 = temp_r12_4 ^ temp_r30_3;
    temp_r8_8 = temp_r28_3 ^ temp_r26_3;
    temp_r22_4 = (((u32) M2C_FIELD(var_r5_4, u32 *, 0x10) >> 8U) & ~0xFF000000) | (temp_r24_4 << 0x18);
    temp_r21_4 = (((u32) M2C_FIELD(var_r6_4, u32 *, 0x10) >> 8U) & ~0xFF000000) | (temp_r23_4 << 0x18);
    M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r10_5 & temp_r11_6) + (((u32) (temp_r17_4 & 0xFEFEFEFE) >> 1U) + (temp_r17_4 & 0x01010101)));
    temp_r17_5 = temp_r22_4 ^ temp_r21_4;
    M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r12_4 & temp_r30_3) + (((u32) (temp_r18_5 & 0xFEFEFEFE) >> 1U) + (temp_r18_5 & 0x01010101)));
    temp_r8_9 = (u32) (temp_r17_5 & 0xFEFEFEFE) >> 1U;
    temp_r11_7 = temp_r17_5 & 0x01010101;
    M2C_FIELD(var_r4, s32 *, 0x40) = (s32) ((temp_r28_3 & temp_r26_3) + (((u32) (temp_r8_8 & 0xFEFEFEFE) >> 1U) + (temp_r8_8 & 0x01010101)));
    temp_r10_6 = temp_r22_4 & temp_r21_4;
    var_r5_4 += temp_r0;
    var_r6_4 += temp_r0;
    M2C_FIELD(var_r4, s32 *, 0x44) = (s32) (temp_r10_6 + (temp_r8_9 + temp_r11_7));
    var_r4 += 8;
    if (var_r9_3 != 7) {
        goto block_25;
    }
    var_r4 += 0x40;
block_25:
    var_r9_3 += 1;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_23;
    }
block_26:
    return (u32) var_r3;
}
