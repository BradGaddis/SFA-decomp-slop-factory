#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215B00;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802DD390;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f64 lbl_8038A5E0;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A5EC;
extern const f32 lbl_8038A5F0;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5F8;
extern const f32 lbl_8038A5FC;
extern f32 lbl_8038A600;
extern f32 lbl_8038A604;
extern f32 lbl_8038A608;
extern const f32 lbl_8038A60C;
extern const f32 lbl_8038A614;

u32 fn_80116490(u32 arg0) {
    s8 sp16C;
    f32 sp168;
    f32 sp164;
    f32 sp160;
    f32 sp15C;
    f32 sp158;
    f32 sp154;
    f32 sp150;
    u32 sp14C;
    u32 sp148;
    s16 sp118;
    u8 sp116;
    s16 sp114;
    s32 sp110;
    s8 sp10C;
    f32 spFC;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    u32 spEC;
    M2C_UNK spC8;
    M2C_UNK sp94;
    M2C_UNK sp70;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s16 sp24;
    s16 sp22;
    s16 sp20;
    M2C_UNK sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f31;
    f32 var_f5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s8 temp_r30;
    u32 *var_r4;
    u32 *var_r4_2;
    u32 *var_r5;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r0_3;
    u8 temp_r7;
    u8 var_r29;
    u8 var_r3;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_ret;

    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x1C) = (s32) saved_reg_r29;
    var_r3 = M2C_FIELD(arg0, u8 *, 0xF4);
    if (var_r3 & 0x40) {
        if (var_r3 & 0x20) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                var_r29 = M2C_FIELD(arg0, u8 *, 0xF5);
            } else {
                var_r29 = M2C_FIELD(arg0, u8 *, 0x12C);
            }
            temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0x12D);
            fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, (u32) temp_r30, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            sp114 = (s16) temp_r30;
            spEC = arg0;
            sp110 = 0xF70;
            sp10C = 1;
            sp116 = var_r29;
            spF0 = M2C_FIELD(arg0, f32 *, 0x80);
            spF4 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
            spF8 = temp_f1;
            spFC = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r30 * 0x28)), s16 *, 6);
            if (fn_80025264((u32) &spEC, temp_f1) == 0) {
                sp118 = -1;
                sp148 = 0U;
                fn_80065284((u32) &spF0, (u32) &sp118, arg0, 0x1FFU, spFC);
                if (sp148 != 0U) {
                    sp14C = sp148;
                    sp154 = sp12C;
                    sp158 = sp130;
                    sp15C = sp134;
                    sp160 = sp120;
                    sp164 = sp124;
                    sp168 = sp128;
                    sp150 = sp144;
                    sp16C = (s8) sp11E;
                    fn_80025960((u32) &spEC, (u32) &sp14C);
                }
            }
            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) & 0xFFFFFFCF);
            var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x104);
            if ((s32) var_r3 >= 0) {
                var_r3 = fn_80091020((u32) var_r3, lbl_8038A5D8);
                M2C_FIELD(arg0, s32 *, 0x104) = -1;
            }
            goto block_85;
        }
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xF0) > lbl_8038A5E8) {
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        goto block_85;
    }
    sp60 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x120);
    sp64 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x124);
    sp68 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x128);
    fn_80123F20(arg0 + 0x90, (u32) &sp60);
    if (!(M2C_FIELD(arg0, u8 *, 0xF4) & 1)) {
        var_r4 = M2C_FIELD(arg0, u32 **, 0x108);
        if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x10C))) {

        } else {
            var_r4 = NULL;
        }
        if ((var_r4 != NULL) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((M2C_FIELD(arg0, f32 *, 0x100) == lbl_8038A5D8) == 0))) {
            temp_r7 = M2C_FIELD(arg0, u8 *, 0x12C);
            if ((s8) temp_r7 > 4) {
                var_r0 = 0U;
            } else {
                temp_r3 = (u8 *)&lbl_8029A8B0 + ((s8) temp_r7 * 0x98);
                if (M2C_FIELD(temp_r3, s32 *, 0x10) & 0x100) {
                    var_r0 = 1U;
                } else {
                    var_f5 = (f32) M2C_FIELD(temp_r3, s16 *, 0x5C) * lbl_8038A5F0;
                    if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) temp_r7 * 7)), u8 *, 0x122) != 0) {
                        var_f5 *= lbl_8038A5EC;
                    }
                    M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) - (s32) (lbl_8038A5F4 * ((lbl_8038A5F8 * ((f32) M2C_FIELD(temp_r3, s16 *, 0x5A) * lbl_8038A5F0) * lbl_80385B00) / lbl_8038A5FC)));
                    temp_r3_2 = (s32) (lbl_8038A5F4 * ((lbl_8038A5F8 * var_f5 * lbl_80385B00) / lbl_8038A5FC));
                    if ((temp_r3_2 > 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1BD) == 0)) {
                        temp_r0 = M2C_FIELD(arg0, s32 *, 0x90);
                        if (temp_r0 > -0x3800) {
                            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0 - temp_r3_2);
                        }
                    } else if (temp_r3_2 < 0) {
                        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x90);
                        if (temp_r0_2 < 0x3800) {
                            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0_2 - temp_r3_2);
                        }
                    }
                    sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                    sp12 = (s16) M2C_FIELD(arg0, u32 *, 0x94);
                    sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                    temp_f1_2 = M2C_BITWISE(f32, fn_8001295C((u32) &sp70, (u32) &sp10, 0U));
                    sp28 = M2C_FIELD(&lbl_80215B00, f32 *, 0);
                    sp2C = M2C_FIELD(&lbl_80215B00, f32 *, 4);
                    sp30 = M2C_FIELD(&lbl_80215B00, f32 *, 8);
                    fn_800131C4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */));
                    var_r0 = 0U;
                    M2C_FIELD(arg0, f32 *, 0x120) = sp28;
                    M2C_FIELD(arg0, f32 *, 0x124) = sp2C;
                    M2C_FIELD(arg0, f32 *, 0x128) = sp30;
                }
            }
            if (var_r0 != 0U) {
                goto block_34;
            }
            var_r4_2 = M2C_FIELD(arg0, u32 **, 0x108);
            if ((var_r4_2 != NULL) && ((u32) *var_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 0x10C))) {

            } else {
                var_r4_2 = NULL;
            }
            var_r5 = M2C_FIELD(var_r4_2, u32 **, 0x38C);
            if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(var_r4_2, u32 *, 0x390))) {

            } else {
                var_r5 = NULL;
            }
            if ((var_r5 == NULL) || ((s16) M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x12C) * 0x48)), s16 *, 0x18) == 0)) {
                M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 1);
                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A600;
            } else {
                temp_ret = fn_8005751C();
                temp_r3_3 = temp_ret;
                temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                if ((temp_f1_3 > M2C_FIELD(temp_r3_3, f32 *, 8)) || (fn_8006F280(arg0 + 0x80, 0U, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */)) < 0)) {
                    var_r0_2 = 0U;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 4) {
                    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x80);
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (lbl_8038A604 == ((temp_f1_4 * temp_f1_4) + (temp_f2 * temp_f2))) {
                        var_r0_2 = 1U;
                    } else if (M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_3, f32 *, 0x10)) {
                        var_r0_2 = 0U;
                    } else if (M2C_FIELD(arg0, f32 *, 0x84) < M2C_BITWISE(f32, fn_80076554(0U, temp_f1_4, temp_f2))) {
                        var_r0_2 = 0U;
                    } else {
                        goto block_63;
                    }
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0xA) {
                    if ((M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_3, f32 *, 0x18)) || (M2C_FIELD(arg0, f32 *, 0x84) < M2C_BITWISE(f32, fn_80076554(0U, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88))))) {
                        var_r0_2 = 0U;
                    } else {
                        goto block_63;
                    }
                } else if ((M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_3, f32 *, 0x10)) || (M2C_FIELD(arg0, f32 *, 0x84) < M2C_BITWISE(f32, fn_80076554(0U, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88))))) {
                    var_r0_2 = 0U;
                } else {
block_63:
                    var_r0_2 = 1U;
                }
                if (var_r0_2 == 0U) {
                    M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 1);
                    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
                    fn_80043144((u32) (s8) M2C_FIELD(arg0, u8 *, 0x12C), arg0);
                }
            }
        } else {
block_34:
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x60);
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x84) == M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) -((lbl_8038A5F4 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x90));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x90) > 0) {
                M2C_FIELD(arg0, u8 *, 0x1BD) = 1U;
            } else {
                M2C_FIELD(arg0, u8 *, 0x1BD) = 0U;
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x90) < -0x3800) {
                M2C_FIELD(arg0, s32 *, 0x90) = -0x3800;
            }
        }
        sp20 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
        sp22 = (s16) M2C_FIELD(arg0, u32 *, 0x94);
        sp24 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
        temp_f1_5 = M2C_BITWISE(f32, fn_8001295C((u32) &spC8, (u32) &sp20, 0U));
        sp4C = M2C_FIELD(&lbl_80215B00, f32 *, 0);
        sp50 = M2C_FIELD(&lbl_80215B00, f32 *, 4);
        sp54 = M2C_FIELD(&lbl_80215B00, f32 *, 8);
        fn_800131C4(temp_f1_5, M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(arg0, f32 *, 0x120) = sp4C;
        M2C_FIELD(arg0, f32 *, 0x124) = sp50;
        M2C_FIELD(arg0, f32 *, 0x128) = sp54;
        sp60 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x120);
        sp64 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x124);
        sp68 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x128);
        fn_80123F20(arg0 + 0x90, (u32) &sp60);
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x110) * lbl_80385B08;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x124) * temp_f4;
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x128) * temp_f4;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + (M2C_FIELD(arg0, f32 *, 0x120) * temp_f4));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f2_2);
    if (M2C_FIELD(arg0, u8 *, 0x1BC) & 1) {
        sp34 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x1B0);
        sp38 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x1B4);
        temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x88);
        sp3C = temp_f1_6 - M2C_FIELD(arg0, f32 *, 0x1B8);
        var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_6, temp_f2_2, temp_f3, temp_f4));
        fn_8015E904(&sp34, &sp34);
        if (var_f31 < lbl_8038A608) {
            var_f31 = lbl_8038A608;
        }
        temp_f1_7 = M2C_BITWISE(f32, fn_80063274(arg0 + 0x1B0, (u32) &sp34, arg0 + 0x130, arg0, 0x10U, lbl_8038A5E8, var_f31));
        if (temp_f1_7 > lbl_8038A5D8) {
            var_r0_3 = 1U;
            temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x138) * temp_f1_7;
            sp34 = temp_f2_3;
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x13C) * temp_f1_7;
            sp38 = temp_f0;
            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x140) * temp_f1_7;
            sp3C = temp_f0_2;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f2_3);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f0);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_2);
        } else {
            M2C_FIELD(&lbl_802DD390, s16 *, 0x28) = 0xB;
            M2C_FIELD(&lbl_802DD390, s8 *, 0x2A) = 6;
            M2C_FIELD(&lbl_802DD390, s32 *, 0x24) = 0x170;
            M2C_FIELD(&lbl_802DD390, u32 *, 0) = arg0;
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x1B0);
            M2C_FIELD(&lbl_802DD390, f32 *, 4) = temp_f0_3;
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x1B4);
            M2C_FIELD(&lbl_802DD390, f32 *, 8) = temp_f3_2;
            temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x1B8);
            M2C_FIELD(&lbl_802DD390, f32 *, 0xC) = temp_f4_2;
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x80);
            temp_f0_4 = temp_f1_8 - temp_f0_3;
            sp34 = temp_f0_4;
            temp_f1_9 = temp_f1_8 + temp_f0_4;
            temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f0_5 = temp_f2_4 - temp_f3_2;
            sp38 = temp_f0_5;
            temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x88);
            temp_f2_5 = temp_f3_3 - temp_f4_2;
            M2C_FIELD(&lbl_802DD390, f32 *, 0x14) = (f32) (temp_f2_4 + temp_f0_5);
            M2C_FIELD(&lbl_802DD390, f32 *, 0x10) = temp_f1_9;
            sp3C = temp_f2_5;
            M2C_FIELD(&lbl_802DD390, f32 *, 0x18) = (f32) (temp_f3_3 + temp_f2_5);
            if (fn_80024FD4((u32) &lbl_802DD390, 0x1000U, temp_f1_9) != 0) {
                var_r0_3 = 1U;
            } else {
                sp40 = M2C_FIELD(arg0, f32 *, 0x70);
                sp44 = M2C_FIELD(arg0, f32 *, 0x74);
                sp48 = M2C_FIELD(arg0, f32 *, 0x78);
                temp_f31 = lbl_8038A60C * (f32) *((u8 *)&lbl_802A3050 + ((s8) M2C_FIELD(arg0, u8 *, 0x12D) * 0x28));
                sp44 = M2C_BITWISE(f32, fn_80066520((u32) &sp40, (u32) &sp94, 0U, 0x7FFU, (f32) lbl_8038A5E0));
                fn_800CB6B0((u32) &sp18, arg0 + 0x164, arg0, (u32) &sp40, (u32) sp9A, ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1, 1U, 0U, temp_f31, lbl_8038A614, M2C_FIELD(arg0, f32 *, 0x74), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                var_r0_3 = 0U;
            }
        }
        if (var_r0_3 != 0U) {
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x60);
        }
        M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    }
    M2C_FIELD(arg0, u8 *, 0x1BC) = (u8) (M2C_FIELD(arg0, u8 *, 0x1BC) + 1);
    temp_f1_10 = M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (temp_f1_10 - lbl_80385B08);
    M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) + 0x8000);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) * -1);
    fn_8008C92C(arg0 + 0x80, arg0 + 0x180, arg0 + 0x198, arg0 + 0x170, arg0, 6U, 0U, temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    var_r3 = fn_800FE798((u32) (s8) M2C_FIELD(arg0, u8 *, 0x12C), M2C_FIELD(arg0, u32 *, 0x94), M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
block_85:
    if (M2C_FIELD(arg0, u8 *, 0xF4) & 1) {
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xF0) > lbl_8038A5D4) {
            var_r3 = M2C_FIELD(arg0, u8 *, 0xF4);
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (var_r3 & ~0x11);
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x40);
        }
    }
    return (u32) var_r3;
}
