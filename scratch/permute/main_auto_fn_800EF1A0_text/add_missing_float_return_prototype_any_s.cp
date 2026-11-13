#include "types.h"
extern u32 saved_reg_lr;

extern const f32 lbl_803898F0;
extern f32 lbl_80389910;
extern const f32 lbl_80389914;
extern const f32 lbl_80389920;

    extern M2C_UNK fn_801F9500();
extern M2C_UNK fn_800C93A0(...);
u32 fn_800EF1A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp90;
    f64 temp_f2;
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
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 sp44;
    s32 temp_r21;
    s32 temp_r4;
    s32 var_r18_2;
    s32 var_r20;
    s32 var_r22;
    s32 var_r23;
    s32 var_r25;
    s32 var_r30;
    s32 var_r31;
    s8 var_r19;
    u32 temp_r15;
    u32 var_r24;
    u32 var_r3;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4_2;
    u8 *var_r25_2;
    u8 *var_r18;

    u32 sp70;
    u32 sp6C;
    u32 sp68;
    u32 sp5C;
    u32 sp64;
    u32 sp60;
    u32 sp4C;
    u32 sp48;
    u32 sp50;
    u32 sp58;
    u32 sp54;
    var_r3 = arg0;
    temp_r15 = var_r3;
    if ((s32) arg1 >= 2) {
        if (arg2 == 0) {
            return var_r3;
        }
        var_r3 = 0;
        M2C_FIELD(temp_r15, s32 *, 0x178) = 0;
        temp_f0 = farg0 * lbl_80389914;
        sp90 = arg3 + 1;
        temp_f25 = lbl_803898F0;
        var_r24 = arg2;
        temp_f21 = 2.0f * temp_f0;
        M2C_FIELD(temp_r15, s32 *, 0x174) = (s32) (temp_r15 + 0x84);
        temp_f20 = -temp_f0;
        temp_f26 = lbl_80389910;
        var_r23 = 0;
        var_r31 = 0;
        var_r22 = 0;
loop_23:
        if ((var_r22 < (s32) (arg1 - 1)) && ((s32) M2C_FIELD(temp_r15, s32 *, 0x178) < 0x14)) {
            var_r3 = arg3 + var_r23;
            if ((s32) (var_r3 + 1) < 0x14) {
                temp_f7 = M2C_FIELD(var_r24, f32 *, 0xC) - M2C_FIELD(var_r24, f32 *, 0);
                temp_f6 = M2C_FIELD(var_r24, f32 *, 0x10) - M2C_FIELD(var_r24, f32 *, 4);
                temp_f5 = M2C_FIELD(var_r24, f32 *, 0x14) - M2C_FIELD(var_r24, f32 *, 8);
                temp_f3 = (f32) temp_f6;
                sp14 = temp_f25;
                sp18 = temp_f26;
                sp1C = temp_f25;
                temp_f4 = (f32) ((f64) (f32) temp_f7 / (f64) arg3);
                temp_f2 = (f64) temp_f3 / (f64) arg3;
                *((s32 *) &sp38) = temp_f7;
                *((s32 *) &sp38) = temp_f4;
                sp3C = temp_f6;
                sp40 = temp_f5;
                sp20 = sp14;
                sp24 = sp18;
                sp28 = sp1C;
                sp2C = sp38;
                temp_f1 = (f32) temp_f2;
                sp3C = temp_f1;
                sp40 = (f32) ((f64) (f32) temp_f5 / (f64) arg3);
                sp30 = sp3C;
                sp34 = sp40;
                fn_800C93A0(temp_f1, (f32) temp_f2, temp_f3, temp_f4, temp_f5, temp_f6, temp_f7, ((s32)0));
                temp_r21 = var_r23;
                var_r18 = (unsigned char *)(temp_r15 + var_r31);
                M2C_FIELD(temp_r15 + ((M2C_FIELD(temp_r15, s32 *, 0x178) * 4) + 0x34), M2C_UNK *, 0) = (s8) sp90;
                var_r25 = 0;
loop_9:
                if (var_r25 < (s32) arg3) {
                    M2C_FIELD(var_r18, f32 *, 0x84) = (f32) (M2C_FIELD(var_r24, f32 *, 0) + (sp38 * (f32) var_r25));
                    M2C_FIELD(var_r18, f32 *, 0x88) = (f32) (M2C_FIELD(var_r24, f32 *, 4) + (sp3C * (f32) var_r25));
                    M2C_FIELD(var_r18, f32 *, 0x8C) = (f32) (M2C_FIELD(var_r24, f32 *, 8) + (sp40 * (f32) var_r25));
                    if ((arg4 == 0) || (var_r25 != 0)) {
                        temp_f29 = temp_f20 + ((temp_f21 * (f32) fn_801F9500()) / lbl_80389920);
                        temp_f22 = temp_f20 + ((temp_f21 * (f32) fn_801F9500()) / lbl_80389920);
                        M2C_FIELD(var_r18, f32 *, 0x84) = (f32) (M2C_FIELD(var_r18, f32 *, 0x84) + (sp68 + ((lbl_803898F0 * sp5C) + ((temp_f22 * sp44) + (temp_f29 * sp50)))));
                        M2C_FIELD(var_r18, f32 *, 0x88) = (f32) (M2C_FIELD(var_r18, f32 *, 0x88) + (sp6C + ((lbl_803898F0 * sp60) + ((temp_f22 * sp48) + (temp_f29 * sp54)))));
                        M2C_FIELD(var_r18, f32 *, 0x8C) = (f32) (M2C_FIELD(var_r18, f32 *, 0x8C) + (sp70 + ((lbl_803898F0 * sp64) + ((temp_f22 * sp4C) + (temp_f29 * sp58)))));
                    }
                    var_r25 += 1;
                    var_r18 += 0xC;
                    var_r23 += 1;
                    var_r31 += 0xC;
                    goto loop_9;
                }
                temp_r3 = (void *) (temp_r15 + (var_r31 + 0x84));
                var_r23 += 1;
                M2C_FIELD(temp_r3, f32 *, 0) = (f32) M2C_FIELD(var_r24, f32 *, 0xC);
                var_r30 = var_r23 * 0xC;
                var_r20 = 1;
                var_r31 += 0xC;
                M2C_FIELD(temp_r3, f32 *, 4) = (f32) M2C_FIELD(var_r24, f32 *, 0x10);
                M2C_FIELD(temp_r3, f32 *, 8) = (f32) M2C_FIELD(var_r24, f32 *, 0x14);
                var_r3 = (u32) M2C_FIELD(temp_r15, s32 *, 0x178);
                M2C_FIELD(temp_r15, s32 *, 0x178) = (s32) (var_r3 + 1);
loop_19:
                if ((var_r20 < (s32) arg3) && ((s32) M2C_FIELD(temp_r15, s32 *, 0x178) < 0x14) && ((s32) (var_r23 + 2) < 0x14)) {
                    /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    var_r3 = fn_801F9500();
                    if (((s32) ((arg3 - 1) * var_r3) / 32768) == 0) {
                        var_r19 = ((s32) ((arg3 - var_r20) * fn_801F9500()) / 32768) + 2;
                        if ((s32) (var_r23 + var_r19) >= 0x14) {
                            var_r19 = 0x14 - var_r23;
                        }
                        temp_r4 = var_r30 + 0x84;
                        var_r30 += 0xC;
                        temp_r4_2 = (void *) (temp_r15 + temp_r4);
                        M2C_FIELD(temp_r15 + ((M2C_FIELD(temp_r15, s32 *, 0x178) * 4) + 0x34), M2C_UNK *, 0) = var_r19;
                        var_r25_2 = (unsigned char *) (temp_r15 + var_r30);
                        temp_f30 = lbl_80389920;
                        var_r18_2 = 1;
                        temp_r3_2 = (void *) (temp_r15 + ((temp_r21 + var_r20) * 0xC));
                        temp_f31 = lbl_803898F0;
                        var_r23 += 1;
                        var_r31 += 0xC;
                        M2C_FIELD(temp_r4_2, f32 *, 0) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x84);
                        M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x88);
                        M2C_FIELD(temp_r4_2, f32 *, 8) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x8C);
loop_16:
                        if (var_r19 > var_r18_2) {
                            M2C_FIELD(var_r25_2, f32 *, 0x84) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x78) + sp38);
                            M2C_FIELD(var_r25_2, f32 *, 0x88) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x7C) + sp3C);
                            M2C_FIELD(var_r25_2, f32 *, 0x8C) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x80) + sp40);
                            temp_f24 = temp_f20 + ((temp_f21 * (f32) fn_801F9500()) / temp_f30);
                            temp_f5_2 = (f32) temp_f24;
                            var_r18_2 += 1;
                            var_r23 += 1;
                            temp_f6_2 = (f32) fn_801F9500();
                            spC = temp_f24;
                            var_r31 += 0xC;
                            var_r30 += 0xC;
                            temp_f13 = temp_f20 + ((temp_f21 * temp_f6_2) / temp_f30);
                            sp10 = temp_f31;
                            temp_f24_2 = (f32) temp_f13;
                            sp8 = temp_f13;
                            M2C_FIELD(var_r25_2, f32 *, 0x84) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x84) + (sp68 + ((temp_f31 * sp5C) + ((temp_f24_2 * sp44) + (temp_f5_2 * sp50)))));
                            M2C_FIELD(var_r25_2, f32 *, 0x88) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x88) + (sp6C + ((temp_f31 * sp60) + ((temp_f24_2 * sp48) + (temp_f5_2 * sp54)))));
                            M2C_FIELD(var_r25_2, f32 *, 0x8C) = (f32) (M2C_FIELD(var_r25_2, f32 *, 0x8C) + (sp70 + ((temp_f31 * sp64) + ((temp_f24_2 * sp4C) + (temp_f5_2 * sp58)))));
                            var_r25_2 += 0xC;
                            goto loop_16;
                        }
                        var_r3 = (u32) M2C_FIELD(temp_r15, s32 *, 0x178);
                        M2C_FIELD(temp_r15, s32 *, 0x178) = (s32) (var_r3 + 1);
                    }
                    var_r20 += 1;
                    goto loop_19;
                }
                var_r24 += 0xC;
                var_r22 += 1;
                goto loop_23;
            }
        }
        /* Duplicate return node #26. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
