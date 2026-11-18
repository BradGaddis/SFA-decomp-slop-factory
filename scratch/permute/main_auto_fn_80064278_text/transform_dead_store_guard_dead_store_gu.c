#include "types.h"
extern u32 sp60;

f32 fn_80011C68(void *, u32);                       /* extern */
f32 fn_8001475C(void *, u32);                       /* extern */
M2C_UNK fn_80014854(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern f32 lbl_80385D90;
extern s16 lbl_80385D98;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern f32 lbl_80387DB0;
extern f32 lbl_80387DB4;

u32 fn_80064278(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 spF8;
    s32 spF4;
    s32 spF0;
    s32 spEC;
    s32 spE8;
    u8 *spE4;
    void *spE0;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp40;
    f32 sp34;
    f32 sp28;
    f32 sp1C;
    u8 *sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    f32 temp_f10;
    f32 temp_f10_2;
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
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f13_5;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_10;
    f32 temp_f6_11;
    f32 temp_f6_12;
    f32 temp_f6_13;
    f32 temp_f6_14;
    f32 temp_f6_15;
    f32 temp_f6_16;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f6_8;
    f32 temp_f6_9;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f7_6;
    f32 temp_f7_7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f8_6;
    f32 temp_f8_7;
    f32 temp_f8_8;
    f32 temp_f9;
    f32 temp_f9_10;
    f32 temp_f9_11;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_f9_6;
    f32 temp_f9_7;
    f32 temp_f9_8;
    f32 temp_f9_9;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f12_3;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f32 var_f7;
    f32 var_f8;
    f32 var_f9;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    s16 *var_r19;
    s16 temp_r9;
    s16 temp_r9_2;
    s16 temp_r9_3;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r16;
    s16 var_r17;
    s16 var_r24;
    s16 var_r3;
    s16 var_r5;
    s16 var_r6;
    s16 var_r7;
    s16 var_r8;
    s32 temp_r0;
    s32 temp_r21;
    s32 temp_r22;
    s32 temp_r5_2;
    s32 temp_r5_4;
    s32 temp_r5_6;
    s32 var_r23;
    s32 var_r25;
    u32 temp_r18;
    u32 var_r15;
    u8 *temp_r0_2;
    void *temp_r20;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r5_3;
    void *temp_r5_5;

    u32 saved_reg_f29;
    u32 saved_reg_f27;
    u32 sp5C;
    u32 sp58;
    u32 sp44;
    u32 sp48;
    u32 saved_reg_r15;
    u32 sp30;
    u32 sp3C;
    u32 sp24;
    u32 sp2C;
    u32 sp38;
    u32 sp20;
    var_r15 = saved_reg_r15;
    *((s32 *) &var_f27) = saved_reg_f27;
    *((s32 *) &var_f29) = saved_reg_f29;
    sp8 = arg0;
    lbl_80385D84 = -1;
    spC = arg1;
    sp10 = arg2;
    sp14 = arg3;
    lbl_80385D88 = -1;
    sp18 = ((s32)0);
    lbl_80385D8C = -1;
    if (((s32) sp8 < 0) || ((s32) sp8 >= 0x2D0)) {
        return M2C_BITWISE(u32, lbl_80387DB4);
    }
    temp_r0 = sp8 * 4;
    spF8 = temp_r0;
    temp_r0_2 = (u8 *)&lbl_802B2CD0 + 0x260;
    spE4 = temp_r0_2;
    temp_r20 = (void *) (*(temp_r0_2 + temp_r0));
    if (!temp_r20) {
        return M2C_BITWISE(u32, lbl_80387DB4);
    }
    var_f30 = lbl_80387DA4;
    var_r17 = -1;
    temp_r22 = M2C_FIELD(temp_r20, s32 *, 0x4C);
    var_r16 = 0;
    var_f28 = var_f30;
    temp_r21 = M2C_FIELD(temp_r20, s32 *, 0x58);
    spE0 = (u8 *)&lbl_802B2CD0 + 0x59A0;
    M2C_FIELD(spE0, s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_f6 = M2C_FIELD(arg4, f32 *, 0);
    var_f31 = var_f30;
    if (var_f30 < temp_f6) {
        var_f31 = temp_f6;
    }
    temp_f6_2 = M2C_FIELD(arg4, f32 *, 4);
    if (var_f31 < temp_f6_2) {
        var_f31 = temp_f6_2;
    }
    temp_f6_3 = M2C_FIELD(arg4, f32 *, 8);
    if (var_f31 < temp_f6_3) {
        var_f31 = temp_f6_3;
    }
    lbl_80385D90 = var_f31;
    sp7C = M2C_FIELD(sp14, f32 *, 0x24);
    sp80 = M2C_FIELD(sp14, f32 *, 0x28);
    sp84 = M2C_FIELD(sp14, f32 *, 0x2C);
    if (spC != 0) {
        temp_f1 = M2C_BITWISE(f32, fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, spC), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        lbl_80385DA4 = 1;
        fn_80013454(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    } else if (sp10 != 0) {
        temp_f1_2 = M2C_BITWISE(f32, fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, sp10), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        lbl_80385DA4 = 1;
        fn_80013454(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    } else {
        fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
        fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
        lbl_80385DA4 = 0;
    }
    fn_80013228(&sp88, (void *) sp14, (u8 *)&lbl_802B2CD0 + 0x5A08);
    temp_f9 = -var_f31;
    temp_f6_4 = __fres(M2C_FIELD(arg4, f32 *, 0));
    temp_f26 = __fres(M2C_FIELD(arg4, f32 *, 4));
    temp_f13 = __fres(M2C_FIELD(arg4, f32 *, 8));
    sp88 *= temp_f6_4;
    sp8C *= temp_f6_4;
    sp90 *= temp_f6_4;
    sp94 *= temp_f26;
    sp98 *= temp_f26;
    sp9C *= temp_f26;
    spA0 *= temp_f13;
    spA4 *= temp_f13;
    spA8 *= temp_f13;
    var_f8 = sp7C - M2C_FIELD(temp_r20, f32 *, 0x24);
    var_f7 = sp80 - M2C_FIELD(temp_r20, f32 *, 0x28);
    temp_f6_5 = sp84 - M2C_FIELD(temp_r20, f32 *, 0x2C);
    sp70 = var_f8;
    *((s32 *) &sp74) = var_f7;
    sp78 = temp_f6_5;
    ((s32)0);
    if (var_f8 == temp_f9) {
        ((s32)0);
        if (var_f7 == temp_f9) {
            ((s32)0);
            if (temp_f6_5 == temp_f9) {
                ((s32)0);
                if (sp7C == (M2C_FIELD(temp_r20, f32 *, 0x30) + var_f31)) {
                    ((s32)0);
                    if (sp80 == (M2C_FIELD(temp_r20, f32 *, 0x34) + var_f31)) {
                        ((s32)0);
                        if (sp84 == (M2C_FIELD(temp_r20, f32 *, 0x38) + var_f31)) {
                            temp_f19 = M2C_FIELD(temp_r20, f32 *, 0xC);
                            temp_f13_2 = M2C_FIELD(temp_r20, f32 *, 0x10);
                            temp_f12 = M2C_FIELD(temp_r20, f32 *, 0x14);
                            sp64 = temp_f19;
                            sp68 = temp_f13_2;
                            sp6C = temp_f12;
                            temp_f10 = temp_f13_2 * (var_f7 - var_f31);
                            temp_f8 = temp_f19 * (var_f8 + var_f31);
                            temp_f7 = temp_f13_2 * (var_f7 + var_f31);
                            var_r5 = (s16) (temp_f19 * (var_f8 - var_f31));
                            var_f8 = M2C_BITWISE(f32, (s32) temp_f8);
                            var_f7 = M2C_BITWISE(f32, (s32) temp_f7);
                            var_r6 = (s16) temp_f10;
                            var_r7 = (s16) (temp_f12 * (temp_f6_5 - var_f31));
                            var_r8 = (s16) temp_f8;
                            var_r0 = (s16) temp_f7;
                            var_r3 = (s16) (temp_f12 * (temp_f6_5 + var_f31));
                            if (var_r5 < 0) {
                                var_r5 = 0;
                            }
                            if (var_r6 < 0) {
                                var_r6 = 0;
                            }
                            if (var_r7 < 0) {
                                var_r7 = 0;
                            }
                            temp_r9 = M2C_FIELD(temp_r20, s16 *, 0x18);
                            if (var_r8 >= temp_r9) {
                                var_r8 = temp_r9 - 1;
                            }
                            temp_r9_2 = M2C_FIELD(temp_r20, s16 *, 0x1A);
                            if (var_r0 >= temp_r9_2) {
                                var_r0 = temp_r9_2 - 1;
                            }
                            temp_r9_3 = M2C_FIELD(temp_r20, s16 *, 0x1C);
                            if (var_r3 >= temp_r9_3) {
                                var_r3 = temp_r9_3 - 1;
                            }
                            spF0 = (s32) var_r5;
                            temp_f26_2 = lbl_80387DA4;
                            spF4 = (s32) var_r7;
                            var_r24 = var_r6;
                            spEC = (s32) var_r3;
                            spE8 = (s32) var_r0;
loop_94:
                            if (var_r24 <= spE8) {
                                var_r25 = spF4;
loop_92:
                                if (var_r25 <= spEC) {
                                    var_r23 = spF0;
loop_90:
                                    if (var_r23 <= var_r8) {
                                        temp_r3 = (void *) (M2C_FIELD(temp_r20, s32 *, 0x54) + ((var_r23 + (M2C_FIELD(temp_r20, s16 *, 0x18) * (var_r25 + (var_r24 * M2C_FIELD(temp_r20, s16 *, 0x1C))))) * 4));
                                        var_r19 = M2C_FIELD(temp_r3, s16 **, 0);
                                        temp_r18 = M2C_FIELD(temp_r3, u32 *, 4);
loop_88:
                                        if ((u32) var_r19 != temp_r18) {
                                            temp_r4 = (void *) (M2C_FIELD(temp_r20, s32 *, 0x50) + (*var_r19 * 0x10));
                                            temp_r3_2 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xA) * 0xC));
                                            temp_f8_2 = ((s32)0);
                                            temp_f11 = temp_f8_2 + var_f31;
                                            temp_f10_2 = sp7C - M2C_FIELD(temp_r3_2, f32 *, 0);
                                            temp_f9_2 = sp80 - M2C_FIELD(temp_r3_2, f32 *, 4);
                                            sp70 = temp_f10_2;
                                            temp_f6_6 = sp84 - M2C_FIELD(temp_r3_2, f32 *, 8);
                                            sp74 = temp_f9_2;
                                            sp78 = temp_f6_6;
                                            ((s32)0);
                                            if ((temp_f8_2 == temp_f26_2) || (var_f8 = temp_f10_2 * temp_f10_2, var_f7 = (temp_f6_6 * temp_f6_6) + (var_f8 + (temp_f9_2 * temp_f9_2)), ((s32)0), ((var_f7 == (temp_f11 * temp_f11)) != 0))) {
                                                if ((s16) M2C_FIELD(temp_r4, s16 *, 0) > 0) {
                                                    sp54 = ((s32)0);
                                                } else {
                                                    ((s32)0);
                                                    sp54 = -((s32)0);
                                                }
                                                if ((s16) M2C_FIELD(temp_r4, s16 *, 2) > 0) {
                                                    sp60 = ((s32)0);
                                                } else {
                                                    ((s32)0);
                                                    sp60 = -((s32)0);
                                                }
                                                ((s32)0);
                                                temp_f2 = ((s32)0);
                                                temp_f1_3 = ((s32)0);
                                                sp6C = ((s32)0);
                                                temp_f4 = ((s32)0);
                                                sp64 = (f32) temp_f4;
                                                temp_f5 = (temp_f2 * ((s32)0)) - (((s32)0) * temp_f1_3);
                                                sp68 = temp_f5;
                                                ((s32)0);
                                                if (((sp6C * sp54) + (((f32) temp_f4 * sp4C) + (temp_f5 * sp50))) == lbl_80387DA4) {
                                                    temp_r3_3 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xC) * 0xC));
                                                    sp70 = sp7C - M2C_FIELD(temp_r3_3, f32 *, 0);
                                                    sp74 = sp80 - M2C_FIELD(temp_r3_3, f32 *, 4);
                                                    sp78 = sp84 - M2C_FIELD(temp_r3_3, f32 *, 8);
                                                    if ((s16) M2C_FIELD(temp_r4, s16 *, 4) > 0) {
                                                        sp60 = ((s32)0);
                                                    } else {
                                                        ((s32)0);
                                                        sp60 = -((s32)0);
                                                    }
                                                    ((s32)0);
                                                    temp_f2_2 = ((s32)0);
                                                    temp_f1_4 = ((s32)0);
                                                    sp6C = ((s32)0);
                                                    temp_f4_2 = ((s32)0);
                                                    sp64 = (f32) temp_f4_2;
                                                    temp_f5_2 = (temp_f2_2 * ((s32)0)) - (((s32)0) * temp_f1_4);
                                                    sp68 = temp_f5_2;
                                                    ((s32)0);
                                                    if (((sp6C * sp54) + (((f32) temp_f4_2 * sp4C) + (temp_f5_2 * sp50))) == lbl_80387DA4) {
                                                        temp_r3_4 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xE) * 0xC));
                                                        sp70 = sp7C - M2C_FIELD(temp_r3_4, f32 *, 0);
                                                        sp74 = sp80 - M2C_FIELD(temp_r3_4, f32 *, 4);
                                                        sp78 = sp84 - M2C_FIELD(temp_r3_4, f32 *, 8);
                                                        if ((s16) M2C_FIELD(temp_r4, s16 *, 6) > 0) {
                                                            sp60 = ((s32)0);
                                                        } else {
                                                            ((s32)0);
                                                            sp60 = -((s32)0);
                                                        }
                                                        ((s32)0);
                                                        temp_f2_3 = ((s32)0);
                                                        temp_f1_5 = ((s32)0);
                                                        sp6C = ((s32)0);
                                                        temp_f4_3 = ((s32)0);
                                                        sp64 = (f32) temp_f4_3;
                                                        temp_f5_3 = (temp_f2_3 * ((s32)0)) - (((s32)0) * temp_f1_5);
                                                        sp68 = temp_f5_3;
                                                        ((s32)0);
                                                        if (((sp6C * sp54) + (((f32) temp_f4_3 * sp4C) + (temp_f5_3 * sp50))) == lbl_80387DA4) {
                                                            temp_f19_2 = (sp78 * sp54) + ((sp70 * sp4C) + (sp74 * sp50));
                                                            fn_80013160(temp_f1_5, temp_f2_3);
                                                            var_f9 = lbl_80387DA4;
                                                            var_f8 = sp48 * sp48;
                                                            temp_f6_7 = var_f8 + ((sp40 * sp40) + (sp44 * sp44));
                                                            if (temp_f6_7 > var_f9) {
                                                                var_f9 = (f32) __frsqrte(temp_f6_7);
                                                            }
                                                            var_f7 = var_f9 - temp_f19_2;
                                                            ((s32)0);
                                                            if ((temp_f19_2 == -var_f9) && (var_f7 > var_f30)) {
                                                                var_f30 = var_f7;
                                                                var_r17 = *var_r19;
                                                                var_f29 = var_f9;
                                                                var_r15 = -1U;
                                                            }
                                                        } else {
                                                            temp_r5 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xE) * 0xC));
                                                            temp_f11_2 = sp80 - M2C_FIELD(temp_r5, f32 *, 4);
                                                            temp_f8_3 = sp7C - M2C_FIELD(temp_r5, f32 *, 0);
                                                            temp_f9_3 = sp84 - M2C_FIELD(temp_r5, f32 *, 8);
                                                            temp_f7_2 = -((temp_f9_3 * sp60) + ((temp_f8_3 * sp58) + (temp_f11_2 * sp5C)));
                                                            temp_f11_3 = (sp5C * temp_f7_2) + temp_f11_2;
                                                            temp_f8_4 = (sp58 * temp_f7_2) + temp_f8_3;
                                                            temp_f9_4 = (sp60 * temp_f7_2) + temp_f9_3;
                                                            temp_f7_3 = (temp_f9_4 * temp_f9_4) + ((temp_f8_4 * temp_f8_4) + (temp_f11_3 * temp_f11_3));
                                                            if (temp_f7_3 > lbl_80387DB0) {
                                                                temp_f6_8 = (f32) __frsqrte(temp_f7_3);
                                                                sp4C = temp_f8_4 * temp_f6_8;
                                                                sp50 = temp_f11_3 * temp_f6_8;
                                                                sp54 = temp_f9_4 * temp_f6_8;
                                                            }
                                                            temp_r5_2 = M2C_FIELD(temp_r4, s16 *, 0xA) * 0xC;
                                                            var_f7 = sp58;
                                                            var_f8 = sp60;
                                                            temp_f9_5 = (sp78 * var_f8) + ((sp70 * var_f7) + (sp74 * sp5C));
                                                            temp_f20 = M2C_FIELD(temp_r22 + temp_r5_2, M2C_UNK *, 0) - M2C_FIELD(temp_r3_4, f32 *, 0);
                                                            temp_f13_3 = M2C_FIELD(temp_r22 + (temp_r5_2 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r3_4, f32 *, 4);
                                                            sp64 = temp_f20;
                                                            temp_f10_3 = M2C_FIELD(temp_r22 + (temp_r5_2 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r3_4, f32 *, 8);
                                                            sp68 = temp_f13_3;
                                                            sp6C = temp_f10_3;
                                                            ((s32)0);
                                                            if (temp_f9_5 == lbl_80387DA4) {
                                                                ((s32)0);
                                                                if (temp_f9_5 == ((temp_f10_3 * var_f8) + ((temp_f20 * var_f7) + (temp_f13_3 * sp5C)))) {
                                                                    fn_80013160(temp_f1_5, temp_f2_3);
                                                                    var_f12 = lbl_80387DA4;
                                                                    temp_f6_9 = (sp3C * sp3C) + ((sp34 * sp34) + (sp38 * sp38));
                                                                    if (temp_f6_9 > var_f12) {
                                                                        var_f12 = (f32) __frsqrte(temp_f6_9);
                                                                    }
                                                                    var_f8 = sp4C;
                                                                    var_f7 = (sp78 * sp54) + ((sp70 * var_f8) + (sp74 * sp50));
                                                                    temp_f6_10 = var_f12 - var_f7;
                                                                    ((s32)0);
                                                                    if ((var_f7 == -var_f12) && (temp_f6_10 > var_f28)) {
                                                                        var_f28 = temp_f6_10;
                                                                        var_r16 = *var_r19;
                                                                        var_f27 = var_f12;
                                                                        var_r15 = 2;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    } else {
                                                        temp_r5_3 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xC) * 0xC));
                                                        temp_f11_4 = sp80 - M2C_FIELD(temp_r5_3, f32 *, 4);
                                                        temp_f8_5 = sp7C - M2C_FIELD(temp_r5_3, f32 *, 0);
                                                        temp_f9_6 = sp84 - M2C_FIELD(temp_r5_3, f32 *, 8);
                                                        temp_f7_4 = -((temp_f9_6 * sp60) + ((temp_f8_5 * sp58) + (temp_f11_4 * sp5C)));
                                                        temp_f11_5 = (sp5C * temp_f7_4) + temp_f11_4;
                                                        temp_f8_6 = (sp58 * temp_f7_4) + temp_f8_5;
                                                        temp_f9_7 = (sp60 * temp_f7_4) + temp_f9_6;
                                                        temp_f7_5 = (temp_f9_7 * temp_f9_7) + ((temp_f8_6 * temp_f8_6) + (temp_f11_5 * temp_f11_5));
                                                        if (temp_f7_5 > lbl_80387DB0) {
                                                            temp_f6_11 = (f32) __frsqrte(temp_f7_5);
                                                            sp4C = temp_f8_6 * temp_f6_11;
                                                            sp50 = temp_f11_5 * temp_f6_11;
                                                            sp54 = temp_f9_7 * temp_f6_11;
                                                        }
                                                        temp_r5_4 = M2C_FIELD(temp_r4, s16 *, 0xE) * 0xC;
                                                        var_f7 = sp58;
                                                        var_f8 = sp60;
                                                        temp_f9_8 = (sp78 * var_f8) + ((sp70 * var_f7) + (sp74 * sp5C));
                                                        temp_f20_2 = M2C_FIELD(temp_r22 + temp_r5_4, M2C_UNK *, 0) - M2C_FIELD(temp_r3_3, f32 *, 0);
                                                        temp_f13_4 = M2C_FIELD(temp_r22 + (temp_r5_4 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r3_3, f32 *, 4);
                                                        sp64 = temp_f20_2;
                                                        temp_f10_4 = M2C_FIELD(temp_r22 + (temp_r5_4 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r3_3, f32 *, 8);
                                                        sp68 = temp_f13_4;
                                                        sp6C = temp_f10_4;
                                                        ((s32)0);
                                                        if (temp_f9_8 == lbl_80387DA4) {
                                                            ((s32)0);
                                                            if (temp_f9_8 == ((temp_f10_4 * var_f8) + ((temp_f20_2 * var_f7) + (temp_f13_4 * sp5C)))) {
                                                                fn_80013160(temp_f1_4, temp_f2_2);
                                                                var_f12_2 = lbl_80387DA4;
                                                                temp_f6_12 = (sp30 * sp30) + ((sp28 * sp28) + (sp2C * sp2C));
                                                                if (temp_f6_12 > var_f12_2) {
                                                                    var_f12_2 = (f32) __frsqrte(temp_f6_12);
                                                                }
                                                                var_f8 = sp4C;
                                                                var_f7 = (sp78 * sp54) + ((sp70 * var_f8) + (sp74 * sp50));
                                                                temp_f6_13 = var_f12_2 - var_f7;
                                                                ((s32)0);
                                                                if ((var_f7 == -var_f12_2) && (temp_f6_13 > var_f28)) {
                                                                    var_f28 = temp_f6_13;
                                                                    var_r16 = *var_r19;
                                                                    var_f27 = var_f12_2;
                                                                    var_r15 = 1;
                                                                }
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    temp_r5_5 = (void *) (temp_r22 + (M2C_FIELD(temp_r4, s16 *, 0xA) * 0xC));
                                                    temp_f11_6 = sp80 - M2C_FIELD(temp_r5_5, f32 *, 4);
                                                    temp_f8_7 = sp7C - M2C_FIELD(temp_r5_5, f32 *, 0);
                                                    temp_f9_9 = sp84 - M2C_FIELD(temp_r5_5, f32 *, 8);
                                                    temp_f7_6 = -((temp_f9_9 * sp60) + ((temp_f8_7 * sp58) + (temp_f11_6 * sp5C)));
                                                    temp_f11_7 = (sp5C * temp_f7_6) + temp_f11_6;
                                                    temp_f8_8 = (sp58 * temp_f7_6) + temp_f8_7;
                                                    temp_f9_10 = (sp60 * temp_f7_6) + temp_f9_9;
                                                    temp_f7_7 = (temp_f9_10 * temp_f9_10) + ((temp_f8_8 * temp_f8_8) + (temp_f11_7 * temp_f11_7));
                                                    if (temp_f7_7 > lbl_80387DB0) {
                                                        temp_f6_14 = (f32) __frsqrte(temp_f7_7);
                                                        sp4C = temp_f8_8 * temp_f6_14;
                                                        sp50 = temp_f11_7 * temp_f6_14;
                                                        sp54 = temp_f9_10 * temp_f6_14;
                                                    }
                                                    temp_r5_6 = M2C_FIELD(temp_r4, s16 *, 0xC) * 0xC;
                                                    var_f7 = sp58;
                                                    var_f8 = sp60;
                                                    temp_f9_11 = (sp78 * var_f8) + ((sp70 * var_f7) + (sp74 * sp5C));
                                                    temp_f20_3 = M2C_FIELD(temp_r22 + temp_r5_6, M2C_UNK *, 0) - M2C_FIELD(temp_r3_2, f32 *, 0);
                                                    temp_f13_5 = M2C_FIELD(temp_r22 + (temp_r5_6 + 4), M2C_UNK *, 0) - M2C_FIELD(temp_r3_2, f32 *, 4);
                                                    sp64 = temp_f20_3;
                                                    temp_f10_5 = M2C_FIELD(temp_r22 + (temp_r5_6 + 8), M2C_UNK *, 0) - M2C_FIELD(temp_r3_2, f32 *, 8);
                                                    sp68 = temp_f13_5;
                                                    sp6C = temp_f10_5;
                                                    ((s32)0);
                                                    if (temp_f9_11 == lbl_80387DA4) {
                                                        ((s32)0);
                                                        if (temp_f9_11 == ((temp_f10_5 * var_f8) + ((temp_f20_3 * var_f7) + (temp_f13_5 * sp5C)))) {
                                                            fn_80013160(temp_f1_3, temp_f2);
                                                            var_f12_3 = lbl_80387DA4;
                                                            temp_f6_15 = (sp24 * sp24) + ((sp1C * sp1C) + (sp20 * sp20));
                                                            if (temp_f6_15 > var_f12_3) {
                                                                var_f12_3 = (f32) __frsqrte(temp_f6_15);
                                                            }
                                                            var_f8 = sp4C;
                                                            var_f7 = (sp78 * sp54) + ((sp70 * var_f8) + (sp74 * sp50));
                                                            temp_f6_16 = var_f12_3 - var_f7;
                                                            ((s32)0);
                                                            if ((var_f7 == -var_f12_3) && (temp_f6_16 > var_f28)) {
                                                                var_f28 = temp_f6_16;
                                                                var_r16 = *var_r19;
                                                                var_f27 = var_f12_3;
                                                                var_r15 = 0;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            var_r19 += 2;
                                            goto loop_88;
                                        }
                                        var_r23 += 1;
                                        goto loop_90;
                                    }
                                    var_r25 += 1;
                                    goto loop_92;
                                }
                                var_r24 += 1;
                                goto loop_94;
                            }
                        }
                    }
                }
            }
        }
    }
    ((s32)0);
    if (var_f30 == lbl_80387DA4) {
        var_f30 = var_f28;
        var_r17 = var_r16;
        var_f29 = var_f27;
    } else {
        var_r15 = -1U;
    }
    temp_f19_3 = var_f29 - var_f30;
    ((s32)0);
    if (var_f30 == lbl_80387DA4) {
        var_f30 = lbl_80387DB4;
    }
    lbl_80385D90 = var_f29;
    lbl_80385D88 = (s32) var_r17;
    if (sp18 != NULL) {
        M2C_FIELD(sp18, s16 *, 0) = -1;
        M2C_FIELD(sp18, s16 *, 4) = var_r17;
        M2C_FIELD(sp18, s16 *, 2) = -1;
        if (((s32) sp8 < 0) || ((s32) sp8 >= 0x2D0)) {
            var_r0_2 = lbl_80385D98;
        } else {
            temp_r4_2 = (void *) (*(spE4 + spF8));
            if (!temp_r4_2) {
                var_r0_2 = lbl_80385D98;
            } else if ((var_r17 < 0) || (var_r17 >= (s16) M2C_FIELD(temp_r4_2, s16 *, 0x20))) {
                var_r0_2 = lbl_80385D98;
            } else {
                var_r0_2 = (s16) (s8) M2C_FIELD(M2C_FIELD(temp_r4_2, s32 *, 0x50) + ((var_r17 * 0x10) + 8), M2C_UNK *, 0);
            }
        }
        M2C_FIELD(sp18, s16 *, 6) = var_r0_2;
        fn_800672D8(sp8, spC, sp10, (u32) var_r17, (u32) (sp18 + 8), var_r15, sp14 + 0x24, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), lbl_80387DA4, var_f7, var_f8);
        if (var_f30 > lbl_80387DA4) {
            M2C_FIELD(sp18, f32 *, 0x14) = (f32) -((temp_f19_3 * M2C_FIELD(sp18, f32 *, 8)) - M2C_FIELD(sp14, f32 *, 0x24));
            M2C_FIELD(sp18, f32 *, 0x18) = (f32) -((temp_f19_3 * M2C_FIELD(sp18, f32 *, 0xC)) - M2C_FIELD(sp14, f32 *, 0x28));
            if (M2C_FIELD(sp18, f32 *, 0x18)) M2C_FIELD(sp18, f32 *, 0x1C) = (f32) -((temp_f19_3 * M2C_FIELD(sp18, f32 *, 0x10)) - M2C_FIELD(sp14, f32 *, 0x2C));
        }
        M2C_FIELD(sp18, f32 *, 0x2C) = var_f30;
        M2C_FIELD(sp18, f32 *, 0x20) = (f32) lbl_80387DA4;
        M2C_FIELD(sp18, f32 *, 0x24) = (f32) lbl_80387DA4;
        M2C_FIELD(sp18, f32 *, 0x28) = (f32) lbl_80387DA4;
        M2C_FIELD(sp18, s32 *, 0x30) = 0;
    }
    ((s32)0);
    return M2C_BITWISE(u32, var_f30);
}
