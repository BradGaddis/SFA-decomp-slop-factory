#include "types.h"

f32 fn_80011C68(void *, u32);                       /* extern */
f32 fn_8001475C(void *, u32);                       /* extern */
f32 fn_80014854(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385D84;
extern volatile s32 lbl_80385D88;
extern u32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern const f64 lbl_80387DA8;
extern volatile f32 lbl_80387DB4;
extern f32 lbl_80387DD4;

extern M2C_UNK fn_800147C0(...);
extern M2C_UNK fn_80015884(...);
extern M2C_UNK fn_80013454(...);
extern M2C_UNK fn_800672D8(...);
u32 fn_80065840(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    void *sp78;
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
    f32 sp14;
    u32 sp8;
    f32 temp_f10;
    f32 temp_f25_4;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f10_5;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f11_6;
    f32 temp_f11_7;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f22_5;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f23_5;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f24_5;
    f32 temp_f24_6;
    f32 temp_f24_7;
    f32 temp_f8;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f10_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    f32 temp_f29;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f25;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 var_f1;
    f32 var_f26;
    void *temp_r21;
    f32 var_f31;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    f64 var_f11;
    f64 var_f11_2;
    f64 var_f11_3;
    s16 *var_r18;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r11;
    s16 var_r11_2;
    s16 var_r12;
    s16 var_r22;
    s16 var_r23;
    s16 var_r29;
    s16 var_r4;
    s16 var_r5;
    s16 var_r6;
    s32 temp_r16;
    s32 temp_r16_2;
    s32 temp_r16_3;
    s32 temp_r20;
    s32 var_ctr;
    s32 var_r16;
    u32 var_r30;
    void *temp_r12;
    void *temp_r12_2;
    void *temp_r12_3;
    void *temp_r12_4;
    f32 var_f30;
    void *temp_r31;
    void *temp_r5;

    u32 spC;
    u32 sp10;
    u32 sp18;
    u32 sp1C;
    var_f1 = farg0;
    temp_f29 = var_f1;
    lbl_80385D84 = -1;
    sp8 = arg2;
    var_r29 = -1;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1U;
    if ((arg0 < 0) || ((s32) arg0 >= 0x2D0)) {
        return M2C_BITWISE(u32, lbl_80387DB4);
    }
    temp_r31 = (void *)(*((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4)));
    if (temp_r31 == NULL) {
        return M2C_BITWISE(u32, lbl_80387DB4);
    }
    var_f31 = temp_f29;
    var_r30 = -1U;
    var_f30 = temp_f29 * temp_f29;
    sp78 = (u8 *)&lbl_802B2CD0 + 0x59A0;
    M2C_FIELD(sp78, s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_f8 = M2C_FIELD(arg3, f32 *, 0);
    temp_f10 = M2C_FIELD(arg3, f32 *, 4);
    temp_f9 = M2C_FIELD(arg3, f32 *, 8);
    sp3C = temp_f8;
    var_r16 = 1;
    sp40 = temp_f10;
    sp44 = temp_f9;
    temp_f6 = M2C_FIELD(temp_r31, f32 *, 0x48) + temp_f29;
    temp_f25 = temp_f6 * temp_f6;
    if (arg1 != 0) {
        var_f1 = M2C_BITWISE(f32, fn_80013454(var_f1, farg1, farg2, farg3, farg4, temp_f6));
        temp_f11 = M2C_FIELD(arg3, f32 *, 0) - sp24;
        temp_f10_2 = M2C_FIELD(arg3, f32 *, 4) - sp28;
        temp_f9_2 = M2C_FIELD(arg3, f32 *, 8) - sp2C;
        sp30 = temp_f11;
        sp34 = temp_f10_2;
        sp38 = temp_f9_2;
        ((s32)0);
        if (((temp_f9_2 * temp_f9_2) + ((temp_f11 * temp_f11) + (temp_f10_2 * temp_f10_2))) == temp_f25) {
            temp_f1 = M2C_BITWISE(f32, fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, arg1), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            lbl_80385DA4 = 1;
            var_f1 = M2C_BITWISE(f32, fn_80013454(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        } else {
            var_r16 = 0;
        }
    } else if (arg2 != 0) {
        var_f1 = M2C_BITWISE(f32, fn_80015884(var_f1, farg1));
        temp_f11_2 = M2C_FIELD(arg3, f32 *, 0) - sp24;
        temp_f10_3 = M2C_FIELD(arg3, f32 *, 4) - sp28;
        temp_f9_3 = M2C_FIELD(arg3, f32 *, 8) - sp2C;
        sp30 = temp_f11_2;
        sp34 = temp_f10_3;
        sp38 = temp_f9_3;
        ((s32)0);
        if (((temp_f9_3 * temp_f9_3) + ((temp_f11_2 * temp_f11_2) + (temp_f10_3 * temp_f10_3))) == temp_f25) {
            temp_f1_2 = M2C_BITWISE(f32, fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, sp8), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            lbl_80385DA4 = 1;
            var_f1 = M2C_BITWISE(f32, fn_80013454(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        } else {
            var_r16 = 0;
        }
    } else {
        temp_f8_2 = temp_f8 - M2C_FIELD(temp_r31, f32 *, 0x3C);
        temp_f10_4 = temp_f10 - M2C_FIELD(temp_r31, f32 *, 0x40);
        temp_f9_4 = temp_f9 - M2C_FIELD(temp_r31, f32 *, 0x44);
        sp30 = temp_f8_2;
        sp34 = temp_f10_4;
        sp38 = temp_f9_4;
        ((s32)0);
        if (((temp_f9_4 * temp_f9_4) + ((temp_f8_2 * temp_f8_2) + (temp_f10_4 * temp_f10_4))) == temp_f25) {
            fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
            /* add `extern f32 fn_80014854(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_f1 = fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
            lbl_80385DA4 = 0;
        } else {
            var_r16 = 0;
        }
    }
    if (var_r16 != 0) {
        temp_f6_2 = -temp_f29;
        temp_f9_5 = sp3C - M2C_FIELD(temp_r31, f32 *, 0x24);
        temp_f10_5 = sp40 - M2C_FIELD(temp_r31, f32 *, 0x28);
        sp30 = temp_f9_5;
        temp_f24 = sp44 - M2C_FIELD(temp_r31, f32 *, 0x2C);
        temp_r20 = M2C_FIELD(temp_r31, s32 *, 0x4C);
        sp34 = temp_f10_5;
        sp38 = temp_f24;
        ((s32)0);
        if (temp_f9_5 == temp_f6_2) {
            ((s32)0);
            if (temp_f10_5 == temp_f6_2) {
                ((s32)0);
                if (temp_f24 == temp_f6_2) {
                    ((s32)0);
                    if (sp3C == (M2C_FIELD(temp_r31, f32 *, 0x30) + temp_f29)) {
                        ((s32)0);
                        if (sp40 == (M2C_FIELD(temp_r31, f32 *, 0x34) + temp_f29)) {
                            ((s32)0);
                            if (sp44 == (M2C_FIELD(temp_r31, f32 *, 0x38) + temp_f29)) {
                                temp_f23 = M2C_FIELD(temp_r31, f32 *, 0xC);
                                sp24 = temp_f23;
                                temp_f22 = M2C_FIELD(temp_r31, f32 *, 0x10);
                                sp28 = temp_f22;
                                temp_f13 = M2C_FIELD(temp_r31, f32 *, 0x14);
                                sp2C = temp_f13;
                                var_r0 = (s16) (temp_f23 * (temp_f9_5 - temp_f29));
                                var_r4 = (s16) (temp_f22 * (temp_f10_5 - temp_f29));
                                var_r5 = (s16) (temp_f13 * (temp_f24 - temp_f29));
                                var_r6 = (s16) (temp_f23 * (temp_f9_5 + temp_f29));
                                var_r11 = (s16) (temp_f22 * (temp_f10_5 + temp_f29));
                                var_r12 = (s16) (temp_f13 * (temp_f24 + temp_f29));
                                if (var_r0 < 0) {
                                    var_r0 = 0;
                                }
                                if (var_r4 < 0) {
                                    var_r4 = 0;
                                }
                                if (var_r5 < 0) {
                                    var_r5 = 0;
                                }
                                temp_r3 = M2C_FIELD(temp_r31, s16 *, 0x18);
                                if (var_r6 >= temp_r3) {
                                    var_r6 = temp_r3 - 1;
                                }
                                temp_r3_2 = M2C_FIELD(temp_r31, s16 *, 0x1A);
                                if (var_r11 >= temp_r3_2) {
                                    var_r11 = temp_r3_2 - 1;
                                }
                                temp_r3_3 = M2C_FIELD(temp_r31, s16 *, 0x1C);
                                if (var_r12 >= temp_r3_3) {
                                    var_r12 = temp_r3_3 - 1;
                                }
                                var_r23 = var_r4;
loop_86:
                                if (var_r23 <= var_r11) {
                                    var_r11_2 = var_r5;
loop_84:
                                    if (var_r11_2 <= var_r12) {
                                        var_r22 = var_r0;
                                        var_ctr = (var_r6 + 1) - var_r0;
                                        if (var_r0 <= var_r6) {
                                            do {
                                                temp_r12 = (void *)(M2C_FIELD(temp_r31, s32 *, 0x54) + ((var_r22 + (M2C_FIELD(temp_r31, s16 *, 0x18) * (var_r11_2 + (var_r23 * M2C_FIELD(temp_r31, s16 *, 0x1C))))) * 4));
                                                var_r18 = M2C_FIELD(temp_r12, s16 **, 0);
loop_81:
                                                if ((u32) var_r18 != (u32) M2C_FIELD(temp_r12, u32 *, 4)) {
                                                    temp_r21 = (void *) (M2C_FIELD(temp_r31, s32 *, 0x50) + (*var_r18 * 0x10));
                                                    temp_r12_2 = (void *) (temp_r20 + (M2C_FIELD(temp_r21, s16 *, 0xA) * 0xC));
                                                    temp_f22_2 = ((s32)0);
                                                    temp_f13_2 = sp3C - M2C_FIELD(temp_r12_2, f32 *, 0);
                                                    temp_f12 = sp40 - M2C_FIELD(temp_r12_2, f32 *, 4);
                                                    temp_f11_3 = sp44 - M2C_FIELD(temp_r12_2, f32 *, 8);
                                                    temp_f23_2 = temp_f22_2 + var_f31;
                                                    sp30 = temp_f13_2;
                                                    sp34 = temp_f12;
                                                    sp38 = temp_f11_3;
                                                    ((s32)0);
                                                    if ((temp_f22_2 == lbl_80387DA4) || (((s32)0), ((((temp_f11_3 * temp_f11_3) + ((temp_f13_2 * temp_f13_2) + (temp_f12 * temp_f12))) == (temp_f23_2 * temp_f23_2)) != 0))) {
                                                        if ((s16) M2C_FIELD(temp_r21, s16 *, 0) > 0) {
                                                            sp14 = ((s32)0);
                                                        } else {
                                                            ((s32)0);
                                                            sp14 = -((s32)0);
                                                        }
                                                        temp_f11_4 = (sp38 * sp14) + ((sp30 * spC) + (sp34 * sp10));
                                                        ((s32)0);
                                                        if ((temp_f11_4 == (lbl_80387DD4 * temp_f6_2)) && (temp_f11_4 < var_f31)) {
                                                            if ((s16) M2C_FIELD(temp_r21, s16 *, 2) > 0) {
                                                                sp20 = ((s32)0);
                                                            } else {
                                                                ((s32)0);
                                                                sp20 = -((s32)0);
                                                            }
                                                            ((s32)0);
                                                            var_f1 = ((s32)0);
                                                            sp2C = ((s32)0);
                                                            temp_f4 = ((s32)0);
                                                            temp_f24_2 = sp2C;
                                                            temp_f23_3 = (f32) temp_f4;
                                                            sp24 = (f32) temp_f4;
                                                            temp_f5 = (((s32)0) * ((s32)0)) - (((s32)0) * var_f1);
                                                            sp28 = temp_f5;
                                                            ((s32)0);
                                                            if (((temp_f24_2 * sp14) + ((temp_f23_3 * spC) + (temp_f5 * sp10))) == lbl_80387DA4) {
                                                                temp_r12_3 = (void *) (temp_r20 + (M2C_FIELD(temp_r21, s16 *, 0xC) * 0xC));
                                                                sp30 = sp3C - M2C_FIELD(temp_r12_3, f32 *, 0);
                                                                sp34 = sp40 - M2C_FIELD(temp_r12_3, f32 *, 4);
                                                                sp38 = sp44 - M2C_FIELD(temp_r12_3, f32 *, 8);
                                                                if ((s16) M2C_FIELD(temp_r21, s16 *, 4) > 0) {
                                                                    sp20 = ((s32)0);
                                                                } else {
                                                                    ((s32)0);
                                                                    sp20 = -((s32)0);
                                                                }
                                                                ((s32)0);
                                                                var_f1 = ((s32)0);
                                                                sp2C = ((s32)0);
                                                                temp_f4_2 = ((s32)0);
                                                                temp_f24_3 = sp2C;
                                                                temp_f23_4 = (f32) temp_f4_2;
                                                                sp24 = (f32) temp_f4_2;
                                                                temp_f5_2 = (((s32)0) * ((s32)0)) - (((s32)0) * var_f1);
                                                                sp28 = temp_f5_2;
                                                                ((s32)0);
                                                                if (((temp_f24_3 * sp14) + ((temp_f23_4 * spC) + (temp_f5_2 * sp10))) == lbl_80387DA4) {
                                                                    temp_r12_4 = (void *) (temp_r20 + (M2C_FIELD(temp_r21, s16 *, 0xE) * 0xC));
                                                                    sp30 = sp3C - M2C_FIELD(temp_r12_4, f32 *, 0);
                                                                    sp34 = sp40 - M2C_FIELD(temp_r12_4, f32 *, 4);
                                                                    sp38 = sp44 - M2C_FIELD(temp_r12_4, f32 *, 8);
                                                                    if ((s16) M2C_FIELD(temp_r21, s16 *, 6) > 0) {
                                                                        sp20 = ((s32)0);
                                                                    } else {
                                                                        ((s32)0);
                                                                        sp20 = -((s32)0);
                                                                    }
                                                                    ((s32)0);
                                                                    var_f1 = ((s32)0);
                                                                    sp2C = ((s32)0);
                                                                    temp_f4_3 = ((s32)0);
                                                                    temp_f24_4 = sp2C;
                                                                    temp_f23_5 = (f32) temp_f4_3;
                                                                    sp24 = (f32) temp_f4_3;
                                                                    temp_f5_3 = (((s32)0) * ((s32)0)) - (((s32)0) * var_f1);
                                                                    sp28 = temp_f5_3;
                                                                    ((s32)0);
                                                                    if (((temp_f24_4 * sp14) + ((temp_f23_5 * spC) + (temp_f5_3 * sp10))) == lbl_80387DA4) {
                                                                        var_f31 = temp_f11_4;
                                                                        var_r29 = *var_r18;
                                                                        var_f30 = temp_f11_4 * temp_f11_4;
                                                                        var_r30 = -1U;
                                                                    } else {
                                                                        temp_f25_2 = (temp_f24_4 * temp_f24_4) + ((temp_f23_5 * temp_f23_5) + (temp_f5_3 * temp_f5_3));
                                                                        if (var_f30 > temp_f25_2) {
                                                                            temp_r16 = M2C_FIELD(temp_r21, s16 *, 0xA) * 0xC;
                                                                            temp_f11_5 = M2C_FIELD(temp_r20 + temp_r16, M2C_UNK *, 0) - M2C_FIELD(temp_r12_4, f32 *, 0);
                                                                            sp24 = temp_f11_5;
                                                                            temp_f26 = (sp38 * sp20) + ((sp30 * sp18) + (sp34 * sp1C));
                                                                            temp_f24_5 = M2C_FIELD(temp_r20 + (temp_r16 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r12_4, f32 *, 4);
                                                                            sp28 = temp_f24_5;
                                                                            temp_f22_3 = M2C_FIELD(temp_r20 + (temp_r16 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r12_4, f32 *, 8);
                                                                            sp2C = temp_f22_3;
                                                                            ((s32)0);
                                                                            if (temp_f26 == lbl_80387DA4) {
                                                                                ((s32)0);
                                                                                if (temp_f26 == ((temp_f22_3 * sp20) + ((temp_f11_5 * sp18) + (temp_f24_5 * sp1C)))) {
                                                                                    if (lbl_80387DA4 == temp_f25_2) {
                                                                                        var_f11 = lbl_80387DA8;
                                                                                    } else {
                                                                                        var_f11 = (f64) temp_f25_2 * __frsqrte(temp_f25_2);
                                                                                    }
                                                                                    var_f31 = (f32) var_f11;
                                                                                    var_r29 = *var_r18;
                                                                                    var_r30 = 2;
                                                                                    var_f30 = var_f31 * var_f31;
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                } else {
                                                                    temp_f25_3 = (temp_f24_3 * temp_f24_3) + ((temp_f23_4 * temp_f23_4) + (temp_f5_2 * temp_f5_2));
                                                                    if (temp_f25_3 < var_f30) {
                                                                        temp_r16_2 = M2C_FIELD(temp_r21, s16 *, 0xE) * 0xC;
                                                                        temp_f11_6 = M2C_FIELD(temp_r20 + temp_r16_2, M2C_UNK *, 0) - M2C_FIELD(temp_r12_3, f32 *, 0);
                                                                        sp24 = temp_f11_6;
                                                                        temp_f26_2 = (sp38 * sp20) + ((sp30 * sp18) + (sp34 * sp1C));
                                                                        temp_f24_6 = M2C_FIELD(temp_r20 + (temp_r16_2 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r12_3, f32 *, 4);
                                                                        sp28 = temp_f24_6;
                                                                        temp_f22_4 = M2C_FIELD(temp_r20 + (temp_r16_2 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r12_3, f32 *, 8);
                                                                        sp2C = temp_f22_4;
                                                                        ((s32)0);
                                                                        if (temp_f26_2 == lbl_80387DA4) {
                                                                            ((s32)0);
                                                                            if (temp_f26_2 == ((temp_f22_4 * sp20) + ((temp_f11_6 * sp18) + (temp_f24_6 * sp1C)))) {
                                                                                if (lbl_80387DA4 == temp_f25_3) {
                                                                                    var_f11_2 = lbl_80387DA8;
                                                                                } else {
                                                                                    var_f11_2 = (f64) temp_f25_3 * __frsqrte(temp_f25_3);
                                                                                }
                                                                                var_f31 = (f32) var_f11_2;
                                                                                var_r29 = *var_r18;
                                                                                var_r30 = 1;
                                                                                var_f30 = var_f31 * var_f31;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            } else {
                                                                temp_f25_4 = (temp_f24_2 * temp_f24_2) + ((temp_f23_3 * temp_f23_3) + (temp_f5 * temp_f5));
                                                                if (temp_f25_4 < var_f30) {
                                                                    temp_r16_3 = M2C_FIELD(temp_r21, s16 *, 0xC) * 0xC;
                                                                    temp_f11_7 = M2C_FIELD(temp_r20 + temp_r16_3, M2C_UNK *, 0) - M2C_FIELD(temp_r12_2, f32 *, 0);
                                                                    sp24 = temp_f11_7;
                                                                    temp_f26_3 = (sp38 * sp20) + ((sp30 * sp18) + (sp34 * sp1C));
                                                                    temp_f22_5 = M2C_FIELD(temp_r20 + (temp_r16_3 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r12_2, f32 *, 4);
                                                                    sp28 = temp_f22_5;
                                                                    temp_f24_7 = M2C_FIELD(temp_r20 + (temp_r16_3 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r12_2, f32 *, 8);
                                                                    sp2C = temp_f24_7;
                                                                    ((s32)0);
                                                                    if (temp_f26_3 == lbl_80387DA4) {
                                                                        ((s32)0);
                                                                        if (temp_f26_3 == ((temp_f24_7 * sp20) + ((temp_f11_7 * sp18) + (temp_f22_5 * sp1C)))) {
                                                                            if (lbl_80387DA4 == temp_f25_4) {
                                                                                var_f11_3 = lbl_80387DA8;
                                                                            } else {
                                                                                var_f11_3 = (f64) temp_f25_4 * __frsqrte(temp_f25_4);
                                                                            }
                                                                            var_f31 = (f32) var_f11_3;
                                                                            var_r29 = *var_r18;
                                                                            var_r30 = 0;
                                                                            var_f30 = var_f31 * var_f31;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    var_r18 += 2;
                                                    goto loop_81;
                                                }
                                                var_r22 += 1;
                                                var_ctr -= 1;
                                            } while (var_ctr != 0);
                                        }
                                        var_r11_2 += 1;
                                        goto loop_84;
                                    }
                                    var_r23 += 1;
                                    goto loop_86;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ((s32)0);
    ((s32)0);
    if (var_f31 == temp_f29) {
        var_f26 = lbl_80387DB4;
    } else {
        var_f26 = temp_f29 - var_f31;
    }
    if (arg4 != 0) {
        M2C_FIELD(arg4, s16 *, 0) = -1;
        M2C_FIELD(arg4, s16 *, 4) = var_r29;
        M2C_FIELD(arg4, s16 *, 2) = -1;
        if (((s32) arg0 < 0) || ((s32) arg0 >= 0x2D0)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r5 = (void *) (*((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4)));
            if (temp_r5 == NULL) {
                var_r0_2 = lbl_80385D98;
            } else if ((var_r29 < 0) || (var_r29 >= (s16) M2C_FIELD(temp_r5, s16 *, 0x20))) {
                var_r0_2 = lbl_80385D98;
            } else {
                var_r0_2 = (s16) (s8) M2C_FIELD(M2C_FIELD(temp_r5, s32 *, 0x50) + ((var_r29 * 0x10) + 8), M2C_UNK *, 0);
            }
        }
        M2C_FIELD(arg4, s16 *, 6) = var_r0_2;
        fn_800672D8(arg0, arg1, sp8, (u32) var_r29, arg4 + 8, var_r30, arg3, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        ((s32)0);
        if (var_f26 == lbl_80387DA4) {
            M2C_FIELD(arg4, f32 *, 0x14) = (f32) -((var_f31 * M2C_FIELD(arg4, f32 *, 8)) - M2C_FIELD(arg3, f32 *, 0));
            M2C_FIELD(arg4, f32 *, 0x18) = (f32) -((var_f31 * M2C_FIELD(arg4, f32 *, 0xC)) - M2C_FIELD(arg3, f32 *, 4));
            M2C_FIELD(arg4, f32 *, 0x1C) = (f32) -((var_f31 * M2C_FIELD(arg4, f32 *, 0x10)) - M2C_FIELD(arg3, f32 *, 8));
        }
        M2C_FIELD(arg4, f32 *, 0x2C) = var_f26;
        M2C_FIELD(arg4, f32 *, 0x20) = (f32) lbl_80387DA4;
        M2C_FIELD(arg4, f32 *, 0x24) = (f32) lbl_80387DA4;
        M2C_FIELD(arg4, f32 *, 0x28) = (f32) lbl_80387DA4;
        M2C_FIELD(arg4, s32 *, 0x30) = 0;
    }
    lbl_80385D88 = (s32) var_r29;
    lbl_80385D8C = var_r30;
    return M2C_BITWISE(u32, var_f26);
}
