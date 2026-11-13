#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B86A8;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern f32 lbl_80387DB0;
extern f64 lbl_80387DC8;
extern volatile f32 lbl_80387DD8;

extern M2C_UNK fn_800131C4(...);
extern M2C_UNK fn_80013454(...);
extern M2C_UNK fabs(...);
u32 fn_80060578(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f1;
    f32 var_f2;
    f32 var_f30;
    f32 var_f3;
    s16 *var_r19;
    s16 temp_r17;
    s16 temp_r20;
    s16 temp_r28;
    s16 temp_r3;
    s16 var_r3;
    s32 temp_r21;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r29;
    s32 var_r22;
    u32 temp_r16;
    u32 temp_r18;
    u32 var_r3_2;
    void *temp_r16_2;
    void *temp_r4;
    void *temp_r4_2;

    u32 sp18;
    var_r3_2 = arg0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = -1;
    temp_r16 = var_r3_2;
    var_f30 = farg0;
    ((s32)0);
    if ((M2C_FIELD(var_r3_2, f32 *, 0x34) + M2C_FIELD(&lbl_802B86A8, f32 *, 0x28)) == var_f30) {
        return var_r3_2;
    }
    temp_f4 = M2C_FIELD(arg1, f32 *, 0);
    temp_f3 = M2C_FIELD(arg1, f32 *, 4);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    sp20 = temp_f4;
    sp24 = temp_f3;
    sp28 = temp_f1;
    if ((s16) lbl_80385DA4) {
        var_r3_2 = fn_80013454(temp_f1, farg1, temp_f3, temp_f4, ((s32)0), ((s32)0));
    }
    temp_f5 = M2C_FIELD(temp_r16, f32 *, 0x2C);
    if ((sp28 < temp_f5) || (sp28 > M2C_FIELD(temp_r16, f32 *, 0x38)) || (temp_f7 = M2C_FIELD(temp_r16, f32 *, 0x24), (sp20 < temp_f7)) || (sp20 > M2C_FIELD(temp_r16, f32 *, 0x30))) {
        return var_r3_2;
    }
    temp_r23 = (s32) (M2C_FIELD(temp_r16, f32 *, 0x14) * (sp28 - temp_f5));
    var_r22 = (s32) (M2C_FIELD(temp_r16, f32 *, 0x10) * (sp24 - M2C_FIELD(temp_r16, f32 *, 0x28)));
    temp_r21 = (s32) (M2C_FIELD(temp_r16, f32 *, 0xC) * (sp20 - temp_f7));
    if ((temp_r23 < 0) || (temp_r23 >= (s16) M2C_FIELD(temp_r16, s16 *, 0x1C)) || (temp_r21 < 0) || (temp_r21 >= (s16) M2C_FIELD(temp_r16, s16 *, 0x18))) {
        return var_r3_2;
    }
    if (var_r22 < 0) {
        return var_r3_2;
    }
    var_r3 = M2C_FIELD(temp_r16, s16 *, 0x1A);
    if (var_r22 >= var_r3) {
        var_r22 = var_r3 - 1;
    }
    temp_r25 = M2C_FIELD(temp_r16, s32 *, 0x4C);
    temp_r24 = M2C_FIELD(temp_r16, s32 *, 0x58);
    temp_r29 = M2C_FIELD(temp_r16, s32 *, 0x50);
    temp_f31 = lbl_80387DB0;
    temp_r27 = M2C_FIELD(temp_r16, s32 *, 0x54);
    temp_r28 = M2C_FIELD(temp_r16, s16 *, 0x18);
    temp_r17 = M2C_FIELD(temp_r16, s16 *, 0x1C);
loop_49:
    if ((var_r22 >= 0) && ((s32) M2C_FIELD(arg2, M2C_UNK *, 0) < 0)) {
        var_r3 = temp_r27 + ((temp_r21 + (temp_r28 * (temp_r23 + (var_r22 * temp_r17)))) * 4);
        var_r19 = M2C_FIELD(var_r3, s16 **, 0);
        temp_r18 = M2C_FIELD(var_r3, u32 *, 4);
loop_47:
        if ((u32) var_r19 != temp_r18) {
            temp_r20 = *var_r19;
            var_r3 = temp_r29 + (temp_r20 * 0x10);
            if ((s16) M2C_FIELD(var_r3, s16 *, 0) > 0) {
                var_f1 = ((s32)0);
            } else {
                var_f1 = -((s32)0);
            }
            if ((var_f1 > temp_f31) && ((temp_r16_2 = (u8 *) temp_r25 + (M2C_FIELD(var_r3, s16 *, 0xA) * 0xC), temp_f6 = M2C_FIELD(temp_r16_2, f32 *, 0) - sp20, temp_f3_2 = M2C_FIELD(temp_r16_2, f32 *, 8) - sp28, temp_f4_2 = ((s32)0), ((s32)0), (temp_f4_2 == lbl_80387DA4)) || (((s32)0), ((((temp_f6 * temp_f6) + (temp_f3_2 * temp_f3_2)) == (temp_f4_2 * temp_f4_2)) != 0))) && ((((s32)0), (temp_f4_2 == lbl_80387DA4)) || (((s32)0), (((M2C_FIELD(&lbl_802B86A8, f32 *, 0x28) + (M2C_FIELD(temp_r16_2, f32 *, 4) + temp_f4_2)) == var_f30) != 0)))) {
                temp_f11 = M2C_FIELD(temp_r16_2, f32 *, 0);
                temp_f12 = M2C_FIELD(temp_r16_2, f32 *, 8);
                temp_r4 = (void *) (temp_r25 + (M2C_FIELD(var_r3, s16 *, 0xC) * 0xC));
                temp_f4_3 = M2C_FIELD(temp_r4, f32 *, 0);
                temp_f8 = M2C_FIELD(temp_r4, f32 *, 8);
                ((s32)0);
                if ((((temp_f8 - temp_f12) * (sp20 - temp_f11)) - ((temp_f4_3 - temp_f11) * (sp28 - temp_f12))) == lbl_80387DD8) {
                    temp_r4_2 = (void *) (temp_r25 + (M2C_FIELD(var_r3, s16 *, 0xE) * 0xC));
                    temp_f9 = M2C_FIELD(temp_r4_2, f32 *, 0);
                    temp_f10 = M2C_FIELD(temp_r4_2, f32 *, 8);
                    ((s32)0);
                    if ((((temp_f10 - temp_f8) * (sp20 - temp_f4_3)) - ((temp_f9 - temp_f4_3) * (sp28 - temp_f8))) == lbl_80387DD8) {
                        temp_f1_2 = ((temp_f12 - temp_f10) * (sp20 - temp_f9)) - ((temp_f11 - temp_f9) * (sp28 - temp_f10));
                        ((s32)0);
                        if (temp_f1_2 == lbl_80387DD8) {
                            temp_r3 = M2C_FIELD(var_r3, s16 *, 0);
                            if (0 < temp_r3) {
                                var_r3 = temp_r24 + ((temp_r3 - 1) * 6);
                                var_f2 = ((s32)0);
                                sp1C = var_f2;
                            } else {
                                var_r3 = temp_r24 - ((temp_r3 + 1) * 6);
                                ((s32)0);
                                var_f2 = -((s32)0);
                                sp1C = var_f2;
                            }
                            if ((s16) lbl_80385DA4) {
                                var_r3 = fn_800131C4(temp_f1_2, var_f2);
                            }
                            temp_f3_3 = fabs(sp18);
                            if (temp_f3_3 < (f32) lbl_80387DC8) {
                                sp8 = M2C_FIELD(temp_r16_2, f32 *, 0);
                                spC = M2C_FIELD(temp_r16_2, f32 *, 4);
                                temp_f1_3 = M2C_FIELD(temp_r16_2, f32 *, 8);
                                sp10 = temp_f1_3;
                                if ((s16) lbl_80385DA4 != 0) {
                                    var_r3 = fn_80013454(temp_f1_3, ((s32)0), temp_f3_3, ((s32)0), ((s32)0), ((s32)0));
                                }
                                var_f3 = spC;
                            } else {
                                sp8 = M2C_FIELD(temp_r16_2, f32 *, 0);
                                spC = M2C_FIELD(temp_r16_2, f32 *, 4);
                                temp_f1_4 = M2C_FIELD(temp_r16_2, f32 *, 8);
                                sp10 = temp_f1_4;
                                if ((s16) lbl_80385DA4) {
                                    /* add `extern f32 fn_80013454(s32);` at file scope if retail shows a bare `bl` with no conversion */
                                    var_r3 = fn_80013454(temp_f1_4, ((s32)0), temp_f3_3, ((s32)0), ((s32)0), ((s32)0));
                                }
                                temp_f9_2 = __fres(sp18);
                                var_f3 = (sp1C * temp_f9_2 * (sp10 - M2C_FIELD(arg1, f32 *, 8))) + ((sp14 * temp_f9_2 * (sp8 - M2C_FIELD(arg1, f32 *, 0))) + spC);
                            }
                            ((s32)0);
                            if ((var_f3 == M2C_FIELD(arg1, f32 *, 4)) && (var_f3 > var_f30)) {
                                M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) temp_r20;
                                var_f30 = var_f3;
                            }
                        }
                    }
                }
            }
            var_r19 += 2;
            goto loop_47;
        }
        var_r22 -= 1;
        goto loop_49;
    }
    return (u32) var_r3;
}
