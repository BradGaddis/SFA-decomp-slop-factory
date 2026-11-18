#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_803851B8;
extern f32 lbl_803851BC;
extern f32 lbl_803851C0;
extern f32 lbl_803851C8;
extern volatile f32 lbl_803851CC;
extern const f32 lbl_80385B08;
extern const f32 lbl_80386FBC;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FE0;
extern const f32 lbl_80386FE8;
extern f32 lbl_80386FF8;
extern const f32 lbl_80387010;
extern const f32 lbl_80387014;
extern const f32 lbl_80387018;
extern const f32 lbl_8038701C;
extern f32 lbl_80387020;
extern f32 lbl_80387024;
extern f32 lbl_80387028;
extern const f32 lbl_8038702C;
extern const f32 lbl_80387030;

extern f32 fn_8015EFD0();
extern f64 fn_8015F068();
u32 fn_800226DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    u32 *temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u8 temp_r6;
    u8 var_r4;
    u8 var_r4_2;
    void *temp_r30;
    void *temp_r5;

    u32 saved_reg_f30;
    u32 saved_reg_f31;
    var_f30 = saved_reg_f30;
    var_f31 = saved_reg_f31;
    temp_r5 = M2C_FIELD(arg0, void **, 0x160);
    temp_r30 = M2C_FIELD(arg0, void **, 0x10);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) + lbl_80385B08);
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x15C) == 7;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xC0) == M2C_FIELD(arg0, f32 *, 0xC4)) {
        var_r4 = 0;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        temp_r3 = M2C_FIELD(arg0, u32 **, 0x150);
        if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x154))) {
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        goto block_6;
    }
block_6:
    sp8 = M2C_FIELD(temp_r30, f32 *, 0x80);
    spC = M2C_FIELD(temp_r30, f32 *, 0x84);
    sp10 = M2C_FIELD(temp_r30, f32 *, 0x88);
    if (temp_r6) {
        spC += lbl_80386FC8;
    }
    var_r4_2 = M2C_FIELD(temp_r5, u8 *, 4);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x158);
    temp_f29 = (f32) var_r4_2 / lbl_80386FBC;
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xC0) / M2C_FIELD(arg0, f32 *, 0xC4);
        var_f31 = (lbl_80387018 * temp_f2) + lbl_80387014;
        var_f30 = (-temp_f29 * temp_f2) + temp_f29;
        break;
    case 1:
        temp_f4 = M2C_FIELD(arg0, f32 *, 0xC4);
        temp_f5 = M2C_FIELD(arg0, f32 *, 0xC0);
        temp_f3 = temp_f4 - lbl_80386FF8;
        var_f31 = (lbl_80387018 * (temp_f5 / temp_f4)) + lbl_80387014;
        if (temp_r6 != 0) {
            var_f30 = lbl_80386FE8 * lbl_803851C0;
        } else {
            var_f30 = lbl_803851C0;
        }
        if (lbl_80386FE0 > temp_f5) {
            temp_ret = fn_8015F068((u32) (s32) (lbl_8038701C * (temp_f5 / lbl_80386FE0)), (u32) var_r4_2, lbl_8038701C);
            temp_f1 = M2C_BITWISE(f32, temp_ret);
            var_r4_2 = (u8) (u32) (u64) temp_ret;
            var_f30 = ((var_f30 - temp_f29) * temp_f1) + temp_f29;
        } else if (temp_f5 < temp_f3) {

        } else {
            temp_f1_2 = temp_f5 - temp_f3;
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) (s32) (lbl_8038701C * (temp_f1_2 / (temp_f4 - temp_f3))), (u32) var_r4_2, temp_f1_2);
            temp_f1_3 = M2C_BITWISE(f32, temp_ret_2);
            var_r4_2 = (u8) (u32) (u64) temp_ret_2;
            var_f30 += -var_f30 * temp_f1_3;
        }
        temp_f1_4 = lbl_80387020 * (lbl_803851B8 * M2C_FIELD(arg0, f32 *, 0xC0));
        temp_ret_3 = fn_8015F068((u32) (s32) (temp_f1_4 / lbl_80387010), (u32) var_r4_2, temp_f1_4);
        temp_f1_5 = lbl_80387020 * (lbl_803851B8 * M2C_FIELD(arg0, f32 *, 0xC0));
        temp_f29_2 = lbl_803851BC * var_f30 * -M2C_BITWISE(f32, temp_ret_3);
        temp_f9 = lbl_803851BC * var_f30 * M2C_BITWISE(f32, fn_8015EFD0((u32) (s32) (temp_f1_5 / lbl_80387010), (u32) (u64) temp_ret_3, temp_f1_5));
        sp8 += (M2C_FIELD(temp_r30, f32 *, 0x40) * temp_f29_2) + (M2C_FIELD(temp_r30, f32 *, 0x50) * temp_f9);
        spC += (M2C_FIELD(temp_r30, f32 *, 0x44) * temp_f29_2) + (M2C_FIELD(temp_r30, f32 *, 0x54) * temp_f9);
        sp10 += (M2C_FIELD(temp_r30, f32 *, 0x48) * temp_f29_2) + (M2C_FIELD(temp_r30, f32 *, 0x58) * temp_f9);
        break;
    case 2:
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0xC0);
        if (temp_f3_2 < lbl_80387024) {
            var_f0 = ((lbl_803851C8 - lbl_80387014) * (temp_f3_2 / lbl_80387024)) + lbl_80387014;
        } else {
            var_f0 = lbl_803851C8;
        }
        temp_f4_2 = M2C_FIELD(arg0, f32 *, 0xC4);
        var_f31 = var_f0;
        temp_f5_2 = temp_f4_2 - lbl_80386FE8;
        if (temp_r6 != 0) {
            var_f30 = lbl_80387028 * lbl_803851CC;
        } else {
            var_f30 = lbl_803851CC;
        }
        if ((u8) M2C_FIELD(temp_r5, u8 *, 0) == 0x16) {
            var_f30 *= lbl_8038702C;
        }
        if (temp_f3_2 < lbl_80386FE0) {
            var_f30 = ((var_f30 - temp_f29) * M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_8038701C * (temp_f3_2 / lbl_80386FE0)), (u32) var_r4_2, lbl_8038701C))) + temp_f29;
        } else if (temp_f5_2 > temp_f3_2) {

        } else {
            temp_f1_6 = temp_f3_2 - temp_f5_2;
            var_f30 += -var_f30 * M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_8038701C * (temp_f1_6 / (temp_f4_2 - temp_f5_2))), (u32) var_r4_2, temp_f1_6));
        }
        break;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) && ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x160), u8 *, 6) == 0)) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0xC0);
        if (temp_f0 < lbl_80387030) {
            var_f30 *= lbl_80386FC8 + ((lbl_80387030 - temp_f0) / lbl_80387030);
        }
    }
    temp_f1_7 = M2C_FIELD(arg0, f32 *, 0xC0);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0xC8);
    if (temp_f0_2 > temp_f1_7) {
        temp_f4_3 = temp_f1_7 / temp_f0_2;
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((temp_f4_3 * (sp8 - temp_f3_3)) + temp_f3_3);
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((temp_f4_3 * (spC - temp_f2_2)) + temp_f2_2);
        temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((temp_f4_3 * (sp10 - temp_f1_8)) + temp_f1_8);
    } else {
        M2C_FIELD(arg0, f32 *, 0x80) = sp8;
        M2C_FIELD(arg0, f32 *, 0x84) = spC;
        M2C_FIELD(arg0, f32 *, 0x88) = sp10;
    }
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (((f32) (s32) ((lbl_80387020 * var_f31) / lbl_80387010) * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x94));
    M2C_FIELD(arg0, f32 *, 0x9C) = var_f30;
    M2C_FIELD(arg0, f32 *, 0xA0) = var_f30;
    M2C_FIELD(arg0, f32 *, 0xA4) = var_f30;
    return 0x43300000U;
}
