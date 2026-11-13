#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern const f32 lbl_80388508;
extern const f32 lbl_8038850C;

    extern M2C_UNK arg_sp9C;
    extern M2C_UNK arg_sp8;
    extern M2C_UNK arg_sp2C;
u32 fn_8008C92C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp20, f32 arg_sp24, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp54, f32 arg_sp58, f32 arg_sp5C, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68, f32 arg_sp70, f32 arg_sp74, f32 arg_sp78, f32 arg_sp90, f32 arg_sp94, f32 arg_sp98, f32 arg_spA0, f32 arg_spA4, f32 arg_spA8, f32 arg_spAC, f32 arg_spB0, f32 arg_spB4, f32 arg_spB8, f32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8, f32 arg_spCC, f32 arg_spE8, f32 arg_spEC, f32 arg_spF0, f32 arg_spF4, f32 arg_spF8, f32 arg_spFC) {
    void *self = arg_sp0;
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

    u8 *sp;
    u32 saved_reg_f24;
    u32 saved_reg_f25;
    u32 saved_reg_f26;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *((s32 *) &var_r3) = arg0;
    *(sp + (-0x1A0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(sp, f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(sp, f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(sp, f64 *, -0x70) = (f64) saved_reg_f25;
    M2C_FIELD(sp, f64 *, -0x80) = (f64) saved_reg_f24;
    arg_sp20 = lbl_8038850C;
    arg_sp24 = lbl_8038850C;
    arg_sp2C = lbl_80388508;
    if ((s32) arg6 != 0) {
        if ((s32) arg6 < 0) {
            if ((s32) arg6 < -1) {

            } else {
                arg_sp8 = 0;
                temp_f1 = M2C_BITWISE(f32, fn_8008B92C(var_r3, (u32) &arg_spA0, (u32) &arg_sp30, (u32) &arg_sp60, (u32) &arg_sp20, (u32) &arg_sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0)));
                arg_sp8 = 1;
                var_r3 = fn_8008B92C(var_r3, (u32) &arg_spB8, (u32) &arg_sp3C, (u32) &arg_sp70, (u32) &arg_sp24, (u32) &arg_sp14, arg4, arg5, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_r8 = (u8 *)&lbl_802C0370 + 0x260;
                temp_r4 = (u8 *)&lbl_802C0370 + 0x290;
                var_f30 = lbl_8038850C;
                temp_r5 = (u8 *)&lbl_802C0370 + 0x278;
                var_f0 = arg_spA0 + arg_spB8;
                var_f1 = arg_spA4 + arg_spBC;
                var_f2 = arg_spA8 + arg_spC0;
                var_f3 = arg_spAC + arg_spC4;
                var_f4 = arg_spB0 + arg_spC8;
                arg_sp14 = var_f30;
                var_f5 = arg_spB4 + arg_spCC;
                arg_sp70 = var_f30;
                arg_sp74 = var_f30;
                arg_sp78 = var_f30;
                arg_spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
                arg_spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
                arg_spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
                arg_spF4 = M2C_FIELD(temp_r8, f32 *, 0xC);
                arg_spF8 = M2C_FIELD(temp_r8, f32 *, 0x10);
                arg_spFC = M2C_FIELD(temp_r8, f32 *, 0x14);
                arg_sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
                arg_sp58 = M2C_FIELD(temp_r5, f32 *, 4);
                arg_sp5C = M2C_FIELD(temp_r5, f32 *, 8);
                arg_sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
                arg_sp94 = M2C_FIELD(temp_r4, f32 *, 4);
                arg_sp98 = M2C_FIELD(temp_r4, f32 *, 8);
                arg_sp9C = M2C_FIELD(temp_r4, f32 *, 0xC);
                if ((var_f0 < var_f30) != 0) {

                } else {
                    var_f30 = lbl_80388508;
                    if (var_f0 > var_f30) {

                    } else {
                        var_f30 = var_f0;
                    }
                }
                var_f6 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0) = var_f30;
                if (var_f1 < var_f6) {

                } else {
                    var_f6 = lbl_80388508;
                    if (var_f1 > var_f6) {

                    } else {
                        var_f6 = var_f1;
                    }
                }
                var_f7 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 4) = var_f6;
                if (var_f2 < var_f7) {

                } else {
                    var_f7 = lbl_80388508;
                    if (var_f2 > var_f7) {

                    } else {
                        var_f7 = var_f2;
                    }
                }
                var_f6_2 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 8) = var_f7;
                if (var_f3 < var_f6_2) {

                } else {
                    var_f6_2 = lbl_80388508;
                    if (var_f6_2 < var_f3) {

                    } else {
                        var_f6_2 = var_f3;
                    }
                }
                var_f7_2 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0xC) = var_f6_2;
                if (var_f4 < var_f7_2) {

                } else {
                    var_f7_2 = lbl_80388508;
                    if (var_f4 > var_f7_2) {

                    } else {
                        var_f7_2 = var_f4;
                    }
                }
                var_f6_3 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0x10) = var_f7_2;
                if (var_f5 < var_f6_3) {

                } else {
                    var_f6_3 = lbl_80388508;
                    if (var_f5 > var_f6_3) {

                    } else {
                        var_f6_3 = var_f5;
                    }
                }
                M2C_FIELD(arg1, f32 *, 0x14) = var_f6_3;
                var_f7_3 = (arg_sp34 * arg_sp20) + (arg_sp40 * arg_sp24);
                var_f6_4 = (arg_sp30 * arg_sp20) + (arg_sp3C * arg_sp24);
                var_f8 = (arg_sp38 * arg_sp20) + (arg_sp44 * arg_sp24);
                ((s32)0);
                if (((var_f8 * var_f8) + ((var_f6_4 * var_f6_4) + (var_f7_3 * var_f7_3))) == lbl_8038850C) {
                    temp_f8 = arg_sp20 + arg_sp24;
                    var_f6_4 = arg_sp30 * temp_f8;
                    var_f7_3 = arg_sp34 * temp_f8;
                    var_f8 = arg_sp38 * temp_f8;
                }
                temp_f24 = lbl_80388508 - (arg_sp20 + arg_sp24);
                if (temp_f24 > lbl_8038850C) {
                    temp_f28 = lbl_80388508 - temp_f24;
                    temp_f26 = (var_f7_3 * temp_f28) + (arg_sp58 * temp_f24);
                    temp_f27 = (var_f6_4 * temp_f28) + (arg_sp54 * temp_f24);
                    temp_f25 = (var_f8 * temp_f28) + (arg_sp5C * temp_f24);
                    var_f0 += arg_spE8 * temp_f24;
                    var_f1 += arg_spEC * temp_f24;
                    var_f2 += arg_spF0 * temp_f24;
                    var_f3 += arg_spF4 * temp_f24;
                    var_f4 += arg_spF8 * temp_f24;
                    var_f5 += arg_spFC * temp_f24;
                    ((s32)0);
                    if (((temp_f25 * temp_f25) + ((temp_f27 * temp_f27) + (temp_f26 * temp_f26))) == lbl_8038850C) {
                        temp_f28_2 = temp_f28 + temp_f24;
                        var_f6_4 *= temp_f28_2;
                        var_f7_3 *= temp_f28_2;
                        var_f8 *= temp_f28_2;
                    } else {
                        var_f6_4 = temp_f27;
                        var_f7_3 = temp_f26;
                        var_f8 = temp_f25;
                    }
                }
                var_f10 = lbl_8038850C;
                if (var_f0 < var_f10) {

                } else {
                    var_f10 = lbl_80388508;
                    if (var_f0 > var_f10) {

                    } else {
                        var_f10 = var_f0;
                    }
                }
                var_f9 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0) = var_f10;
                if (var_f1 < var_f9) {

                } else {
                    var_f9 = lbl_80388508;
                    if (var_f1 > var_f9) {

                    } else {
                        var_f9 = var_f1;
                    }
                }
                var_f0_2 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 4) = var_f9;
                if (var_f2 < var_f0_2) {

                } else {
                    var_f0_2 = lbl_80388508;
                    if (var_f2 > var_f0_2) {

                    } else {
                        var_f0_2 = var_f2;
                    }
                }
                var_f1_2 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 8) = var_f0_2;
                if (var_f1_2 > var_f3) {

                } else {
                    var_f1_2 = lbl_80388508;
                    if (var_f3 > var_f1_2) {

                    } else {
                        var_f1_2 = var_f3;
                    }
                }
                var_f0_3 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0xC) = var_f1_2;
                if (var_f4 < var_f0_3) {

                } else {
                    var_f0_3 = lbl_80388508;
                    if (var_f0_3 < var_f4) {

                    } else {
                        var_f0_3 = var_f4;
                    }
                }
                var_f2_2 = lbl_8038850C;
                M2C_FIELD(arg1, f32 *, 0x10) = var_f0_3;
                if (var_f5 < var_f2_2) {

                } else {
                    var_f2_2 = lbl_80388508;
                    if (var_f5 > var_f2_2) {

                    } else {
                        var_f2_2 = var_f5;
                    }
                }
                M2C_FIELD(arg1, f32 *, 0x14) = var_f2_2;
                temp_f0 = (var_f8 * var_f8) + ((var_f6_4 * var_f6_4) + (var_f7_3 * var_f7_3));
                ((s32)0);
                if (temp_f0 == lbl_8038850C) {
                    M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
                    M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
                    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
                } else {
                    temp_f0_2 = (f32) __frsqrte(temp_f0);
                    M2C_FIELD(arg2, f32 *, 0) = (f32) (var_f6_4 * temp_f0_2);
                    M2C_FIELD(arg2, f32 *, 4) = (f32) (var_f7_3 * temp_f0_2);
                    M2C_FIELD(arg2, f32 *, 8) = (f32) (var_f8 * temp_f0_2);
                }
                temp_f5 = lbl_80388508 - arg_sp10;
                var_f3_2 = arg_sp60 * arg_sp10;
                var_f6_5 = arg_sp64 * arg_sp10;
                var_f4_2 = arg_sp68 * arg_sp10;
                if (temp_f5 > lbl_8038850C) {
                    var_f3_2 += arg_sp90 * temp_f5;
                    var_f6_5 += arg_sp94 * temp_f5;
                    var_f4_2 += arg_sp98 * temp_f5;
                }
                var_f0_4 = lbl_8038850C;
                if (var_f3_2 < var_f0_4) {

                } else {
                    var_f0_4 = lbl_80388508;
                    if (var_f3_2 > var_f0_4) {

                    } else {
                        var_f0_4 = var_f3_2;
                    }
                }
                var_f1_3 = lbl_8038850C;
                M2C_FIELD(arg3, f32 *, 0) = var_f0_4;
                if (var_f6_5 < var_f1_3) {

                } else {
                    var_f1_3 = lbl_80388508;
                    if (var_f6_5 > var_f1_3) {

                    } else {
                        var_f1_3 = var_f6_5;
                    }
                }
                var_f0_5 = lbl_8038850C;
                M2C_FIELD(arg3, f32 *, 4) = var_f1_3;
                if (var_f4_2 < var_f0_5) {

                } else {
                    var_f0_5 = lbl_80388508;
                    if (var_f4_2 > var_f0_5) {

                    } else {
                        var_f0_5 = var_f4_2;
                    }
                }
                M2C_FIELD(arg3, f32 *, 8) = var_f0_5;
            }
        } else if ((s32) arg6 < 2) {
            arg_sp8 = 1;
            var_r3 = fn_8008B92C(var_r3, (u32) &arg_spB8, (u32) &arg_sp3C, (u32) &arg_sp70, (u32) &arg_sp24, (u32) &arg_sp14, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0));
            M2C_FIELD(arg1, f32 *, 0) = (f32) (arg_spB8 * arg_sp24);
            M2C_FIELD(arg1, f32 *, 4) = (f32) (arg_spBC * arg_sp24);
            M2C_FIELD(arg1, f32 *, 8) = (f32) (arg_spC0 * arg_sp24);
            M2C_FIELD(arg1, f32 *, 0xC) = (f32) (arg_spC4 * arg_sp24);
            M2C_FIELD(arg1, f32 *, 0x10) = (f32) (arg_spC8 * arg_sp24);
            M2C_FIELD(arg1, f32 *, 0x14) = (f32) (arg_spCC * arg_sp24);
            M2C_FIELD(arg3, f32 *, 0) = (f32) (arg_sp70 * arg_sp14);
            M2C_FIELD(arg3, f32 *, 4) = (f32) (arg_sp74 * arg_sp14);
            M2C_FIELD(arg3, f32 *, 8) = (f32) (arg_sp78 * arg_sp14);
            temp_f0_3 = (arg_sp44 * arg_sp44) + ((arg_sp3C * arg_sp3C) + (arg_sp40 * arg_sp40));
            ((s32)0);
            if (temp_f0_3 == lbl_8038850C) {
                M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
                M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
                M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
            } else {
                temp_f1_2 = (f32) __frsqrte(temp_f0_3);
                M2C_FIELD(arg2, f32 *, 0) = (f32) (arg_sp3C * temp_f1_2);
                M2C_FIELD(arg2, f32 *, 4) = (f32) (arg_sp40 * temp_f1_2);
                M2C_FIELD(arg2, f32 *, 8) = (f32) (arg_sp44 * temp_f1_2);
            }
        }
    } else {
        arg_sp8 = 0;
        var_r3 = fn_8008B92C(var_r3, (u32) &arg_spA0, (u32) &arg_sp30, (u32) &arg_sp60, (u32) &arg_sp20, (u32) &arg_sp10, arg4, arg5, lbl_8038850C, farg1, farg2, farg3, farg4, farg5, farg6, ((s32)0));
        temp_r8_2 = (u8 *)&lbl_802C0370 + 0x260;
        temp_r4_2 = (u8 *)&lbl_802C0370 + 0x290;
        temp_r5_2 = (u8 *)&lbl_802C0370 + 0x278;
        temp_f7 = lbl_80388508 - arg_sp20;
        var_f0_6 = arg_spA0 * arg_sp20;
        var_f1_4 = arg_spA4 * arg_sp20;
        var_f2_3 = arg_spA8 * arg_sp20;
        var_f3_3 = arg_spAC * arg_sp20;
        var_f4_3 = arg_spB0 * arg_sp20;
        var_f5_2 = arg_spB4 * arg_sp20;
        temp_f29 = M2C_FIELD(temp_r5_2, f32 *, 4);
        temp_f13 = M2C_FIELD(temp_r5_2, f32 *, 8);
        arg_spE8 = M2C_FIELD(&lbl_802C0370, f32 *, 0x260);
        arg_spEC = M2C_FIELD(&lbl_802C0370, f32 *, 0x264);
        arg_spF0 = M2C_FIELD(&lbl_802C0370, f32 *, 0x268);
        arg_spF4 = M2C_FIELD(temp_r8_2, f32 *, 0xC);
        arg_spF8 = M2C_FIELD(temp_r8_2, f32 *, 0x10);
        arg_spFC = M2C_FIELD(temp_r8_2, f32 *, 0x14);
        arg_sp54 = M2C_FIELD(&lbl_802C0370, f32 *, 0x278);
        arg_sp58 = temp_f29;
        arg_sp5C = temp_f13;
        arg_sp90 = M2C_FIELD(&lbl_802C0370, f32 *, 0x290);
        arg_sp94 = M2C_FIELD(temp_r4_2, f32 *, 4);
        arg_sp98 = M2C_FIELD(temp_r4_2, f32 *, 8);
        arg_sp9C = M2C_FIELD(temp_r4_2, f32 *, 0xC);
        if (temp_f7 > lbl_8038850C) {
            var_f31 = (arg_sp34 * arg_sp20) + (temp_f29 * temp_f7);
            var_f28 = (arg_sp30 * arg_sp20) + (M2C_FIELD(&lbl_802C0370, f32 *, 0x278) * temp_f7);
            var_f27 = (arg_sp38 * arg_sp20) + (temp_f13 * temp_f7);
            var_f0_6 += arg_spE8 * temp_f7;
            var_f1_4 += arg_spEC * temp_f7;
            var_f2_3 += arg_spF0 * temp_f7;
            var_f3_3 += arg_spF4 * temp_f7;
            var_f4_3 += arg_spF8 * temp_f7;
            var_f5_2 += arg_spFC * temp_f7;
            ((s32)0);
            if (((var_f27 * var_f27) + ((var_f28 * var_f28) + (var_f31 * var_f31))) == lbl_8038850C) {
                temp_f6 = arg_sp20 + temp_f7;
                var_f28 = arg_sp30 * temp_f6;
                var_f31 = arg_sp34 * temp_f6;
                var_f27 = arg_sp38 * temp_f6;
            }
            temp_f6_2 = (var_f27 * var_f27) + ((var_f28 * var_f28) + (var_f31 * var_f31));
            ((s32)0);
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
            temp_f6_4 = (arg_sp38 * arg_sp38) + ((arg_sp30 * arg_sp30) + (arg_sp34 * arg_sp34));
            ((s32)0);
            if (temp_f6_4 == lbl_8038850C) {
                M2C_FIELD(arg2, f32 *, 0) = (f32) lbl_8038850C;
                M2C_FIELD(arg2, f32 *, 4) = (f32) lbl_80388508;
                M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_8038850C;
            } else {
                temp_f7_2 = (f32) __frsqrte(temp_f6_4);
                M2C_FIELD(arg2, f32 *, 0) = (f32) (arg_sp30 * temp_f7_2);
                M2C_FIELD(arg2, f32 *, 4) = (f32) (arg_sp34 * temp_f7_2);
                M2C_FIELD(arg2, f32 *, 8) = (f32) (arg_sp38 * temp_f7_2);
            }
        }
        var_f6_6 = lbl_8038850C;
        if (var_f0_6 < var_f6_6) {

        } else {
            var_f6_6 = lbl_80388508;
            if (var_f0_6 > var_f6_6) {

            } else {
                var_f6_6 = var_f0_6;
            }
        }
        var_f0_7 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0) = var_f6_6;
        if (var_f1_4 < var_f0_7) {

        } else {
            var_f0_7 = lbl_80388508;
            if (var_f1_4 > var_f0_7) {

            } else {
                var_f0_7 = var_f1_4;
            }
        }
        var_f1_5 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 4) = var_f0_7;
        if (var_f2_3 < var_f1_5) {

        } else {
            var_f1_5 = lbl_80388508;
            if (var_f2_3 > var_f1_5) {

            } else {
                var_f1_5 = var_f2_3;
            }
        }
        var_f0_8 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 8) = var_f1_5;
        if (var_f3_3 < var_f0_8) {

        } else {
            var_f0_8 = lbl_80388508;
            if (var_f3_3 > var_f0_8) {

            } else {
                var_f0_8 = var_f3_3;
            }
        }
        var_f1_6 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0xC) = var_f0_8;
        if (var_f4_3 < var_f1_6) {

        } else {
            var_f1_6 = lbl_80388508;
            if (var_f4_3 > var_f1_6) {

            } else {
                var_f1_6 = var_f4_3;
            }
        }
        var_f0_9 = lbl_8038850C;
        M2C_FIELD(arg1, f32 *, 0x10) = var_f1_6;
        if (var_f5_2 < var_f0_9) {

        } else {
            var_f0_9 = lbl_80388508;
            if (var_f5_2 > var_f0_9) {

            } else {
                var_f0_9 = var_f5_2;
            }
        }
        M2C_FIELD(arg1, f32 *, 0x14) = var_f0_9;
        temp_f5_2 = lbl_80388508 - arg_sp10;
        var_f3_4 = arg_sp60 * arg_sp10;
        var_f6_7 = arg_sp64 * arg_sp10;
        var_f4_4 = arg_sp68 * arg_sp10;
        if (temp_f5_2 > lbl_8038850C) {
            var_f3_4 += arg_sp90 * temp_f5_2;
            var_f6_7 += arg_sp94 * temp_f5_2;
            var_f4_4 += arg_sp98 * temp_f5_2;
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
    }
    M2C_FIELD(arg3, f32 *, 0xC) = (f32) lbl_80388508;
    return var_r3;
}
