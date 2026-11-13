#include "types.h"
extern u32 sp32;
extern u32 sp48;
extern u32 sp3C;
extern u32 sp44;
extern u32 sp38;
extern u32 sp40;

__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern const f32 lbl_80388508;
extern const f32 lbl_8038850C;

u32 fn_8008C92C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 spFC;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    f32 spEC;
    f32 spE8;
    f32 spB8;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp3C;
    f32 sp30;
    f32 sp2C;
    f32 sp24;
    f32 sp20;
    f32 sp14;
    f32 sp10;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f0_10;
    f32 var_f0_11;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f0_9;
    f32 var_f10;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f27;
    f32 var_f28;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f30;
    f32 var_f31;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    f32 var_f3_4;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f4_4;
    f32 var_f5;
    f32 var_f5_2;
    f32 var_f6;
    f32 var_f6_2;
    f32 var_f6_3;
    f32 var_f6_4;
    f32 var_f6_5;
    f32 var_f6_6;
    f32 var_f6_7;
    f32 var_f7;
    f32 var_f7_2;
    f32 var_f7_3;
    f32 var_f8;
    f32 var_f9;
    u32 var_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r8;
    void *temp_r8_2;

    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_f25;
    u32 saved_reg_f24;
    u32 spA4;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 spA8;
    u32 spAC;
    u32 spB0;
    u32 spB4;
    u32 sp34;
    u32 sp64;
    u32 sp68;
    u32 spBC;
    u32 spC0;
    u32 spC4;
    u32 spC8;
    u32 spCC;
    var_r3 = arg0;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x70) = (f64) saved_reg_f25;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x80) = (f64) saved_reg_f24;
    sp20 = lbl_8038850C;
    sp24 = lbl_8038850C;
    sp2C = lbl_80388508;
    switch ((s32) arg6) {                           /* irregular */
    case 0:
        sp8 = 0;
        var_r3 = fn_8008B92C(var_r3, (u32) &spA0, (u32) &sp30, (u32) &sp60, (u32) &sp20, (u32) &sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, M2C_ERROR(/* Read from unset register $f8 */));
        temp_r8 = (u8 *)&lbl_802C0370 + 0x260;
        temp_r4 = (u8 *)&lbl_802C0370 + 0x290;
        temp_r5 = (u8 *)&lbl_802C0370 + 0x278;
        temp_f7 = lbl_80388508 - sp20;
        var_f0 = spA0 * sp20;
        var_f1 = spA4 * sp20;
        var_f2 = spA8 * sp20;
        var_f3 = spAC * sp20;
        var_f4 = spB0 * sp20;
        var_f5 = spB4 * sp20;
        temp_f29 = M2C_FIELD(temp_r5, f32 *, 4);
        temp_f13 = M2C_FIELD(temp_r5, f32 *, 8);
        spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
        spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
        spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
        spF4 = M2C_FIELD(temp_r8, f32 *, 0xC);
        spF8 = M2C_FIELD(temp_r8, f32 *, 0x10);
        spFC = M2C_FIELD(temp_r8, f32 *, 0x14);
        sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
        sp58 = temp_f29;
        sp5C = temp_f13;
        sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
        sp94 = M2C_FIELD(temp_r4, f32 *, 4);
        sp98 = M2C_FIELD(temp_r4, f32 *, 8);
        sp9C = M2C_FIELD(temp_r4, f32 *, 0xC);
        if (temp_f7 > lbl_8038850C) {
            var_f31 = (sp34 * sp20) + (temp_f29 * temp_f7);
            var_f28 = (sp30 * sp20) + (M2C_FIELD(&lbl_802C0370, f32 *, 0x278) * temp_f7);
            var_f27 = (sp38 * sp20) + (temp_f13 * temp_f7);
            var_f0 += spE8 * temp_f7;
            var_f1 += spEC * temp_f7;
            var_f2 += spF0 * temp_f7;
            var_f3 += spF4 * temp_f7;
            var_f4 += spF8 * temp_f7;
            var_f5 += spFC * temp_f7;
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (((var_f27 * var_f27) + ((var_f28 * var_f28) + (var_f31 * var_f31))) == lbl_8038850C) {
                temp_f6 = sp20 + temp_f7;
                var_f28 = sp30 * temp_f6;
                var_f31 = sp34 * temp_f6;
                var_f27 = sp38 * temp_f6;
            }
            temp_f6_2 = (var_f27 * var_f27) + ((var_f28 * var_f28) + (var_f31 * var_f31));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f6_2 == lbl_8038850C) {
                M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
                M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
                M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
            } else {
                temp_f6_3 = (f32) __frsqrte(temp_f6_2);
                M2C_FIELD(arg2, f32 *, 0) = (f32) (var_f28 * temp_f6_3);
                M2C_FIELD(arg2, f32 *, 4) = (f32) (var_f31 * temp_f6_3);
                M2C_FIELD(arg2, f32 *, 8) = (f32) (var_f27 * temp_f6_3);
            }
        } else {
            temp_f6_4 = (sp38 * sp38) + ((sp30 * sp30) + (sp34 * sp34));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f6_4 == lbl_8038850C) {
                M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
                M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
                M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
            } else {
                temp_f7_2 = (f32) __frsqrte(temp_f6_4);
                M2C_FIELD(arg2, f32 *, 0) = (f32) (sp30 * temp_f7_2);
                M2C_FIELD(arg2, f32 *, 4) = (f32) (sp34 * temp_f7_2);
                M2C_FIELD(arg2, f32 *, 8) = (f32) (sp38 * temp_f7_2);
            }
        }
        var_f6 = lbl_8038850C;
        if (var_f0 < var_f6) {

        } else {
            var_f6 = lbl_80388508;
            if (var_f0 > var_f6) {

            } else {
                var_f6 = var_f0;
            }
        }
        var_f0_2 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0) = var_f6;
        if (var_f1 < var_f0_2) {

        } else {
            var_f0_2 = lbl_80388508;
            if (var_f1 > var_f0_2) {

            } else {
                var_f0_2 = var_f1;
            }
        }
        var_f1_2 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 4) = var_f0_2;
        if (var_f2 < var_f1_2) {

        } else {
            var_f1_2 = lbl_80388508;
            if (var_f2 > var_f1_2) {

            } else {
                var_f1_2 = var_f2;
            }
        }
        var_f0_3 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 8) = var_f1_2;
        if (var_f3 < var_f0_3) {

        } else {
            var_f0_3 = lbl_80388508;
            if (var_f3 > var_f0_3) {

            } else {
                var_f0_3 = var_f3;
            }
        }
        var_f1_3 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0xC) = var_f0_3;
        if (var_f4 < var_f1_3) {

        } else {
            var_f1_3 = lbl_80388508;
            if (var_f4 > var_f1_3) {

            } else {
                var_f1_3 = var_f4;
            }
        }
        var_f0_4 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0x10) = var_f1_3;
        if (var_f5 < var_f0_4) {

        } else {
            var_f0_4 = lbl_80388508;
            if (var_f5 > var_f0_4) {

            } else {
                var_f0_4 = var_f5;
            }
        }
        M2C_FIELD(arg1, f32 *, 0x14) = var_f0_4;
        temp_f5 = lbl_80388508 - sp10;
        var_f3_2 = sp60 * sp10;
        var_f6_2 = sp64 * sp10;
        var_f4_2 = sp68 * sp10;
        if (temp_f5 > lbl_8038850C) {
            var_f3_2 += sp90 * temp_f5;
            var_f6_2 += sp94 * temp_f5;
            var_f4_2 += sp98 * temp_f5;
        }
        var_f0_5 = lbl_8038850C;
        if (var_f3_2 < var_f0_5) {

        } else {
            var_f0_5 = lbl_80388508;
            if (var_f3_2 > var_f0_5) {

            } else {
                var_f0_5 = var_f3_2;
            }
        }
        var_f1_4 = lbl_8038850C;
        M2C_FIELD(arg3, f32 *, 0) = var_f0_5;
        if (var_f6_2 < var_f1_4) {

        } else {
            var_f1_4 = lbl_80388508;
            if (var_f6_2 > var_f1_4) {

            } else {
                var_f1_4 = var_f6_2;
            }
        }
        var_f0_6 = lbl_8038850C;
        M2C_FIELD(arg3, f32 *, 4) = var_f1_4;
        if (var_f4_2 < var_f0_6) {

        } else {
            var_f0_6 = lbl_80388508;
            if (var_f4_2 > var_f0_6) {

            } else {
                var_f0_6 = var_f4_2;
            }
        }
        M2C_FIELD(arg3, f32 *, 8) = var_f0_6;
        break;
    case 1:
        sp8 = 1;
        var_r3 = fn_8008B92C(var_r3, (u32) &spB8, (u32) &sp3C, (u32) &sp70, (u32) &sp24, (u32) &sp14, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, M2C_ERROR(/* Read from unset register $f8 */));
        M2C_FIELD(arg1, f32 *, 0) = (f32) (spB8 * sp24);
        M2C_FIELD(arg1, f32 *, 4) = (f32) (spBC * sp24);
        M2C_FIELD(arg1, f32 *, 8) = (f32) (spC0 * sp24);
        M2C_FIELD(arg1, f32 *, 0xC) = (f32) (spC4 * sp24);
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) (spC8 * sp24);
        M2C_FIELD(arg1, f32 *, 0x14) = (f32) (spCC * sp24);
        M2C_FIELD(arg3, f32 *, 0) = (f32) (sp70 * sp14);
        M2C_FIELD(arg3, f32 *, 4) = (f32) (sp74 * sp14);
        M2C_FIELD(arg3, f32 *, 8) = (f32) (sp78 * sp14);
        temp_f0 = (sp44 * sp44) + ((sp3C * sp3C) + (sp40 * sp40));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f0 == lbl_8038850C) {
            M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
            M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
            M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
        } else {
            temp_f1 = (f32) __frsqrte(temp_f0);
            M2C_FIELD(arg2, f32 *, 0) = (f32) (sp3C * temp_f1);
            M2C_FIELD(arg2, f32 *, 4) = (f32) (sp40 * temp_f1);
            M2C_FIELD(arg2, f32 *, 8) = (f32) (sp44 * temp_f1);
        }
        break;
    case -1:
        sp8 = 0;
        temp_f1_2 = M2C_BITWISE(f32, fn_8008B92C(var_r3, (u32) &spA0, (u32) &sp30, (u32) &sp60, (u32) &sp20, (u32) &sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, M2C_ERROR(/* Read from unset register $f8 */)));
        sp8 = 1;
        var_r3 = fn_8008B92C(var_r3, (u32) &spB8, (u32) &sp3C, (u32) &sp70, (u32) &sp24, (u32) &sp14, arg4, arg5, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r8_2 = (u8 *)&lbl_802C0370 + 0x260;
        temp_r4_2 = (u8 *)&lbl_802C0370 + 0x290;
        var_f30 = lbl_8038850C;
        temp_r5_2 = (u8 *)&lbl_802C0370 + 0x278;
        var_f0_7 = spA0 + spB8;
        var_f1_5 = spA4 + spBC;
        var_f2_2 = spA8 + spC0;
        var_f3_3 = spAC + spC4;
        var_f4_3 = spB0 + spC8;
        sp14 = var_f30;
        var_f5_2 = spB4 + spCC;
        sp70 = var_f30;
        sp74 = var_f30;
        sp78 = var_f30;
        spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
        spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
        spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
        spF4 = M2C_FIELD(temp_r8_2, f32 *, 0xC);
        spF8 = M2C_FIELD(temp_r8_2, f32 *, 0x10);
        spFC = M2C_FIELD(temp_r8_2, f32 *, 0x14);
        sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
        sp58 = M2C_FIELD(temp_r5_2, f32 *, 4);
        sp5C = M2C_FIELD(temp_r5_2, f32 *, 8);
        sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
        sp94 = M2C_FIELD(temp_r4_2, f32 *, 4);
        sp98 = M2C_FIELD(temp_r4_2, f32 *, 8);
        sp9C = M2C_FIELD(temp_r4_2, f32 *, 0xC);
        if (var_f0_7 < var_f30) {

        } else {
            var_f30 = lbl_80388508;
            if (var_f0_7 > var_f30) {

            } else {
                var_f30 = var_f0_7;
            }
        }
        var_f6_3 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0) = var_f30;
        if (var_f1_5 < var_f6_3) {

        } else {
            var_f6_3 = lbl_80388508;
            if (var_f1_5 > var_f6_3) {

            } else {
                var_f6_3 = var_f1_5;
            }
        }
        var_f7 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 4) = var_f6_3;
        if (var_f2_2 < var_f7) {

        } else {
            var_f7 = lbl_80388508;
            if (var_f2_2 > var_f7) {

            } else {
                var_f7 = var_f2_2;
            }
        }
        var_f6_4 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 8) = var_f7;
        if (var_f3_3 < var_f6_4) {

        } else {
            var_f6_4 = lbl_80388508;
            if (var_f3_3 > var_f6_4) {

            } else {
                var_f6_4 = var_f3_3;
            }
        }
        var_f7_2 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0xC) = var_f6_4;
        if (var_f4_3 < var_f7_2) {

        } else {
            var_f7_2 = lbl_80388508;
            if (var_f4_3 > var_f7_2) {

            } else {
                var_f7_2 = var_f4_3;
            }
        }
        var_f6_5 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0x10) = var_f7_2;
        if (var_f5_2 < var_f6_5) {

        } else {
            var_f6_5 = lbl_80388508;
            if (var_f5_2 > var_f6_5) {

            } else {
                var_f6_5 = var_f5_2;
            }
        }
        M2C_FIELD(arg1, f32 *, 0x14) = var_f6_5;
        var_f7_3 = (sp34 * sp20) + (sp40 * sp24);
        var_f6_6 = (sp30 * sp20) + (sp3C * sp24);
        var_f8 = (sp38 * sp20) + (sp44 * sp24);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (((var_f8 * var_f8) + ((var_f6_6 * var_f6_6) + (var_f7_3 * var_f7_3))) == lbl_8038850C) {
            temp_f8 = sp20 + sp24;
            var_f6_6 = sp30 * temp_f8;
            var_f7_3 = sp34 * temp_f8;
            var_f8 = sp38 * temp_f8;
        }
        temp_f24 = lbl_80388508 - (sp20 + sp24);
        if (temp_f24 > lbl_8038850C) {
            temp_f28 = lbl_80388508 - temp_f24;
            temp_f26 = (var_f7_3 * temp_f28) + (sp58 * temp_f24);
            temp_f27 = (var_f6_6 * temp_f28) + (sp54 * temp_f24);
            temp_f25 = (var_f8 * temp_f28) + (sp5C * temp_f24);
            var_f0_7 += spE8 * temp_f24;
            var_f1_5 += spEC * temp_f24;
            var_f2_2 += spF0 * temp_f24;
            var_f3_3 += spF4 * temp_f24;
            var_f4_3 += spF8 * temp_f24;
            var_f5_2 += spFC * temp_f24;
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (((temp_f25 * temp_f25) + ((temp_f27 * temp_f27) + (temp_f26 * temp_f26))) == lbl_8038850C) {
                temp_f28_2 = temp_f28 + temp_f24;
                var_f6_6 *= temp_f28_2;
                var_f7_3 *= temp_f28_2;
                var_f8 *= temp_f28_2;
            } else {
                var_f6_6 = temp_f27;
                var_f7_3 = temp_f26;
                var_f8 = temp_f25;
            }
        }
        var_f10 = lbl_8038850C;
        if (var_f0_7 < var_f10) {

        } else {
            var_f10 = lbl_80388508;
            if (var_f0_7 > var_f10) {

            } else {
                var_f10 = var_f0_7;
            }
        }
        var_f9 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0) = var_f10;
        if (var_f1_5 < var_f9) {

        } else {
            var_f9 = lbl_80388508;
            if (var_f1_5 > var_f9) {

            } else {
                var_f9 = var_f1_5;
            }
        }
        var_f0_8 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 4) = var_f9;
        if (var_f2_2 < var_f0_8) {

        } else {
            var_f0_8 = lbl_80388508;
            if (var_f2_2 > var_f0_8) {

            } else {
                var_f0_8 = var_f2_2;
            }
        }
        var_f1_6 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 8) = var_f0_8;
        if (var_f3_3 < var_f1_6) {

        } else {
            var_f1_6 = lbl_80388508;
            if (var_f3_3 > var_f1_6) {

            } else {
                var_f1_6 = var_f3_3;
            }
        }
        var_f0_9 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0xC) = var_f1_6;
        if (var_f4_3 < var_f0_9) {

        } else {
            var_f0_9 = lbl_80388508;
            if (var_f4_3 > var_f0_9) {

            } else {
                var_f0_9 = var_f4_3;
            }
        }
        var_f2_3 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0x10) = var_f0_9;
        if (var_f5_2 < var_f2_3) {

        } else {
            var_f2_3 = lbl_80388508;
            if (var_f5_2 > var_f2_3) {

            } else {
                var_f2_3 = var_f5_2;
            }
        }
        M2C_FIELD(arg1, f32 *, 0x14) = var_f2_3;
        temp_f0_2 = (var_f8 * var_f8) + ((var_f6_6 * var_f6_6) + (var_f7_3 * var_f7_3));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f0_2 == lbl_8038850C) {
            M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
            M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
            M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
        } else {
            temp_f0_3 = (f32) __frsqrte(temp_f0_2);
            M2C_FIELD(arg2, f32 *, 0) = (f32) (var_f6_6 * temp_f0_3);
            M2C_FIELD(arg2, f32 *, 4) = (f32) (var_f7_3 * temp_f0_3);
            M2C_FIELD(arg2, f32 *, 8) = (f32) (var_f8 * temp_f0_3);
        }
        temp_f5_2 = lbl_80388508 - sp10;
        var_f3_4 = sp60 * sp10;
        var_f6_7 = sp64 * sp10;
        var_f4_4 = sp68 * sp10;
        if (temp_f5_2 > lbl_8038850C) {
            var_f3_4 += sp90 * temp_f5_2;
            var_f6_7 += sp94 * temp_f5_2;
            var_f4_4 += sp98 * temp_f5_2;
        }
        var_f0_10 = lbl_8038850C;
        if (var_f3_4 < var_f0_10) {

        } else {
            var_f0_10 = lbl_80388508;
            if (var_f3_4 > var_f0_10) {

            } else {
                var_f0_10 = var_f3_4;
            }
        }
        var_f1_7 = lbl_8038850C;
        M2C_FIELD(arg3, f32 *, 0) = var_f0_10;
        if (var_f6_7 < var_f1_7) {

        } else {
            var_f1_7 = lbl_80388508;
            if (var_f6_7 > var_f1_7) {

            } else {
                var_f1_7 = var_f6_7;
            }
        }
        var_f0_11 = lbl_8038850C;
        M2C_FIELD(arg3, f32 *, 4) = var_f1_7;
        if (var_f4_4 < var_f0_11) {

        } else {
            var_f0_11 = lbl_80388508;
            if (var_f4_4 > var_f0_11) {

            } else {
                var_f0_11 = var_f4_4;
            }
        }
        M2C_FIELD(arg3, f32 *, 8) = var_f0_11;
        break;
    }
    M2C_FIELD(arg3, f32 *, 0xC) = (f32) lbl_80388508;
    return var_r3;
}
