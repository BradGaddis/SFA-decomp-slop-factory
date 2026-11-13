extern unsigned int lbl_19_data_A274;
#include "types.h"

M2C_UNK loc_00002914(u16);                           /* extern */
M2C_UNK fn_19_8F20(M2C_UNK, u32);                   /* extern */
s32 fn_19_9340(M2C_UNK);                            /* extern */

void fn_19_1DEC(u8 * __restrict arg0, u8 * __restrict arg1, M2C_UNK arg_sp0) {
    u8 *self = arg0;
    u32 spF4;
    u32 spF0;
    s32 spEC;
    s32 spE8;
    void *spE4;
    void *spE0;
    void *spC;
    u8 *sp8;
    u32 b0;
    M2C_UNK (*temp_lr)(u8);
    s32 temp_r3;
    s16 temp_r8_4;
    s16 temp_r9;
    s32 temp_r0_3;
    s32 temp_r10_2;
    s32 temp_r10_4;
    s32 temp_r17;
    s32 temp_r25;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_5;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_5;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r10_3;
    s32 var_r25;
    s32 var_r7_2;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_5;
    s32 var_r8_6;
    s32 var_r9;
    s8 temp_r7_4;
    u16 temp_r0_2;
    u16 temp_r10;
    u16 temp_r4_4;
    u16 temp_r7_3;
    u16 var_r17;
    u32 temp_r4;
    u8 temp_r10_3;
    u8 temp_r14;
    u8 temp_r15;
    u8 temp_r16;
    u8 temp_r19;
    u8 temp_r20;
    u8 temp_r22;
    u8 temp_r4_2;
    u8 temp_r8_3;
    u8 var_r10;
    u8 var_r10_2;
    u8 var_r18;
    u8 var_r21;
    u8 var_r7;
    u8 var_r8_4;
    u32 temp_r0;
    u32 temp_r26;
    u8 *temp_r27;
    void *temp_r4_3;
    u8 *var_r7_3;
    u32 var_r8_3;
    u8 *var_r9_2;

    /* Flowgraph is not reducible, falling back to gotos-only mode. */
    spE0 = self;
    spE4 = arg1;
    sp8 = self;
    spC = arg1;
    spF4 = (u32) (self + 0xAA0);
    spF0 = M2C_FIELD(self, u32 *, 0x14);
    spEC = (s32) M2C_FIELD(self, u8 *, 0x1C);
    var_r8 = M2C_FIELD(arg1, s32 *, 0x13F8) & 0x4000;
    if (!var_r8) {
        goto block_2;
    }
    var_r8 = 2;
block_2:
    *((s32 *) &spE8) = var_r8;
    M2C_FIELD(arg1, s32 *, 0x1504) = (s32) (M2C_FIELD(arg1, s32 *, 0x1504) + 1);
    var_r17 = M2C_FIELD(arg1, u16 *, 0x13E0);
    temp_r14 = M2C_FIELD(arg1, u8 *, 0x13E2);
    temp_r15 = M2C_FIELD(arg1, u8 *, 0x13E3);
    temp_r16 = M2C_FIELD(arg1, u8 *, 0x13E4);
    var_r18 = M2C_FIELD(arg1, u8 *, 0x13E5);
    temp_r19 = M2C_FIELD(arg1, u8 *, 0x13E6);
    temp_r20 = M2C_FIELD(arg1, u8 *, 0x13E7);
    var_r21 = M2C_FIELD(arg1, u8 *, 0x13E8);
    temp_r22 = M2C_FIELD(arg1, u8 *, 0x13E9);
    temp_r27 = arg1 + 0x1280;
    var_r25 = M2C_FIELD(arg1, s32 *, 0x13D4);
loop_3:
    if (var_r25 >= 0) {
        goto block_5;
    }
loop_4:
    temp_r17 = var_r17 & 0xFFFF & ~(((u32) (var_r17 - 0x2000) >> 0x10U) & 0xF800);
    temp_r4 = temp_r17 + 1;
    temp_r7 = *((u8 *) *((u8 *) temp_r27 + ((var_r17 >> 0xBU) & 0x1C))+ temp_r17) * 0x10;
    temp_r10 = M2C_FIELD((&lbl_19_data_A274 + temp_r7), u16 *, 4);
    temp_lr = (M2C_UNK (*)(u8)) (*((u8 *) lbl_19_data_A274+ temp_r7));
    temp_r10_2 = temp_r10 & 0xFF00;
    temp_r4_2 = *((u8 *) *(temp_r27 + ((temp_r4 >> 0xBU) & 0x1C))+ temp_r4);
    var_r17 = temp_r17 + (temp_r10 & 0xFF);
    var_r25 += temp_r10_2;
    temp_lr(temp_r4_2);
    if (var_r25 < 0) {
        goto loop_4;
    }
block_5:
    temp_r3 = M2C_FIELD(arg1, s16 *, 0x13BC);
    temp_r7_2 = (var_r25 * 8) & 0x18;
    temp_r9 = M2C_FIELD(arg1, s16 *, 0x13C0);
    temp_r25 = (var_r25 & ~3) | (((u32) var_r25 >> 1U) & 3);
    if (temp_r7_2 == 0) {
        goto block_25;
    }
    var_r25 = temp_r25 + temp_r9;
    if (temp_r3 < 0) {
        goto block_45;
    }
    if (temp_r3 >= 0xF0) {
        goto block_33;
    }
    temp_r26 = (temp_r3 << 5) + spF4;
    *((u8 *) temp_r7_2+ temp_r26) = M2C_FIELD(arg1, s32 *, 0x13A4);
    M2C_FIELD((temp_r7_2 + temp_r26), s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0x13A8);
    if (var_r25 & 1) {
        goto loop_4;
    }
    M2C_FIELD(temp_r26, s16 *, 0x18) = (s16) ((M2C_FIELD(arg1, u16 *, 0x12A8) & ~0xC000) | ((M2C_FIELD(arg1, u8 *, 0x1392) << 9) & 0xC000));
    temp_r7_3 = M2C_FIELD(arg1, u16 *, 0x13CC);
    temp_r0 = (u32) (arg1 + 0x13AC);
    M2C_FIELD(temp_r26, s32 *, 0) = (s32) *((u8 *) ((temp_r7_3 >> 6U) & 0xC)+ temp_r0);
    M2C_FIELD(temp_r26, s32 *, 4) = (s32) *((u8 *) (((u32) (temp_r7_3 ^ 0x100) >> 6U) & 0xC)+ temp_r0);
    temp_r8 = (temp_r7_3 >> 2U) & 1;
    M2C_FIELD(temp_r26, s8 *, 0x1C) = (s8) temp_r7_3;
    temp_r4_3 = arg1 + ((temp_r8 & 0xFFFFFFFB) | ((temp_r7_3 ^ (temp_r7_3 * 2)) & 4) | (((temp_r7_3 ^ temp_r8) * 2) & 2));
    var_r0 = temp_r7_3 & 0x300;
    var_r8_2 = (temp_r7_3 + 1) & 0xFF;
    if (var_r8_2 != 0xF0) {
        goto block_11;
    }
    var_r0 ^= 0x200;
    var_r8_2 = 0;
block_11:
    M2C_FIELD(temp_r26, s16 *, 0x1A) = (s16) M2C_FIELD(arg1, u8 *, 0x13CB);
    M2C_FIELD(arg1, u16 *, 0x13CC) = (u16) (var_r8_2 | var_r0);
    temp_r10_3 = M2C_FIELD(temp_r4_3, u8 *, 0x134C) - 0x80;
    if (temp_r10_3 == 0) {
        goto block_13;
    }
    M2C_FIELD(temp_r4_3, u8 *, 0x134C) = temp_r10_3;
    M2C_FIELD(temp_r4_3, s8 *, 0x1354) = (s8) temp_r3;
    M2C_FIELD(temp_r4_3, u8 *, 0x135C) = (u8) temp_r3;
    goto block_14;
block_13:
    temp_r8_2 = temp_r3 - M2C_FIELD(temp_r4_3, u8 *, 0x135C);
    M2C_FIELD(temp_r4_3, u8 *, 0x135C) = (u8) temp_r3;
    M2C_FIELD((temp_r26 - (temp_r8_2 << 5)), s8 *, 0x1A) = (s8) temp_r3;
block_14:
    var_r10 = M2C_FIELD(arg1, u8 *, 0x13C8);
    if (temp_r3 != (s32) M2C_FIELD(arg1, u8 *, 0x1020)) {
        goto block_23;
    }
    temp_r8_3 = (u8) M2C_FIELD(arg1, u16 *, 0x12A8);
    var_r0_2 = 0;
    var_r10_2 = M2C_FIELD(arg1, u8 *, 0x1021);
    var_r9 = temp_r8_3 & 0x20;
    if (var_r9 == 0) {
        goto block_17;
    }
    var_r0_2 = (var_r10_2 * 8) & 8;
    var_r10_2 &= 0xFE;
block_17:
    var_r8_3 = (M2C_FIELD(((((u32) (temp_r8_3 ^ var_r0_2) >> 1U) & 4) + (((var_r10_2 >> 6U) & 3) + arg1)), u8 *, 0x13A4) << 0xA) + (M2C_FIELD(arg1, s32 *, 0x139C) + ((var_r10_2 * 0x10) & 0x3F0));
    var_r10_3 = 0;
loop_18:
    var_r10_3 += 1;
    if ((M2C_FIELD(var_r8_3, u8 *, 8) | M2C_FIELD(var_r8_3, u8 *, 0)) != 0) {
        goto block_22;
    }
    var_r8_3 += 1;
    if (var_r10_3 & 7) {
        goto loop_18;
    }
    var_r9 -= 0x20;
    var_r8_3 += 8;
    if (var_r9 >= 0) {
        goto loop_18;
    }
    var_r10_3 = 1;
block_22:
    var_r10 = var_r10_3 + temp_r3;
    M2C_FIELD(arg1, u8 *, 0x13C8) = var_r10;
block_23:
    if (temp_r3 != (s32) var_r10) {
        goto loop_4;
    }
    M2C_FIELD(arg1, u8 *, 0x12A2) = (u8) (M2C_FIELD(arg1, u8 *, 0x12A2) | 0x40);
    goto loop_4;
block_25:
    if (M2C_FIELD(arg1, s32 *, 0x13F8) & 0x1000) {
        goto block_27;
    }
    fn_19_8F20(0, spF0 / (u8) spEC);
    M2C_FIELD(arg1, u8 *, 0x13EE) = (u8) ((M2C_FIELD(arg1, u8 *, 0x13EE) | fn_19_9340(0x4015)) & M2C_FIELD(arg1, u8 *, 0x13EF));
block_27:
    temp_r8_4 = M2C_FIELD(arg1, s16 *, 0x13BC) + 1;
    var_r25 = temp_r25 + M2C_FIELD(arg1, s16 *, 0x13BE);
    M2C_FIELD(arg1, s16 *, 0x13BC) = temp_r8_4;
    spF0 += 0x72;
    if (temp_r8_4 != (s16) M2C_FIELD(arg1, s16 *, 0x13C4)) {
        goto loop_4;
    }
    if (M2C_FIELD(arg1, u8 *, 0x13F1) & 0xC0) {
        goto block_30;
    }
    M2C_FIELD(arg1, u8 *, 0x13EE) = (u8) (M2C_FIELD(arg1, u8 *, 0x13EE) | 0x40);
    goto block_31;
block_30:
    switch (M2C_FIELD(arg1, s32 *, 0x13DC));        /* unable to parse jump table */
block_31:
    temp_r7_4 = M2C_FIELD(arg1, u8 *, 0x13EA) & 4;
    M2C_FIELD(arg1, s8 *, 0x13F2) = temp_r7_4;
    if (temp_r7_4 == 0) {
        goto block_136;
    }
    goto loop_4;
block_33:
    M2C_FIELD(arg1, u8 *, 0x13C8) = 0xFFU;
    M2C_FIELD(arg1, u8 *, 0x12A2) = (u8) ((M2C_FIELD(arg1, u8 *, 0x12A2) & ~0xC0) | 0x80);
    M2C_FIELD(arg1, s16 *, 0x13BC) = -0x16;
    M2C_FIELD(arg1, s32 *, 0x12B4) = (s32) (M2C_FIELD(arg1, s32 *, 0x12B4) + 1);
    M2C_FIELD(sp8, s32 *, 0x44) = (s32) (M2C_FIELD(sp8, s32 *, 0x44) + 1);
    var_r7 = M2C_FIELD(arg1, u8 *, 0x136C);
    if ((s32) var_r7 > 0xC3) {
        goto block_37;
    }
    if ((s32) var_r7 < 0x78) {
        goto block_37;
    }
    if (!(((u32) M2C_FIELD(sp8, u32 *, 0x20) >> 0x1CU) & 9)) {
        goto block_38;
    }
    var_r7 = 0xC3;
block_37:
    M2C_FIELD(arg1, u8 *, 0x136C) = (u8) (var_r7 + 1);
block_38:
    var_r8_4 = M2C_FIELD(arg1, u8 *, 0x136D);
    if (M2C_FIELD(arg1, u8 *, 0x12C9) & 2) {
        goto block_40;
    }
    var_r8_4 = 0x5A;
block_40:
    var_r8_5 = var_r8_4 - 1;
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_42;
    }
    var_r8_5 = 0;
block_42:
    M2C_FIELD(arg1, u8 *, 0x136D) = (u8) var_r8_5;
    var_ctr = 0x80;
    var_r8_6 = 0;
loop_43:
    temp_r0_2 = *(arg1 + 0x1484 + (*(arg1 + 0x12CC + var_r8_6) * 2));
    temp_r10_4 = ((((((var_r8_6 * 2) & 0x20 & ~0x180) | ((var_r8_6 << 5) & 0x180)) & ~0x600) | ((var_r8_6 << 4) & 0x600)) & ~6) | ((var_r8_6 << 1) & 6);
    var_r8_6 += 1;
    *(sp8 + 0x29A0 + temp_r10_4) = temp_r0_2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_43;
    }
    M2C_ERROR(/* unknown instruction: lswi $r3, $r8, 0x10 */);
    M2C_ERROR(/* unknown instruction: stswi $r3, $r7, 0x10 */);
    M2C_ERROR(/* unknown instruction: lswi $r3, $r8, 0x10 */);
    M2C_ERROR(/* unknown instruction: stswi $r3, $r7, 0x10 */);
    M2C_FIELD(arg1, u8 *, 0x1392) = 0U;
    goto block_54;
block_45:
    var_r25 = (var_r25 + temp_r9) & 0xFFFFFFFC;
    if (temp_r3 != -0x15) {
        goto block_48;
    }
    var_r25 += M2C_FIELD(arg1, s16 *, 0x13C2);
    if (!((u8) M2C_FIELD(arg1, u16 *, 0x12A8) & 0x80)) {
        goto loop_4;
    }
    var_r7_2 = 0xFFFA;
    goto block_137;
block_48:
    if (temp_r3 != -1) {
        goto loop_4;
    }
    M2C_FIELD(arg1, u16 *, 0x13CC) = (u16) M2C_FIELD(arg1, u16 *, 0x13D0);
    M2C_FIELD(arg1, u8 *, 0x12A2) = (u8) (M2C_FIELD(arg1, u8 *, 0x12A2) & 0x3F);
    M2C_FIELD(arg1, s16 *, 0x1390) = 0;
    M2C_ERROR(/* unknown instruction: stswi $r8, $r7, 0x8 */);
    if ((s32) M2C_FIELD(arg1, u8 *, 0x1364) != 5) {
        goto block_51;
    }
block_51:
    var_r7_3 = arg1 + 0x101C;
    var_ctr_2 = 0x40;
    var_r9_2 = sp8 + 0x289C;
loop_52:
    temp_r0_3 = M2C_FIELD(var_r7_3, s32 *, 4);
    var_r7_3 += 4;
    var_r9_2 += 4;
    M2C_FIELD(var_r9_2, s32 *, 4) = temp_r0_3;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_52;
    }
    goto loop_4;
block_54:
    M2C_FIELD(arg1, u16 *, 0x13E0) = var_r17;
    M2C_FIELD(arg1, u8 *, 0x13E2) = temp_r14;
    M2C_FIELD(arg1, u8 *, 0x13E3) = temp_r15;
    M2C_FIELD(arg1, u8 *, 0x13E4) = temp_r16;
    M2C_FIELD(arg1, u8 *, 0x13E5) = var_r18;
    M2C_FIELD(arg1, u8 *, 0x13E6) = temp_r19;
    M2C_FIELD(arg1, u8 *, 0x13E7) = temp_r20;
    if ((s32) var_r21 == 0) {
        goto block_56;
    }
    var_r21 = 0x40;
block_56:
    M2C_FIELD(arg1, u8 *, 0x13E8) = var_r21;
    M2C_FIELD(arg1, u8 *, 0x13E9) = temp_r22;
    M2C_FIELD(arg1, s32 *, 0x13D4) = var_r25;
    M2C_FIELD(sp8, u32 *, 0x14) = spF0;
    M2C_FIELD(sp8, s32 *, 0x18) = (s32) (M2C_FIELD(sp8, s32 *, 0x18) + spF0);
    return;
block_case0:
    var_r7_2 = 0xFFFE;
    goto block_138;
block_136:
    var_r7_2 = 0xFFFE;
block_137:
block_138:
    temp_r8_5 = M2C_FIELD(arg1, s32 *, 0x129C);
    temp_r4_4 = var_r17;
    var_r17 = (*((u8 *) temp_r8_5+ var_r7_2) & ~0xFF00) | ((M2C_FIELD((temp_r8_5 + var_r7_2), u8 *, 1) << 8) & 0xFF00);
    loc_00002914(temp_r4_4);
    var_r25 += 0x700;
    var_r0_3 = temp_r22 | temp_r20;
    temp_r7_5 = M2C_FIELD(arg1, u8 *, 0x13EA) & ~(((u32) M2C_ERROR(/* Read from unset register $r9 */) >> 1U) & 0x10);
    if ((s32) !var_r21) {
        goto block_141;
    }
    var_r0_3 |= 0x40;
block_141:
    M2C_FIELD(arg1, u8 *, 0x13EA) = (u8) ((M2C_ERROR(/* Read from unset register $r9 */) & 0x14) | temp_r7_5);
    *(arg1 + (var_r18 + 0x100)) = ((var_r0_3 | temp_r7_5) & ~2) | (((u32) ((temp_r19 & 0xFF) - 1) >> 0x1EU) & 2);
    var_r18 = (var_r18 - 1) & 0xFF;
    goto loop_3;
}
