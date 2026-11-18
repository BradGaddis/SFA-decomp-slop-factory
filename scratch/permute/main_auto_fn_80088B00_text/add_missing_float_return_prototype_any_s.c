#include "types.h"

u32 fn_80015A30(M2C_UNK *, s16, void *, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
M2C_UNK fn_8001CDA4(u32, u32);                      /* extern */
M2C_UNK fn_8015D214(M2C_UNK *, f32, f32);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022C7B0;
__declspec(section ".data") extern M2C_UNK lbl_8022C990;
__declspec(section ".data") extern M2C_UNK lbl_802CD9C0;
extern void *lbl_80385190;
extern f32 lbl_80385DD4;
extern f32 lbl_80385ED0;
extern const f32 lbl_80388400;
extern const f32 lbl_80388404;
extern const f32 lbl_80388408;
extern const f32 lbl_8038840C;
extern f32 lbl_80388410;
extern const f32 lbl_80388414;
extern const f32 lbl_80388420;
extern f32 lbl_80388424;

u32 fn_80088B00(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_f25;
    u32 saved_reg_lr;
    s32 sp1BC;                                      /* compiler-managed */
    s32 sp1B8;
    M2C_UNK spF0;
    f32 spEC;
    f32 spE8;
    f32 temp_f3_2;
    M2C_UNK spC0;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    M2C_UNK sp80;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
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
    s16 sp20;
    s16 sp1E;
    s16 sp1C;
    s32 sp18;
    s32 sp14;
    M2C_UNK sp10;
    M2C_UNK *var_r11;
    M2C_UNK *var_r24;
    M2C_UNK *var_r27;
    M2C_UNK *var_r8;
    f32 *var_r7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f31;
    f32 temp_f3;
    f32 spE4;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    s16 temp_r3;
    s16 temp_r4;
    s32 temp_r16;
    s32 temp_r17;
    s32 temp_r18;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r19_2;
    s32 var_r20;
    s32 var_r22;
    s32 var_r22_2;
    s32 var_r23;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r19;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;
    u32 var_r9;
    void *temp_r15;

    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x70) = (f64) saved_reg_f25;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x3D8);
    var_r3 = M2C_FIELD(arg0, s16 *, 0x38) * 0x50;
    temp_r15 = (u8 *)&lbl_8022C7B0 + var_r3;
    if (!(temp_f2 < lbl_80388400)) {
        if ((s8) M2C_FIELD(temp_r15, u8 *, 0x24) != 0) {
            var_f27 = lbl_80388404 - lbl_80385ED0;
        } else {
            var_f27 = lbl_80388404;
        }
        var_f27_2 = var_f27 * temp_f2;
        if ((s8) M2C_FIELD(temp_r15, u8 *, 0x26) != 0) {
            temp_f1 = M2C_FIELD(lbl_80385190, f32 *, 0);
            temp_ret = fn_8015F068((u32) (s32) (temp_f1 * M2C_FIELD(temp_r15, f32 *, 0x44)), (u32) &lbl_8022C7B0, temp_f1);
            temp_f1_2 = -((lbl_80388408 * M2C_FIELD(temp_r15, f32 *, 0x38) * (lbl_80388404 + M2C_BITWISE(f32, temp_ret))) - lbl_80388404);
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) (s32) (M2C_FIELD(lbl_80385190, f32 *, 4) * M2C_FIELD(temp_r15, f32 *, 0x48)), (u32) (u64) temp_ret, temp_f1_2);
            temp_f1_3 = -((lbl_80388408 * M2C_FIELD(temp_r15, f32 *, 0x3C) * (lbl_80388404 + M2C_BITWISE(f32, temp_ret_2))) - lbl_80388404);
            temp_ret_3 = fn_8015F068((u32) (s32) (M2C_FIELD(lbl_80385190, f32 *, 8) * M2C_FIELD(temp_r15, f32 *, 0x4C)), (u32) (u64) temp_ret_2, temp_f1_3);
            var_r3 = temp_ret_3;
            var_f27_2 = var_f27_2 * temp_f1_2 * temp_f1_3 * -((lbl_80388408 * M2C_FIELD(temp_r15, f32 *, 0x40) * (lbl_80388404 + M2C_BITWISE(f32, temp_ret_3))) - lbl_80388404) * lbl_8038840C;
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (var_f27_2 != lbl_80388400) {
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (var_f27_2 == lbl_80388404) {
                var_f27_2 = lbl_80388404;
            }
            temp_r3 = M2C_FIELD(temp_r15, s16 *, 0x2E);
            if (temp_r3 != 0) {
                fn_8017B684(temp_r3 + 0x10000000, (u32) &sp18, (u32) &sp14, (u32) &sp10);
                temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x2C);
                temp_f7 = M2C_FIELD(lbl_80385190, f32 *, 0x38);
                var_r11 = &lbl_802CD9C0;
                temp_f2_2 = -temp_f3;
                temp_f0 = M2C_FIELD(temp_r15, f32 *, 0x30);
                var_r9 = arg0;
                sp4C = temp_f0 * (temp_f3 + temp_f7);
                var_r3_2 = sp14 ^ 0x80000000;
                temp_f3_2 = M2C_FIELD(lbl_80385190, f32 *, 0x30);
                temp_f10 = M2C_FIELD(lbl_80385190, f32 *, 0x3C);
                temp_f2_3 = -temp_f3_2;
                var_r10 = 0;
                var_r4 = 0x43300000;
                sp50 = temp_f0 * (temp_f3_2 + temp_f10);
                temp_f6 = M2C_FIELD(lbl_80385190, f32 *, 0x34);
                temp_f12 = M2C_FIELD(lbl_80385190, f32 *, 0x40);
                temp_f2_4 = -temp_f6;
                sp58 = temp_f0 * (temp_f3 - temp_f7);
                sp5C = temp_f0 * (temp_f3_2 - temp_f10);
                sp64 = temp_f0 * (temp_f2_2 + temp_f7);
                sp68 = temp_f0 * (temp_f2_3 + temp_f10);
                sp54 = temp_f0 * (temp_f6 + temp_f12);
                sp60 = temp_f0 * (temp_f6 - temp_f12);
                sp6C = temp_f0 * (temp_f2_4 + temp_f12);
                sp70 = temp_f0 * (temp_f2_2 - temp_f7);
                sp74 = temp_f0 * (temp_f2_3 - temp_f10);
                sp78 = temp_f0 * (temp_f2_4 - temp_f12);
loop_14:
                if (var_r10 < (s16) M2C_FIELD(temp_r15, s16 *, 0x2C)) {
                    var_r8 = &lbl_8022C990;
                    var_r7 = &sp4C;
                    var_ctr = 2;
                    do {
                        M2C_FIELD(var_r11, f32 *, 0) = (f32) (M2C_FIELD(var_r9, f32 *, 0x3C) + M2C_FIELD(var_r7, f32 *, 0));
                        M2C_FIELD(var_r11, f32 *, 4) = (f32) (M2C_FIELD(var_r9, f32 *, 0x40) + M2C_FIELD(var_r7, f32 *, 4));
                        temp_f8 = M2C_FIELD(var_r7, f32 *, 0xC);
                        temp_f4 = M2C_FIELD(var_r9, f32 *, 0x44) + M2C_FIELD(var_r7, f32 *, 8);
                        temp_f7_2 = M2C_FIELD(var_r7, f32 *, 0x10);
                        temp_f6_2 = M2C_FIELD(var_r7, f32 *, 0x14);
                        var_r7 += 0x18;
                        M2C_FIELD(var_r11, f32 *, 8) = temp_f4;
                        temp_f0_2 = (f32) sp14 * M2C_FIELD(var_r8, f32 *, 4);
                        temp_f4_2 = M2C_FIELD(var_r8, f32 *, 8);
                        M2C_FIELD(var_r11, f32 *, 0x20) = (f32) ((f32) sp18 * M2C_FIELD(var_r8, f32 *, 0));
                        temp_f2_5 = M2C_FIELD(var_r8, f32 *, 0xC);
                        var_r8 += 0x10;
                        M2C_FIELD(var_r11, f32 *, 0x24) = temp_f0_2;
                        M2C_FIELD(var_r11, f32 *, 0x10) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x14) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x18) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x1C) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x30) = (f32) (M2C_FIELD(var_r9, f32 *, 0x3C) + temp_f8);
                        M2C_FIELD(var_r11, f32 *, 0x34) = (f32) (M2C_FIELD(var_r9, f32 *, 0x40) + temp_f7_2);
                        M2C_FIELD(var_r11, f32 *, 0x38) = (f32) (M2C_FIELD(var_r9, f32 *, 0x44) + temp_f6_2);
                        M2C_FIELD(var_r11, f32 *, 0x50) = (f32) ((f32) sp18 * temp_f4_2);
                        M2C_FIELD(var_r11, f32 *, 0x54) = (f32) ((f32) sp14 * temp_f2_5);
                        M2C_FIELD(var_r11, f32 *, 0x40) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x44) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x48) = (f32) lbl_80388404;
                        M2C_FIELD(var_r11, f32 *, 0x4C) = (f32) lbl_80388404;
                        var_r11 += 0x60;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r9 += 0x2C;
                    var_r10 += 1;
                    goto loop_14;
                }
                temp_f1_4 = M2C_FIELD(temp_r15, f32 *, 0x30);
                sp40 = temp_f1_4;
                var_f28 = lbl_80388410 * temp_f1_4;
            } else {
                fn_8016106C((u32) M2C_FIELD(temp_r15, s16 *, 0x2A), 3U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
                sp30 = lbl_80388414;
                sp34 = lbl_80388414;
                sp38 = lbl_80388414;
                sp3C = lbl_80388404;
                temp_ret_4 = fn_80160E14((u32) M2C_FIELD(temp_r15, s16 *, 0x2A), -1U, (u32) &sp30);
                var_r3_2 = temp_ret_4;
                var_r4 = (u32) (u64) temp_ret_4;
                var_f28 = lbl_80388410 * sp3C;
            }
            temp_f1_5 = M2C_FIELD(temp_r15, f32 *, 0);
            temp_f0_3 = M2C_FIELD(temp_r15, f32 *, 4);
            temp_f2_6 = M2C_FIELD(temp_r15, f32 *, 8);
            if (lbl_80388414 == ((temp_f2_6 * temp_f2_6) + ((temp_f1_5 * temp_f1_5) + (temp_f0_3 * temp_f0_3)))) {

            }
            fn_8001CDA4(var_r3_2, var_r4);
            temp_f9 = M2C_FIELD(temp_r15, f32 *, 0);
            temp_f10_2 = M2C_FIELD(temp_r15, f32 *, 4);
            temp_f11 = M2C_FIELD(temp_r15, f32 *, 8);
            temp_f3_3 = __fres(temp_f9);
            temp_f7_3 = ((M2C_FIELD(temp_r15, f32 *, 0x1C) * lbl_80385DD4) + var_f28) / temp_f9;
            sp1C = M2C_FIELD(lbl_80385190, s16 *, 0xC);
            temp_r4 = M2C_FIELD(lbl_80385190, s16 *, 0xE);
            sp20 = 0;
            sp1E = temp_r4;
            temp_f5 = lbl_80388404 + temp_f7_3;
            temp_f2_7 = ((lbl_80388420 * temp_f10_2) + ((lbl_80388408 * temp_f10_2) + M2C_FIELD(lbl_80385190, f32 *, 4))) * __fres(temp_f10_2);
            temp_f0_4 = __fres(temp_f11);
            temp_r17 = (s32) temp_f5;
            sp1B8 = (s32) (((lbl_80388420 * temp_f9) + ((lbl_80388408 * temp_f9) + M2C_FIELD(lbl_80385190, f32 *, 0))) * temp_f3_3);
            temp_r18 = -temp_r17;
            temp_r16 = (s32) (((lbl_80388420 * temp_f11) + ((lbl_80388408 * temp_f11) + M2C_FIELD(lbl_80385190, f32 *, 8))) * temp_f0_4);
            var_r3 = fn_80015A30(&sp80, temp_r4, lbl_80385190, temp_f2_7, temp_f5, lbl_80388420, temp_f7_3, lbl_80388404, temp_f9, temp_f10_2, temp_f11);
            temp_f31 = lbl_80388414;
            sp1BC = temp_r18;
loop_52:
            if (sp1BC <= temp_r17) {
                var_r23 = temp_r18;
loop_50:
                if (var_r23 <= temp_r17) {
                    var_r20 = temp_r18;
loop_48:
                    if (var_r20 <= temp_r17) {
                        sp40 = M2C_FIELD(temp_r15, f32 *, 0) * (f32) ((sp1B8 + sp1BC) - 0x400);
                        sp44 = M2C_FIELD(temp_r15, f32 *, 4) * (f32) (((s32) temp_f2_7 + var_r23) - 0x400);
                        sp48 = M2C_FIELD(temp_r15, f32 *, 8) * (f32) ((temp_r16 + var_r20) - 0x400);
                        fn_80070C78(&sp40, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (M2C_ERROR(/* Read from unset register $f1 */) == temp_f31) {
                            if ((s16) M2C_FIELD(temp_r15, s16 *, 0x2E) == 0) {
                                temp_f25 = lbl_80388414;
                                var_r19 = arg0;
                                var_r22 = 0;
loop_34:
                                if (var_r22 < (s16) M2C_FIELD(temp_r15, s16 *, 0x2C)) {
                                    sp20 = M2C_FIELD(var_r19, s16 *, 0x60);
                                    temp_r4_2 = (u32) (u64) fn_8001295C((u32) &spC0, (u32) &sp1C, 4U);
                                    spE4 = sp40 + M2C_FIELD(var_r19, f32 *, 0x3C);
                                    spE8 = sp44 + M2C_FIELD(var_r19, f32 *, 0x40);
                                    spEC = sp48 + M2C_FIELD(var_r19, f32 *, 0x44);
                                    fn_80070C78(&spE4, (s32) temp_r4_2, M2C_ERROR(/* Read from unset register $r5 */));
                                    temp_f26 = M2C_ERROR(/* Read from unset register $f1 */);
                                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                    if (temp_f26 == temp_f25) {
                                        var_f1 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
                                        temp_f3_4 = M2C_FIELD(temp_r15, f32 *, 0x20);
                                        if (temp_f26 < temp_f3_4) {
                                            var_f1 = lbl_80388414;
                                        } else if (temp_f26 < (lbl_80388424 + temp_f3_4)) {
                                            var_f1 *= (temp_f26 - temp_f3_4) / lbl_80388424;
                                        }
                                        temp_f1_6 = var_f1 * var_f27_2;
                                        if (temp_f1_6 > lbl_80388400) {
                                            fn_80016D70((u32) M2C_FIELD(temp_r15, s16 *, 0x2A), (u32) &spC0, temp_f1_6);
                                        }
                                    }
                                    var_r19 += 0x2C;
                                    var_r22 += 1;
                                    goto loop_34;
                                }
                            } else {
                                temp_f26_2 = lbl_80388414;
                                var_r24 = &lbl_802CD9C0;
                                var_r28 = arg0;
                                var_r27 = &spF0;
                                var_r19_2 = 0;
                                var_r22_2 = 0;
loop_44:
                                if (var_r22_2 < (s16) M2C_FIELD(temp_r15, s16 *, 0x2C)) {
                                    sp4C = sp40 + M2C_FIELD(var_r28, f32 *, 0x3C);
                                    sp50 = sp44 + M2C_FIELD(var_r28, f32 *, 0x40);
                                    sp54 = sp48 + M2C_FIELD(var_r28, f32 *, 0x44);
                                    fn_80070C78(&sp4C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                                    temp_f25_2 = M2C_ERROR(/* Read from unset register $f1 */);
                                    var_f1_2 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
                                    temp_f3_5 = M2C_FIELD(temp_r15, f32 *, 0x20);
                                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                    if (temp_f25_2 == temp_f3_5) {
                                        var_f1_2 = lbl_80388414;
                                    } else if (temp_f25_2 < (lbl_80388424 + temp_f3_5)) {
                                        var_f1_2 *= (temp_f25_2 - temp_f3_5) / lbl_80388424;
                                    }
                                    temp_f1_7 = var_f1_2 * var_f27_2;
                                    if (temp_f1_7 > temp_f26_2) {
                                        M2C_FIELD(var_r24, f32 *, 0x1C) = temp_f1_7;
                                        var_r19_2 += 1;
                                        M2C_FIELD(var_r24, f32 *, 0x4C) = temp_f1_7;
                                        M2C_FIELD(var_r27, s32 *, 0) = 4;
                                        M2C_FIELD(var_r24, f32 *, 0x7C) = temp_f1_7;
                                        M2C_FIELD(var_r27, M2C_UNK **, 4) = var_r24;
                                        var_r27 += 8;
                                        M2C_FIELD(var_r24, f32 *, 0xAC) = temp_f1_7;
                                    }
                                    var_r24 += 0xC0;
                                    var_r28 += 0x2C;
                                    var_r22_2 += 1;
                                    goto loop_44;
                                }
                                if (var_r19_2 > 0) {
                                    spB0 = sp40;
                                    spB4 = sp44;
                                    spB8 = sp48;
                                    fn_8015D214(&sp80, sp44, sp40);
                                    fn_80172958((u32) &spF0, (u32) var_r19_2, M2C_FIELD(temp_r15, s16 *, 0x2E) + 0x10000000, M2C_FIELD(temp_r15, s32 *, 0x34) | 0x154);
                                }
                            }
                        }
                        var_r20 += 1;
                        goto loop_48;
                    }
                    var_r23 += 1;
                    goto loop_50;
                }
                var_r3 = sp1BC + 1;
                sp1BC = var_r3;
                goto loop_52;
            }
        }
    }
    return var_r3;
}
