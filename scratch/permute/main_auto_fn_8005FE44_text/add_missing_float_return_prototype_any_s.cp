#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B86A8;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern const f64 lbl_80387DA8;
extern f64 lbl_80387DC8;
extern f32 lbl_80387DD0;
extern const f32 lbl_80387DD4;

extern M2C_UNK fn_80013454(...);
extern M2C_UNK fn_800131C4(...);
extern M2C_UNK fabs(...);
u32 fn_8005FE44(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u32 sp54;
    u32 sp50;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 temp_f18;
    f32 sp20;
    f32 sp1C;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r3;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f15;
    f32 temp_f17;
    f32 sp24;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f16;
    f32 var_f2;
    f32 var_f3;
    f64 var_f1;
    s16 *var_r26;
    s32 temp_r3_2;
    s32 temp_r20;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 var_r29;
    u32 temp_r25;
    u32 temp_r3;
    void *temp_r18;
    void *temp_r18_2;
    u8 *var_r28;
    u8 *var_r27;

    u32 sp18;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_FIELD(arg2, M2C_UNK *, 0) = -1;
    var_f16 = farg0;
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x40);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x44);
    *((s32 *) &sp38) = temp_f5;
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x4C);
    sp3C = temp_f4;
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x58);
    sp40 = temp_f3;
    temp_f14 = M2C_FIELD(arg0, f32 *, 0x48);
    /* add `extern f32 fn_80013454(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80013454(farg0, farg1, temp_f3, temp_f4, temp_f5, farg5);
    temp_f6 = M2C_FIELD(arg1, f32 *, 0) - sp38;
    temp_f5_2 = M2C_FIELD(arg1, f32 *, 8) - temp_f3;
    sp2C = temp_f6;
    sp34 = temp_f5_2;
    if ((((temp_f6 * temp_f6) + (temp_f5_2 * temp_f5_2)) > (temp_f14 * temp_f14)) || (((s32)0), ((M2C_FIELD(arg1, f32 *, 4) == (sp3C - temp_f14)) != 0)) || (((s32)0), ((var_f16 == (sp3C + temp_f14)) != 0))) {
        return temp_r3;
    }
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0);
    temp_f1 = M2C_FIELD(arg0, f32 *, 4);
    temp_f5_3 = M2C_FIELD(arg0, f32 *, 8);
    var_f3 = (temp_f5_3 * temp_f5_3) + ((temp_f3_2 * temp_f3_2) + (temp_f1 * temp_f1));
    temp_f17 = lbl_80387DD0 * var_f3;
    if (lbl_80387DA4 == temp_f17) {
        var_f1 = lbl_80387DA8;
    } else {
        var_f1 = (f64) temp_f17 * __frsqrte(temp_f17);
    }
    var_r3 = &lbl_802B86A8;
    temp_f18 = (f32) var_f1;
    sp54 = (u32) M2C_FIELD(arg0, s16 *, 0x18);
    var_r29 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
    temp_f19 = M2C_FIELD(arg0, f32 *, 0);
    temp_f20 = lbl_80387DD4;
    temp_f22 = M2C_FIELD(arg0, f32 *, 0x24);
    temp_f23 = M2C_FIELD(arg0, f32 *, 4);
    temp_f24 = M2C_FIELD(arg0, f32 *, 0x28);
    temp_f15 = M2C_FIELD(arg0, f32 *, 8);
    temp_f14_2 = M2C_FIELD(arg0, f32 *, 0x2C);
    temp_f27 = M2C_FIELD(arg1, f32 *, 0);
    temp_f28 = M2C_FIELD(arg1, f32 *, 8);
    sp50 = (u32) M2C_FIELD(arg0, s16 *, 0x1A);
loop_43:
    if (var_r29 >= 0) {
        var_r3 = (M2C_UNK *) sp50;
        var_r28 = (unsigned char *) (var_r3 - 1);
loop_41:
        if ((int) var_r28 >= 0) {
            var_r3 = (M2C_UNK *) sp54;
            var_r27 = (unsigned char *) (var_r3 - 1);
loop_39:
            if ((int) var_r27 >= 0) {
                sp3C = (temp_f23 * (temp_f20 + (f32)(u32) var_r28)) + temp_f24;
                sp40 = (temp_f15 * (temp_f20 + (f32) var_r29)) + temp_f14_2;
  temp_f1_2 = (temp_f19 * (temp_f20 + (f32)(u32) var_r27)) + temp_f22;
   sp38 = temp_f1_2;
                var_r3 = (int *) (fn_80013454(temp_f1_2, ((s32)0), var_f3, ((s32)0), ((s32)0), ((s32)0)));
                temp_f5_4 = temp_f27 - sp38;
                temp_f4_2 = temp_f28 - sp40;
                var_f3 = temp_f5_4 * temp_f5_4;
                sp2C = temp_f5_4;
                sp34 = temp_f4_2;
                ((s32)0);
                if ((var_f3 + (temp_f4_2 * temp_f4_2)) == temp_f17) {
                    temp_f4_3 = sp3C;
                    var_f3 = M2C_FIELD(arg1, f32 *, 4);
                    ((s32)0);
                    if (var_f3 == (temp_f4_3 - temp_f18)) {
                        ((s32)0);
                        if (var_f16 == (temp_f4_3 + temp_f18)) {
                            temp_r20 = M2C_FIELD(arg0, s32 *, 0x50);
                            temp_f29 = M2C_FIELD(arg1, f32 *, 0);
                            temp_f30 = M2C_FIELD(arg1, f32 *, 8);
                            temp_f31 = lbl_80387DA4;
                            var_r3 = (int *) (M2C_FIELD(arg0, s32 *, 0x54) + ((s32) (var_r27 + (M2C_FIELD(arg0, s16 *, 0x18) * (var_r29 + ((s32) var_r28 * M2C_FIELD(arg0, s16 *, 0x1C))))) * 4));
                            var_r26 = M2C_FIELD(var_r3, s16 **, 0);
                            temp_r25 = M2C_FIELD(var_r3, u32 *, 4);
loop_37:
                            if ((u32) var_r26 != temp_r25) {
                                temp_r18 = (void *) (temp_r20 + (*var_r26 * 0x10));
                                temp_r7 = M2C_FIELD(temp_r18, s16 *, 0xA) * 0xC;
                                sp38 = M2C_FIELD(temp_r31 + temp_r7, M2C_UNK *, 0);
                                sp3C = M2C_FIELD(temp_r31 + (temp_r7 + 4), M2C_UNK *, 0);
                                temp_f1_3 = M2C_FIELD(temp_r31 + (temp_r7 + 8), M2C_UNK *, 0);
                                sp40 = temp_f1_3;
                                var_r3 = (int *) (fn_80013454(temp_f1_3, ((s32)0), var_f3, ((s32)0), ((s32)0), ((s32)0)));
                                temp_f3_3 = sp38 - temp_f29;
                                temp_f1_4 = sp40 - temp_f30;
                                sp2C = temp_f3_3;
                                sp34 = temp_f1_4;
                                temp_f5_5 = ((s32)0);
                                ((s32)0);
                                if ((temp_f5_5 == temp_f31) || (var_f3 = (temp_f3_3 * temp_f3_3) + (temp_f1_4 * temp_f1_4), ((s32)0), ((var_f3 == (temp_f5_5 * temp_f5_5)) != 0))) {
                                    temp_f4_4 = sp3C;
                                    var_f3 = M2C_FIELD(arg1, f32 *, 4);
                                    ((s32)0);
                                    if (var_f3 == (temp_f4_4 - temp_f5_5)) {
                                        ((s32)0);
                                        if (var_f16 == (temp_f4_4 + temp_f5_5)) {
                                            temp_r7_2 = M2C_FIELD(temp_r18, s16 *, 0xC) * 0xC;
                                            sp2C = M2C_FIELD(temp_r31 + temp_r7_2, M2C_UNK *, 0);
                                            sp30 = M2C_FIELD(temp_r31 + (temp_r7_2 + 4), M2C_UNK *, 0);
                                            temp_f1_5 = M2C_FIELD(temp_r31 + (temp_r7_2 + 8), M2C_UNK *, 0);
                                            sp34 = temp_f1_5;
                                            var_r3 = (int *) (fn_80013454(temp_f1_5, ((s32)0), var_f3, temp_f4_4, temp_f5_5, ((s32)0)));
                                            temp_f8 = sp40;
                                            temp_f4_5 = sp2C - sp38;
                                            temp_f6_2 = sp34 - temp_f8;
                                            temp_f5_6 = M2C_FIELD(arg1, f32 *, 0) - sp38;
                                            var_f3 = (temp_f6_2 * temp_f5_6) - (temp_f4_5 * (M2C_FIELD(arg1, f32 *, 8) - temp_f8));
                                            ((s32)0);
                                            if (var_f3 == lbl_80387DA4) {
                                                temp_r7_3 = M2C_FIELD(temp_r18, s16 *, 0xE) * 0xC;
                                                sp20 = M2C_FIELD(temp_r31 + temp_r7_3, M2C_UNK *, 0);
                                                sp24 = M2C_FIELD(temp_r31 + (temp_r7_3 + 4), M2C_UNK *, 0);
                                                temp_f1_6 = M2C_FIELD(temp_r31 + (temp_r7_3 + 8), M2C_UNK *, 0);
                                                sp28 = temp_f1_6;
                                                var_r3 = (int *) (fn_80013454(temp_f1_6, ((s32)0), var_f3, temp_f4_5, temp_f5_6, temp_f6_2));
                                                temp_f1_7 = sp34;
                                                temp_f4_6 = M2C_FIELD(arg1, f32 *, 8);
                                                var_f3 = sp28;
                                                temp_f6_3 = M2C_FIELD(arg1, f32 *, 0);
                                                ((s32)0);
                                                if ((((var_f3 - temp_f1_7) * (temp_f6_3 - sp2C)) - ((sp20 - sp2C) * (temp_f4_6 - temp_f1_7))) == lbl_80387DA4) {
                                                    var_f3 = ((sp40 - var_f3) * (temp_f6_3 - sp20)) - ((sp38 - sp20) * (temp_f4_6 - var_f3));
                                                    ((s32)0);
                                                    if (var_f3 == lbl_80387DA4) {
                                                        temp_r3_2 = M2C_FIELD(temp_r18, s16 *, 0);
                                                        temp_r18_2 = (void *) (temp_r31 + (M2C_FIELD(temp_r18, s16 *, 0xA) * 0xC));
                                                        if (temp_r3_2 > 0) {
                                                            var_r3 = (int *) (temp_r30 + ((temp_r3_2 - 1) * 6));
                                                            var_f2 = ((s32)0);
                                                            sp1C = var_f2;
                                                        } else {
                                                            var_r3 = (int *) (temp_r30 - ((temp_r3_2 + 1) * 6));
                                                            ((s32)0);
                                                            var_f2 = -((s32)0);
                                                            sp1C = var_f2;
                                                        }
                                                        if ((s16) lbl_80385DA4) {
                                                            var_r3 = (int *) (fn_800131C4(lbl_80387DA4, var_f2));
                                                        }
                                                        temp_f3_4 = fabs(sp18);
                                                        if (temp_f3_4 < (f32) lbl_80387DC8) {
                                                            sp8 = M2C_FIELD(temp_r18_2, f32 *, 0);
                                                            spC = M2C_FIELD(temp_r18_2, f32 *, 4);
                                                            temp_f1_8 = M2C_FIELD(temp_r18_2, f32 *, 8);
                                                            sp10 = temp_f1_8;
                                                            if ((s16) lbl_80385DA4) {
                                                                var_r3 = (int *) (fn_80013454(temp_f1_8, ((s32)0), temp_f3_4, ((s32)0), ((s32)0), ((s32)0)));
                                                            }
                                                            var_f3 = spC;
                                                        } else {
                                                            sp8 = M2C_FIELD(temp_r18_2, f32 *, 0);
                                                            spC = M2C_FIELD(temp_r18_2, f32 *, 4);
                                                            temp_f1_9 = M2C_FIELD(temp_r18_2, f32 *, 8);
                                                            sp10 = temp_f1_9;
                                                            if ((s16) lbl_80385DA4) {
                                                                var_r3 = (int *) (fn_80013454(temp_f1_9, ((s32)0), temp_f3_4, ((s32)0), ((s32)0), ((s32)0)));
                                                            }
                                                            temp_f9 = __fres(sp18);
                                                            var_f3 = (sp1C * temp_f9 * (sp10 - M2C_FIELD(arg1, f32 *, 8))) + ((sp14 * temp_f9 * (sp8 - M2C_FIELD(arg1, f32 *, 0))) + spC);
                                                        }
                                                        if ((var_f3 > var_f16) && (var_f3 < M2C_FIELD(arg1, f32 *, 4))) {
                                                            var_f16 = var_f3;
                                                            M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) *var_r26;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                var_r26 += 2;
                                goto loop_37;
                            }
                        }
                    }
                }
                var_r27 -= 1;
                goto loop_39;
            }
            var_r28 -= 1;
            goto loop_41;
        }
        var_r29 -= 1;
        goto loop_43;
    }
    return (u32) var_r3;
}
