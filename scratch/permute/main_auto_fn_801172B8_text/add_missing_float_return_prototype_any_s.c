#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern f32 lbl_8038A5CC;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern f32 lbl_8038A5E8;
extern f32 lbl_8038A5EC;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A618;
extern const f32 lbl_8038A61C;
extern const f32 lbl_8038A620;

u32 fn_801172B8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s8 sp154;
    f32 sp150;
    f32 sp14C;
    f32 sp148;
    f32 sp144;
    f32 sp140;
    f32 sp13C;
    f32 sp138;
    u32 sp134;
    u32 sp130;
    s16 sp100;
    s8 spFE;
    s16 spFC;
    s32 spF8;
    s8 spF4;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    u32 spD4;
    s8 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    u32 spB0;
    u32 spAC;
    s16 sp7C;
    s8 sp7A;
    s16 sp78;
    s32 sp74;
    s8 sp70;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    u32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f27;
    s16 temp_r5;
    s32 var_r26;
    s32 var_r27_2;
    s8 temp_r26;
    s8 temp_r26_2;
    s8 temp_r27;
    s8 temp_r27_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 var_r26_2;
    u32 var_r27;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 sp114;
    u32 sp118;
    u32 sp11C;
    u32 sp108;
    u32 saved_reg_lr;
    u32 sp10C;
    u32 sp110;
    u32 sp12C;
    u32 sp106;
    u32 sp90;
    u32 sp94;
    u32 sp98;
    u32 sp84;
    u32 sp88;
    u32 sp8C;
    u32 spA8;
    u32 sp82;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    fn_8011591C(arg0 + 0x100, arg0 + 0x90);
    temp_r5 = *((u8 *)&lbl_802A3050 + ((s8) M2C_FIELD(arg0, u8 *, 0xEF) * 0x28));
    sp40 = M2C_FIELD(arg0, f32 *, 0x100) * (lbl_80385B08 * ((f32) temp_r5 / lbl_8038A5CC));
    sp44 = M2C_FIELD(arg0, f32 *, 0x104) * (lbl_80385B08 * ((f32) temp_r5 / lbl_8038A5CC));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x108) * (lbl_80385B08 * ((f32) temp_r5 / lbl_8038A5CC));
    sp48 = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) -((lbl_8038A5E8 * (lbl_8038A5E8 * (lbl_8038A618 * lbl_80385B08 * lbl_80385B08))) - M2C_FIELD(arg0, f32 *, 0x114));
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110) + sp40;
    sp40 = temp_f3;
    sp44 += M2C_FIELD(arg0, f32 *, 0x114);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x118) + temp_f0;
    sp48 = temp_f0_2;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + sp44);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_2);
    fn_8015E904(arg0 + 0x100, &sp40);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (M2C_FIELD(arg0, f32 *, 0xE4) - lbl_80385B08);
    if ((u16) M2C_FIELD(arg0, u16 *, 8) >= 0x30U) {
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_8038A5D8;
    }
    temp_f31 = lbl_8038A5D8;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xE4) == temp_f31) {
        temp_f30 = lbl_8038A5EC;
        temp_f28 = lbl_8038A61C;
        var_r27 = -0x3800U;
        var_r26 = 0;
        do {
            sp3C = temp_f31;
            sp34 = temp_f31;
            sp38 = temp_f30;
            temp_ret = fn_8015EDF0((f32) fn_8015F430() / temp_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015EFD0(var_r27, (u32) (u64) temp_ret, M2C_BITWISE(f32, temp_ret));
            temp_f1 = M2C_BITWISE(f32, temp_ret_2);
            temp_f1_2 = M2C_BITWISE(f32, fn_8015F068(var_r27, (u32) (u64) temp_ret_2, temp_f1));
            temp_f3_2 = sp3C * temp_f1_2;
            sp2C = sp38;
            sp28 = (sp34 * temp_f1) - temp_f3_2;
            sp30 = (sp34 * temp_f1_2) + (sp3C * temp_f1);
            fn_8015E904(&sp28, &sp28);
            var_r27 += 0x700;
            if ((s32) var_r27 >= 0x10000) {
                var_r27 += 0xFFFF0000;
            }
            temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x140U);
            if (temp_r3 != 0) {
                M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
                M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x34) | 0x80);
                M2C_FIELD(temp_r3, s8 *, 0xFC) = (s8) (var_r26 & 1);
                fn_80118864(temp_r3, arg0 + 0x80, (u32) &sp28, (u32) (s8) M2C_FIELD(arg0, u8 *, 0xEE), (u32) (s8) M2C_FIELD(arg0, u8 *, 0xEF), lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
            var_r26 += 1;
        } while (var_r26 < 0x10);
        temp_r27 = (s8) M2C_FIELD(arg0, u8 *, 0xEE);
        temp_r26 = (s8) M2C_FIELD(arg0, u8 *, 0xEF);
        fn_8009145C(0x81U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
        fn_800CDEF4(0U, (u32) temp_r26, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        spD4 = arg0;
        spF8 = 0xF70;
        spFC = (s16) temp_r26;
        spF4 = 1;
        spFE = temp_r27;
        spD8 = M2C_FIELD(arg0, f32 *, 0x80);
        spDC = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x88);
        spE0 = temp_f1_3;
        spE4 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r26 * 0x28)), s16 *, 6);
        if (fn_80025264((u32) &spD4, temp_f1_3) == 0) {
            sp100 = -1;
            sp130 = 0U;
            fn_80065284((u32) &spD8, (u32) &sp100, arg0, 0x1FFU, spE4);
            if (sp130 != 0U) {
                sp134 = sp130;
                sp13C = sp114;
                sp140 = sp118;
                sp144 = sp11C;
                sp148 = sp108;
                sp14C = sp10C;
                sp150 = sp110;
                sp138 = sp12C;
                sp154 = (s8) sp106;
                fn_80025960((u32) &spD4, (u32) &sp134);
            }
        }
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + lbl_80385B08);
    var_f1 = M2C_FIELD(arg0, f32 *, 0xE8);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f1 == lbl_8038A620) {
        temp_f27 = lbl_8038A5EC;
        temp_f29 = lbl_8038A61C;
        var_r26_2 = -0x3800U;
        var_r27_2 = 0;
        do {
            sp24 = temp_f31;
            sp1C = temp_f31;
            sp20 = temp_f27;
            temp_ret_3 = fn_8015EDF0((f32) fn_8015F430() / temp_f29, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            temp_ret_4 = fn_8015EFD0(var_r26_2, (u32) (u64) temp_ret_3, M2C_BITWISE(f32, temp_ret_3));
            temp_f1_4 = M2C_BITWISE(f32, temp_ret_4);
            temp_f1_5 = M2C_BITWISE(f32, fn_8015F068(var_r26_2, (u32) (u64) temp_ret_4, temp_f1_4));
            temp_f3_3 = sp24 * temp_f1_5;
            sp14 = sp20;
            sp10 = (sp1C * temp_f1_4) - temp_f3_3;
            sp18 = (sp1C * temp_f1_5) + (sp24 * temp_f1_4);
            fn_8015E904(&sp10, &sp10);
            var_r26_2 += 0x700;
            if ((s32) var_r26_2 >= 0x10000) {
                var_r26_2 += 0xFFFF0000;
            }
            temp_ret_5 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x140U);
            var_f1 = M2C_BITWISE(f32, temp_ret_5);
            temp_r3_2 = temp_ret_5;
            if (temp_r3_2 != 0) {
                M2C_FIELD(temp_r3_2, s32 *, 0x34) = 0;
                M2C_FIELD(temp_r3_2, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x34) | 0x80);
                M2C_FIELD(temp_r3_2, s8 *, 0xFC) = (s8) (var_r27_2 & 1);
                var_f1 = M2C_BITWISE(f32, fn_80118864(temp_r3_2, arg0 + 0x80, (u32) &sp10, (u32) (s8) M2C_FIELD(arg0, u8 *, 0xEE), (u32) (s8) M2C_FIELD(arg0, u8 *, 0xEF), lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            }
            var_r27_2 += 1;
        } while (var_r27_2 < 0x10);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
    }
    if (M2C_FIELD(arg0, u8 *, 0x17C) & 1) {
        sp40 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x170);
        sp44 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x174);
        temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x88);
        sp48 = temp_f1_6 - M2C_FIELD(arg0, f32 *, 0x178);
        var_f27 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        fn_8015E904(&sp40, &sp40);
        if (var_f27 < lbl_8038A608) {
            var_f27 = lbl_8038A608;
        }
        var_f1 = M2C_BITWISE(f32, fn_80063274(arg0 + 0x170, (u32) &sp40, arg0 + 0x180, arg0, 0x10U, lbl_8038A5D4, var_f27));
        if ((lbl_8038A5D8 < var_f1) != 0) {
            temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x188) * var_f1;
            sp40 = temp_f3_4;
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x18C) * var_f1;
            sp44 = temp_f0_3;
            temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x190) * var_f1;
            sp48 = temp_f0_4;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3_4);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f0_3);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_4);
            temp_r27_2 = (s8) M2C_FIELD(arg0, u8 *, 0xEE);
            temp_r26_2 = (s8) M2C_FIELD(arg0, u8 *, 0xEF);
            fn_8009145C(0x81U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, (u32) temp_r26_2, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            sp50 = arg0;
            sp74 = 0xF70;
            sp78 = (s16) temp_r26_2;
            sp70 = 1;
            sp7A = temp_r27_2;
            sp54 = M2C_FIELD(arg0, f32 *, 0x80);
            sp58 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x88);
            sp5C = temp_f1_7;
            sp60 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r26_2 * 0x28)), s16 *, 6);
            temp_ret_6 = fn_80025264((u32) &sp50, temp_f1_7);
            var_f1_2 = M2C_BITWISE(f32, temp_ret_6);
            if (temp_ret_6 == 0) {
                sp7C = -1;
                spAC = 0U;
                var_f1_2 = M2C_BITWISE(f32, fn_80065284((u32) &sp54, (u32) &sp7C, arg0, 0x1FFU, sp60));
                if (spAC != 0U) {
                    spB0 = spAC;
                    spB8 = sp90;
                    spBC = sp94;
                    spC0 = sp98;
                    spC4 = sp84;
                    spC8 = sp88;
                    spCC = sp8C;
                    spB4 = spA8;
                    spD0 = (s8) sp82;
                    var_f1_2 = M2C_BITWISE(f32, fn_80025960((u32) &sp50, (u32) &spB0));
                }
            }
            fn_801186A8(arg0, arg0 + 0x80, 0x10U, -2U, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */));
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        goto block_30;
    }
block_30:
    M2C_FIELD(arg0, u8 *, 0x17C) = (u8) (M2C_FIELD(arg0, u8 *, 0x17C) + 1);
    return fn_8008C92C(arg0 + 0x80, arg0 + 0x1D0, arg0 + 0x1E8, arg0 + 0x1C0, 0U, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
}
