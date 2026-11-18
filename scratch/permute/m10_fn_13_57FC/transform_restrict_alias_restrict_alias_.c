#include "types.h"

extern M2C_UNK memset();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_534;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_540;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_54C;
__declspec(section ".data") extern f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern f32 lbl_13_rodata_6E8;
__declspec(section ".data") extern f64 lbl_13_rodata_6F0;
__declspec(section ".data") extern f64 lbl_13_rodata_6F8;
__declspec(section ".data") extern f32 lbl_13_rodata_700;
__declspec(section ".data") extern f32 lbl_13_rodata_704;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_13_57FC(void const * __restrict arg0) {
    void const *self = arg0;
    s8 sp66;
    s16 sp64;
    s32 sp60;
    s8 sp5C;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    u32 *sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    u16 sp20;
    u8 *unksp1E;
    s32 sp1C;                                       /* compiler-managed */
    M2C_UNK sp14;
    s32 sp10;
    s32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f2;
    f32 var_f3;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_7;
    s32 temp_r3;
    s32 var_r0;
    u32 *var_r30;
    u32 *var_r31;

    M2C_FIELD(self, f32 *, 0x40) = (f32) (M2C_FIELD(self, f32 *, 0x40) + lbl_80385B08);
    var_r31 = M2C_FIELD(self, u32 **, 0x38);
    if (var_r31 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r31 != (u32) M2C_FIELD(self, u32 *, 0x3C)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r31 = NULL;
block_4:
    if (var_r31 == NULL) {
        goto block_31;
    }
    if ((s8) M2C_FIELD(var_r31, u8 *, 0x222) != 0) {
        goto block_31;
    }
    ((s32)0);
    if (*(M2C_FIELD(self, u8 **, 0x4C) + (M2C_FIELD(self, s16 *, 0x44) * 4)) != M2C_FIELD(self, f32 *, 0x40)) {
        goto block_32;
    }
    var_r30 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (var_r30 == NULL) {
        goto block_10;
    }
    if ((u32) *var_r30 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_r30 = NULL;
block_11:
    if (var_r30 == NULL) {
        goto block_31;
    }
    memset(&sp3C, 0, 0x2C);
    sp60 = 0x20;
    sp3C = var_r31;
    sp5C = 1;
    sp40 = M2C_FIELD(var_r30, f32 *, 0x80);
    sp44 = M2C_FIELD(var_r30, f32 *, 0x84);
    temp_f1 = M2C_FIELD(var_r30, f32 *, 0x88);
    sp48 = temp_f1;
    *((s32 *) &sp4C) = lbl_13_rodata_6E4;
    sp64 = 0x80;
    sp66 = 5;
    fn_80025494((u32) &sp3C, temp_f1);
    sp30 = M2C_FIELD(&lbl_13_rodata_534, f32 *, 0);
    sp34 = M2C_FIELD(&lbl_13_rodata_534, f32 *, 4);
    sp38 = M2C_FIELD(&lbl_13_rodata_534, f32 *, 8);
    temp_f3 = M2C_FIELD(var_r30, f32 *, 0x80);
    sp24 = M2C_FIELD(&lbl_13_rodata_540, f32 *, 0);
    temp_f2 = (lbl_13_rodata_6E8 * (M2C_FIELD(var_r31, f32 *, 0x80) - temp_f3)) + temp_f3;
    sp28 = M2C_FIELD(&lbl_13_rodata_540, f32 *, 4);
    sp2C = M2C_FIELD(&lbl_13_rodata_540, f32 *, 8);
    temp_f1_2 = temp_f3 - temp_f2;
    sp30 = temp_f2;
    temp_f5 = M2C_FIELD(var_r30, f32 *, 0x84);
    sp24 = temp_f1_2;
    temp_f1_3 = (lbl_13_rodata_6E8 * (M2C_FIELD(var_r31, f32 *, 0x84) - temp_f5)) + temp_f5;
    sp34 = temp_f1_3;
    temp_f5_2 = M2C_FIELD(var_r30, f32 *, 0x88);
    var_f3 = M2C_FIELD(var_r31, f32 *, 0x88);
    sp28 = temp_f5 - temp_f1_3;
    sp1C = M2C_FIELD(&lbl_13_rodata_54C, s32 *, 0);
    temp_f1_4 = (lbl_13_rodata_6E8 * (var_f3 - temp_f5_2)) + temp_f5_2;
    sp20 = M2C_FIELD(&lbl_13_rodata_54C, u16 *, 4);
    temp_f31 = temp_f5_2 - temp_f1_4;
    sp38 = temp_f1_4;
    sp2C = temp_f31;
    var_f2 = (temp_f1_2 * temp_f1_2) + (temp_f31 * temp_f31);
    if (!(var_f2 > lbl_13_rodata_6A0)) {
        goto block_14;
    }
    temp_f1_5 = __frsqrte(var_f2);
    var_f3 = (f32) lbl_13_rodata_6F8;
    temp_f1_6 = lbl_13_rodata_6F0 * temp_f1_5 * -(((f64) var_f2 * (temp_f1_5 * temp_f1_5)) - (f64) var_f3);
    temp_f1_7 = lbl_13_rodata_6F0 * temp_f1_6 * -(((f64) var_f2 * (temp_f1_6 * temp_f1_6)) - (f64) var_f3);
    var_f2 = (f32) ((f64) var_f2 * (lbl_13_rodata_6F0 * temp_f1_7 * -(((f64) var_f2 * (temp_f1_7 * temp_f1_7)) - (f64) var_f3)));
    goto block_29;
block_14:
    if (!(var_f2 < lbl_13_rodata_6A0)) {
        goto block_16;
    }
    var_f2 = lbl_80385AA8;
    goto block_29;
block_16:
    sp8 = var_f2;
    temp_r3 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_20;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_26;
    }
    if (temp_r3 == 0) {
        goto block_23;
    }
    goto block_26;
block_20:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_22;
    }
    var_r0 = 1;
    goto block_27;
block_22:
    var_r0 = 2;
    goto block_27;
block_23:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_25;
    }
    var_r0 = 5;
    goto block_27;
block_25:
    var_r0 = 3;
    goto block_27;
block_26:
    var_r0 = 4;
block_27:
    if (var_r0 != 1) {
        goto block_29;
    }
    var_f2 = lbl_80385AA8;
block_29:
    sp1C = -fn_8015F1BC(-sp28, var_f2, var_f3);
    unksp1E = (unsigned char *) (fn_8015F1BC(-sp24, -temp_f31, ((s32)0)));
    fn_800D335C((u32) &sp14, (u32) &lbl_80386170, 0U, 0x140U, (u32) &sp30, (u32) &sp1C, 4U, 1U, lbl_13_rodata_700);
    spC = M2C_FIELD(&lbl_80386170, s32 *, 0);
    sp10 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D1680(&spC, -1, (s32) &lbl_13_rodata_704);
    M2C_FIELD(self, s16 *, 0x44) = (s16) (M2C_FIELD(self, s16 *, 0x44) + 1);
    if ((s16) M2C_FIELD(self, s16 *, 0x44) >= (s16) M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s16 *, 0x10)) {
        goto block_31;
    }
    return;
block_31:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_32:
    return;
}
