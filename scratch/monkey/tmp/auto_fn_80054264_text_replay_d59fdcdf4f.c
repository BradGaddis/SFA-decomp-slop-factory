#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2BC0;
extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern f32 lbl_8038795C;

u32 fn_80054264(u32 arg0, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f2_2;
    s16 temp_r0_2;
    s32 temp_r4_2;
    s8 var_r3_2;
    s8 var_r3_3;
    s8 var_r3_4;
    s8 var_r3_5;
    s8 var_r3_6;
    s8 var_r3_7;
    s8 var_r5;
    s8 var_r5_2;
    u32 temp_r31;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r4;
    u8 temp_r4_3;
    u8 temp_r5_2;
    u8 temp_r5_3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x39A);
    if (temp_r0 > 0xDU) {
        goto block_60;
    }
    var_r3 = (u32) &jumptable_80227B20;
    switch (*((u32) (u8 *)&jumptable_80227B20 + (temp_r0 * 4))); /* unable to parse jump table */
case 0:
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x3A4) == 0) {
        goto block_4;
    }
    fn_80040D3C(&lbl_802B2BC0, temp_r31 + 0x3B0);
    var_r3 = fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 5U, (u32) M2C_FIELD(temp_r31, u8 *, 0x3A5), 1U, M2C_FIELD(temp_r31, f32 *, 0x3A8));
    M2C_FIELD(temp_r31, f32 *, 0x3AC) = (f32) M2C_FIELD(temp_r31, f32 *, 0x3A8);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = 0xBU;
    goto block_60;
block_4:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x38C) >= (s16) M2C_FIELD(temp_r31, s16 *, 0x38E)) {
        goto block_23;
    }
    temp_r6 = fn_8010734C(0) + (M2C_FIELD(temp_r31, s16 *, 0x38C) * 0x48);
    if (temp_r6 == NULL) {
        goto block_23;
    }
    temp_r5 = M2C_FIELD(temp_r31, void **, 0x2B0);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((M2C_FIELD(temp_r5, f32 *, 0x70) + (f32) M2C_FIELD(temp_r5, s32 *, 0x6C)) != (M2C_FIELD(temp_r6, f32 *, 8) + (f32) M2C_FIELD(temp_r6, s32 *, 0))) {
        goto block_23;
    }
    M2C_FIELD(&lbl_802B2BC0, f32 *, 0) = (f32) M2C_FIELD(temp_r6, f32 *, 0x10);
    M2C_FIELD(&lbl_802B2BC0, f32 *, 4) = (f32) M2C_FIELD(temp_r6, f32 *, 0x14);
    M2C_FIELD(&lbl_802B2BC0, f32 *, 8) = (f32) M2C_FIELD(temp_r6, f32 *, 0x18);
    M2C_FIELD(&lbl_802B2BC0, s32 *, 0xC) = (s32) M2C_FIELD(temp_r6, s32 *, 0x1C);
    M2C_FIELD(&lbl_802B2BC0, s32 *, 0x10) = (s32) M2C_FIELD(temp_r6, s32 *, 0x20);
    M2C_FIELD(&lbl_802B2BC0, f32 *, 0x14) = (f32) M2C_FIELD(temp_r6, f32 *, 0x24);
    M2C_FIELD(&lbl_802B2BC0, f32 *, 0x18) = (f32) M2C_FIELD(temp_r6, f32 *, 0x28);
    M2C_FIELD(&lbl_802B2BC0, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r6, f32 *, 0x2C);
    temp_f0 = M2C_FIELD(temp_r6, f32 *, 0x30);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (lbl_80385B08 != temp_f0) {
        goto block_9;
    }
    var_f0 = lbl_80387934;
    goto block_10;
block_9:
    var_f0 = lbl_80385B08 / temp_f0;
block_10:
    M2C_FIELD(temp_r31, f32 *, 0x394) = var_f0;
    var_r3_2 = 1;
    temp_r4 = M2C_FIELD(temp_r6, u8 *, 0x40);
    if ((s8) temp_r4 < 1) {
        goto block_12;
    }
    var_r3_2 = (s8) temp_r4;
block_12:
    if (var_r3_2 <= 6) {
        goto block_14;
    }
    var_r3_3 = 6;
    goto block_16;
block_14:
    var_r3_3 = 1;
    if ((s8) temp_r4 < 1) {
        goto block_16;
    }
    var_r3_3 = (s8) temp_r4;
block_16:
    M2C_FIELD(temp_r31, s8 *, 0x398) = var_r3_3;
    var_r3_4 = 1;
    M2C_FIELD(temp_r31, u8 *, 0x399) = (u8) M2C_FIELD(temp_r6, u8 *, 0x45);
    M2C_FIELD(temp_r31, f32 *, 0x39C) = (f32) M2C_FIELD(temp_r6, f32 *, 0x34);
    temp_r5_2 = M2C_FIELD(temp_r6, u8 *, 0x41);
    if ((s8) temp_r5_2 < 1) {
        goto block_18;
    }
    var_r3_4 = (s8) temp_r5_2;
block_18:
    if (var_r3_4 <= 6) {
        goto block_20;
    }
    var_r5 = 6;
    goto block_22;
block_20:
    var_r5 = 1;
    if ((s8) temp_r5_2 < 1) {
        goto block_22;
    }
    var_r5 = (s8) temp_r5_2;
block_22:
    fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 5U, (u32) var_r5, 1U, M2C_FIELD(temp_r6, f32 *, 0x34));
    var_r3 = (u32) M2C_FIELD(temp_r31, u8 *, 0x39A);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = (u8) (var_r3 + 1);
    goto block_60;
block_23:
    var_r3 = (u32) M2C_FIELD(temp_r31, s16 *, 0x384);
    if ((s32) M2C_FIELD(temp_r31, u8 *, 0x39B) == (s32) var_r3) {
        goto block_60;
    }
    M2C_FIELD(temp_r31, u8 *, 0x39B) = (u8) var_r3;
    temp_r0_2 = M2C_FIELD(temp_r31, s16 *, 0x384);
    if (temp_r0_2 == 1) {
        goto block_31;
    }
    if (temp_r0_2 >= 1) {
        goto block_28;
    }
    if (temp_r0_2 >= 0) {
        goto block_30;
    }
    goto block_60;
block_28:
    if (temp_r0_2 >= 3) {
        goto block_60;
    }
    goto block_32;
block_30:
    var_r3 = fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 0U, 6U, (u32) M2C_FIELD(temp_r31, u8 *, 0x386), lbl_8038795C);
    goto block_60;
block_31:
    var_r3 = fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 1U, 1U, (u32) M2C_FIELD(temp_r31, u8 *, 0x386), lbl_8038795C);
    goto block_60;
block_32:
    var_r3 = fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 2U, 6U, (u32) M2C_FIELD(temp_r31, u8 *, 0x386), lbl_8038795C);
    goto block_60;
case 1:
    M2C_FIELD(temp_r31, f32 *, 0x39C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x39C) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x39C) < lbl_80387918)) {
        goto block_60;
    }
    var_r3 = (u32) M2C_FIELD(temp_r31, u8 *, 0x39A);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = (u8) (var_r3 + 1);
    goto block_60;
case 2:
    temp_r6_2 = M2C_FIELD(temp_r31, void **, 0x2B0);
    temp_r4_2 = M2C_FIELD(temp_r6_2, s32 *, 0x6C);
    temp_r7 = fn_8010734C(0) + (M2C_FIELD(temp_r31, s16 *, 0x38C) * 0x48);
    var_r3 = temp_r4_2 ^ 0x80000000;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((M2C_FIELD(temp_r6_2, f32 *, 0x70) + (f32) temp_r4_2) != (M2C_FIELD(temp_r7, f32 *, 0xC) + (f32) M2C_FIELD(temp_r7, s32 *, 4))) {
        goto block_60;
    }
    temp_f0_2 = M2C_FIELD(temp_r7, f32 *, 0x38);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (lbl_80385B08 != temp_f0_2) {
        goto block_38;
    }
    var_f0_2 = lbl_80387934;
    goto block_39;
block_38:
    var_f0_2 = lbl_80385B08 / temp_f0_2;
block_39:
    M2C_FIELD(temp_r31, f32 *, 0x394) = var_f0_2;
    var_r3_5 = 1;
    temp_r4_3 = M2C_FIELD(temp_r7, u8 *, 0x42);
    if ((s8) temp_r4_3 < 1) {
        goto block_41;
    }
    var_r3_5 = (s8) temp_r4_3;
block_41:
    if (var_r3_5 <= 6) {
        goto block_43;
    }
    var_r3_6 = 6;
    goto block_45;
block_43:
    var_r3_6 = 1;
    if ((s8) temp_r4_3 < 1) {
        goto block_45;
    }
    var_r3_6 = (s8) temp_r4_3;
block_45:
    M2C_FIELD(temp_r31, s8 *, 0x398) = var_r3_6;
    var_r3_7 = 1;
    M2C_FIELD(temp_r31, u8 *, 0x399) = 0U;
    M2C_FIELD(temp_r31, f32 *, 0x39C) = (f32) M2C_FIELD(temp_r7, f32 *, 0x3C);
    temp_r5_3 = M2C_FIELD(temp_r7, u8 *, 0x43);
    if ((s8) temp_r5_3 < 1) {
        goto block_47;
    }
    var_r3_7 = (s8) temp_r5_3;
block_47:
    if (var_r3_7 <= 6) {
        goto block_49;
    }
    var_r5_2 = 6;
    goto block_51;
block_49:
    var_r5_2 = 1;
    if ((s8) temp_r5_3 < 1) {
        goto block_51;
    }
    var_r5_2 = (s8) temp_r5_3;
block_51:
    fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 1U, (u32) var_r5_2, 1U, M2C_FIELD(temp_r7, f32 *, 0x3C));
    var_r3 = (u32) M2C_FIELD(temp_r31, u8 *, 0x39A);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = (u8) (var_r3 + 1);
    goto block_60;
case 3:
    M2C_FIELD(temp_r31, f32 *, 0x39C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x39C) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x39C) < lbl_80387918)) {
        goto block_60;
    }
    M2C_FIELD(temp_r31, s16 *, 0x38C) = (s16) (M2C_FIELD(temp_r31, s16 *, 0x38C) + 1);
    var_r3 = (u32) M2C_FIELD(temp_r31, s16 *, 0x384);
    M2C_FIELD(temp_r31, u8 *, 0x39B) = (u8) var_r3;
    M2C_FIELD(temp_r31, u8 *, 0x39A) = 0U;
    goto block_60;
case 11:
    M2C_FIELD(temp_r31, f32 *, 0x3AC) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x3AC) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x3AC) < lbl_80387918)) {
        goto block_60;
    }
    var_r3 = (u32) M2C_FIELD(temp_r31, u8 *, 0x39A);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = (u8) (var_r3 + 1);
    goto block_60;
case 12:
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x3A4) != 0) {
        goto block_60;
    }
    fn_8004363C((u32) M2C_FIELD(temp_r31, u8 *, 0xE6), 1U, (u32) M2C_FIELD(temp_r31, u8 *, 0x3A5), 1U, M2C_FIELD(temp_r31, f32 *, 0x3A8));
    M2C_FIELD(temp_r31, f32 *, 0x3AC) = (f32) M2C_FIELD(temp_r31, f32 *, 0x3A8);
    var_r3 = (u32) M2C_FIELD(temp_r31, u8 *, 0x39A);
    M2C_FIELD(temp_r31, u8 *, 0x39A) = (u8) (var_r3 + 1);
    goto block_60;
case 13:
    M2C_FIELD(temp_r31, f32 *, 0x3AC) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x3AC) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x3AC) < lbl_80387918)) {
        goto block_60;
    }
    var_r3 = (u32) M2C_FIELD(temp_r31, s16 *, 0x384);
    M2C_FIELD(temp_r31, u8 *, 0x39B) = (u8) var_r3;
    M2C_FIELD(temp_r31, u8 *, 0x39A) = 0U;
block_60:
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x399) != 0) {
        goto block_65;
    }
    var_f2 = lbl_80387918;
    M2C_FIELD(temp_r31, f32 *, 0x390) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x390) - M2C_FIELD(temp_r31, f32 *, 0x394));
    temp_f0_3 = M2C_FIELD(temp_r31, f32 *, 0x390);
    if (!(var_f2 > temp_f0_3)) {
        goto block_63;
    }
    goto block_64;
block_63:
    var_f2 = temp_f0_3;
block_64:
    M2C_FIELD(temp_r31, f32 *, 0x390) = var_f2;
    return var_r3;
block_65:
    var_f2_2 = lbl_80387934;
    M2C_FIELD(temp_r31, f32 *, 0x390) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x390) + M2C_FIELD(temp_r31, f32 *, 0x394));
    temp_f0_4 = M2C_FIELD(temp_r31, f32 *, 0x390);
    if (!(temp_f0_4 > var_f2_2)) {
        goto block_67;
    }
    goto block_68;
block_67:
    var_f2_2 = temp_f0_4;
block_68:
    M2C_FIELD(temp_r31, f32 *, 0x390) = var_f2_2;
    return var_r3;
}