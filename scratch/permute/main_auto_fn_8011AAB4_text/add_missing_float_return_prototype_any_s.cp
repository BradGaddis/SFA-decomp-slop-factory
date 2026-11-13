#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8006F160(M2C_UNK);

extern "C" u32 fn_8011B2B4();
extern "C" u32 fn_801216F8();
extern "C" u32 fn_801217BC();
extern "C" u32 fn_8011B37C();
extern "C" u32 saved_reg_lr;

s32 fn_8006F160(s32);                               /* extern */
extern "C" M2C_UNK memcpy(...);
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F760;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" u8 lbl_80385C90;
extern "C" const f32 lbl_8038A6D8;
extern "C" const f32 lbl_8038A6DC;
extern "C" const f32 lbl_8038A6E0;
extern "C" const f32 lbl_8038A6E4;
extern "C" const f32 lbl_8038A6E8;
extern "C" f32 lbl_8038A6EC;
extern "C" s32 lbl_8038B6F8;
extern "C" u16 lbl_8038B6FC;

extern "C" M2C_UNK fn_8003CFD0(...);
extern "C" M2C_UNK fn_8015FFD4(...);
extern "C" M2C_UNK fn_8006F028(...);
extern "C" M2C_UNK fn_8002010C(...);
extern "C" M2C_UNK fn_80014E84(...);
    extern M2C_UNK fn_8011BEB4;
    extern M2C_UNK fn_8011C498;
    extern M2C_UNK fn_8011BF34;
    extern M2C_UNK fn_8011C034;
extern "C" M2C_UNK fn_8003D1D4(...);
extern "C" M2C_UNK fn_80067D2C(...);
extern "C" M2C_UNK fn_8001295C(...);
extern "C" M2C_UNK fn_8011B7DC(...);
extern "C" M2C_UNK fn_8008C92C(...);
extern "C" M2C_UNK fn_800131C4(...);
extern "C" u32 fn_8011AAB4(u32 arg0, f32 farg0) {
    M2C_UNK sp54;
    f32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s16 sp2C;
    s16 sp28;
    u32 sp2A;
    u32 sp4C;
    u16 sp24;                                       /* compiler-managed */
    s32 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s32 spC;
    s32 sp8;
    f32 *var_r21_3;
    f32 *var_r23_5;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f2;
    f32 var_f2_2;
    s16 *var_r22_4;
    s16 temp_r6;
    s16 temp_r6_2;
    s32 *var_r24;
    s32 *var_r25;
    s32 *var_r27;
    s32 *var_r28;
    s32 *var_r28_2;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r21;
    s32 var_r21_2;
    s32 var_r22;
    s32 var_r3_2;
    u32 *var_r23_4;
    u32 *var_r30;
    u32 temp_r0_2;
    u32 temp_r28;
    u32 temp_r31;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r22_2;
    u32 var_r22_3;
    u32 var_r23;
    u32 var_r23_2;
    u32 var_r23_3;
    u32 var_r24_2;
    u32 var_r25_2;
    u32 var_r25_3;
    u32 var_r26;
    u32 var_r27_2;
    u32 var_r3;
    u8 temp_r27;
    void *temp_r24;
    void *temp_r26;
    u8 *var_r26_2;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x180U);
    var_r3 = temp_ret;
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        fn_8002010C(var_r3, 1U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        var_r25 = (int *)((u8 *)&lbl_8025F760 + 0x694);
        var_r24 = (int *)((u8 *)&lbl_8025F760 + 0x6C4);
        M2C_FIELD(temp_r31, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011B37C);
        M2C_FIELD(temp_r31, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_801217BC);
        var_r27 = var_r25;
        M2C_FIELD(temp_r31, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int)) (fn_801216F8);
        var_r28 = var_r24;
        M2C_FIELD(temp_r31, void (**)(void *), 0x28) = (void (*)(void *))(fn_8011B2B4);
        var_r23 = 0U;
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
        M2C_FIELD(temp_r31, u8 *, 0xC4) = 0U;
        do {
            temp_r0 = *var_r27;
            temp_r4 = fn_8006F160(*var_r27) + 1;
            switch (temp_r0) {                      /* switch 1; irregular */
            case 0x42:                              /* switch 1 */
                *var_r28 = 3;
                break;
            case 0x43:                              /* switch 1 */
                *var_r28 = 3;
                break;
            default:                                /* switch 1 */
                *var_r28 = 0;
                break;
            }
            temp_r3 = *var_r28;
            var_r0 = 1;
            if (temp_r3 > 0) {
                var_r0 = temp_r3;
            }
            var_r23 += 1;
            var_r27 += 4;
            var_r28 += 4;
            M2C_FIELD(temp_r31, u8 *, 0xC4) = (u8) (M2C_FIELD(temp_r31, u8 *, 0xC4) + (temp_r4 * var_r0));
        } while (var_r23 < 4U);
        temp_r27 = M2C_FIELD(temp_r31, u8 *, 0xC4);
        var_r26 = fn_8015FFD4((s8) temp_r27 * 0xC0);
        if (var_r26 == 0) {
            var_r26 = 0;
        } else {
            temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
            temp_f28 = lbl_8038A6D8;
            temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
            var_r23_2 = var_r26;
            temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
            var_r22 = 0;
loop_16:
            if (var_r22 < (s8) temp_r27) {
                memcpy((void *) var_r23_2, temp_r31, 0x38);
                M2C_FIELD(var_r23_2, s32 *, 0x34) = -1;
                M2C_FIELD(var_r23_2, f32 *, 0x80) = temp_f28;
                M2C_FIELD(var_r23_2, f32 *, 0x84) = temp_f28;
                M2C_FIELD(var_r23_2, f32 *, 0x88) = temp_f28;
                M2C_FIELD(var_r23_2, s32 *, 0x90) = 0;
                M2C_FIELD(var_r23_2, s32 *, 0x94) = 0;
                M2C_FIELD(var_r23_2, s32 *, 0x98) = 0;
                memcpy(var_r23_2 + 0x40, (u32) &lbl_8021D1E0, 0x40);
                M2C_FIELD(var_r23_2, f32 *, 0x9C) = temp_f29;
                var_r22 += 1;
                M2C_FIELD(var_r23_2, f32 *, 0xA0) = temp_f30;
                M2C_FIELD(var_r23_2, f32 *, 0xA4) = temp_f31;
                M2C_FIELD(var_r23_2, s32 *, 0xA8) = 0;
                M2C_FIELD(var_r23_2, s8 *, 0xAC) = 0;
                M2C_FIELD(var_r23_2, s16 *, 0xB0) = 0;
                var_r23_2 += 0xC0;
                goto loop_16;
            }
        }
        M2C_FIELD(temp_r31, u32 *, 0xC0) = var_r26;
        temp_r0_2 = M2C_FIELD(temp_r31, u32 *, 0xC0);
        if (temp_r0_2 == 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, temp_r31);
        }
        var_r22_2 = temp_r0_2;
        var_r28_2 = (int *) ((u8 *)&lbl_8025F760 + 0x6A4);
        var_r30 = (unsigned int *) ((u8 *)&lbl_8025F760 + 0x6B4);
        temp_r26 = (u8 *)&lbl_8025F760 + 0x6C4;
        var_r23_3 = 0U;
        do {
            spC = fn_8006F160(*var_r25) + 1;
            sp8 = 0;
            sp8 = 0;
loop_41:
            temp_r0_3 = *var_r24;
            var_r3_2 = 1;
            if (temp_r0_3 > 0) {
                var_r3_2 = temp_r0_3;
            }
            if (sp8 < var_r3_2) {
                var_r27_2 = temp_r31;
                var_r21 = 0;
loop_39:
                if (var_r21 < spC) {
                    if (fn_8006F028((u32) *var_r25, (u32) var_r21, (u32) &sp48, (u32) &sp28) >= 0) {
                        if ((s32) *var_r24 > 0) {
                            temp_r0_4 = *var_r25;
                            var_f2 = lbl_8038A6D8;
                            switch (temp_r0_4) {    /* switch 2; irregular */
                            case 0x42:              /* switch 2 */
                                var_f2 = *((u8 *)&lbl_8025F760 + 0x758 + (sp8 * 4));
                                temp_r6 = sp2C + 0x4000;
                                sp2C = temp_r6;
                                M2C_FIELD(temp_r31 + ((sp8 * 8) + ((var_r21 * 4) & 4) + 0x10C), M2C_UNK *, 0) = (s32) temp_r6;
                                M2C_FIELD(temp_r31 + ((sp8 * 4) + 0x14C), M2C_UNK *, 0) = *((u8 *)&lbl_8025F760 + 0x764 + (sp8 * 4));
                                ((s32)0);
                                if (M2C_FIELD(temp_r31 + ((sp8 * 4) + 0x14C), M2C_UNK *, 0) == lbl_8038A6DC) {
                                    M2C_FIELD(temp_r31 + (sp8 + 0x16C), M2C_UNK *, 0) = 1;
                                }
                                ((s32)0);
                                if (M2C_FIELD(temp_r31 + ((sp8 * 4) + 0x14C), M2C_UNK *, 0) == lbl_8038A6D8) {
                                    M2C_FIELD(var_r22_2, u16 *, 6) = (u16) (M2C_FIELD(var_r22_2, u16 *, 6) & 0xFFFE);
                                }
                                break;
                            case 0x43:              /* switch 2 */
                                temp_r6_2 = sp2C + 0x4000;
                                sp2C = temp_r6_2;
                                var_f2 = *((u8 *)&lbl_8025F760 + 0x770 + (sp8 * 4));
                                M2C_FIELD(temp_r31 + (((M2C_FIELD(temp_r26, s32 *, 8) + sp8) * 8) + ((var_r21 * 4) & 4) + 0x10C), M2C_UNK *, 0) = (s32) temp_r6_2;
                                M2C_FIELD(temp_r31 + (((M2C_FIELD(temp_r26, s32 *, 8) + sp8) * 4) + 0x14C), M2C_UNK *, 0) = *((u8 *)&lbl_8025F760 + 0x77C + (sp8 * 4));
                                temp_r5 = M2C_FIELD(temp_r26, s32 *, 8);
                                ((s32)0);
                                if (M2C_FIELD(temp_r31 + (((sp8 + temp_r5) * 4) + 0x14C), M2C_UNK *, 0) == lbl_8038A6DC) {
                                    M2C_FIELD(temp_r31 + (temp_r5 + sp8 + 0x16C), M2C_UNK *, 0) = 1;
                                }
                                break;
                            }
                            sp50 += lbl_8038A6E0 * var_f2;
                        }
                        if ((s32) *var_r25 == 0x44) {
                            M2C_FIELD(var_r27_2, s32 *, 0xD4) = -1;
                        }
                        M2C_FIELD(var_r22_2, f32 *, 0x80) = sp48;
                        M2C_FIELD(var_r22_2, f32 *, 0x84) = sp4C;
                        M2C_FIELD(var_r22_2, f32 *, 0x88) = sp50;
                        M2C_FIELD(var_r22_2, s32 *, 0x90) = (s32) sp28;
                        M2C_FIELD(var_r22_2, s32 *, 0x94) = (s32) sp2A;
                        M2C_FIELD(var_r22_2, s32 *, 0x98) = (s32) sp2C;
                        sp18 = (s16) M2C_FIELD(var_r22_2, s32 *, 0x90);
                        sp1A = (s16) M2C_FIELD(var_r22_2, s32 *, 0x94);
                        sp1C = (s16) M2C_FIELD(var_r22_2, s32 *, 0x98);
                        fn_80014E84(var_r22_2 + 0x40, (u32) &sp18, (u32) M2C_FIELD(var_r22_2, u8 *, 0xAC), var_r22_2 + 0x80);
                        M2C_FIELD(var_r22_2, s32 *, 0xA8) = (s32) *var_r28_2;
                        M2C_FIELD(var_r22_2, u32 *, 0x34) = fn_80067D2C(*var_r30, var_r22_2, 0U, var_r22_2 + 0x40, 0x207DU);
                        var_r22_2 += 0xC0;
                    }
                    var_r27_2 += 4;
                    var_r21 += 1;
                    goto loop_39;
                }
                sp8 += 1;
                goto loop_41;
            }
            var_r23_3 += 1;
            var_r24 += 4;
            var_r28_2 += 4;
            var_r30 += 4;
            var_r25 += 4;
        } while (var_r23_3 < 4U);
        temp_f31_2 = lbl_8038A6E0;
        var_r26_2 = (u8 *)&lbl_8025F760 + 0x6D4;
        var_r24_2 = 0U;
        do {
            temp_f0 = M2C_FIELD(var_r26_2, f32 *, 0);
            temp_f4 = M2C_FIELD(var_r26_2, f32 *, 4);
            temp_f3 = M2C_FIELD(var_r26_2, f32 *, 8);
            sp3C = temp_f0;
            sp40 = temp_f4;
            sp44 = temp_f3;
            sp3C = temp_f0 * temp_f31_2;
            sp40 = temp_f4 * temp_f31_2;
            sp44 = temp_f3 * temp_f31_2;
            temp_ret_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r31, -1U, 0x210U);
            temp_r3_2 = temp_ret_2;
            if (temp_r3_2 != 0) {
                fn_8002010C(temp_r3_2, 1U, M2C_BITWISE(f32, temp_ret_2), ((s32)0));
                temp_r28 = temp_r3_2 + 0x40;
                M2C_FIELD(temp_r3_2, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float)) (fn_8011C034);
                M2C_FIELD(temp_r3_2, u32 (**)(u32, f32, f32, f32), 0x24) = (unsigned int (*)(unsigned int, float, float, float)) (fn_8011BF34);
                M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_8011C498);
                M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x28) = (unsigned int (*)(unsigned int)) (fn_8011BEB4);
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x47C;
                M2C_FIELD(temp_r3_2, f32 *, 0x80) = sp3C;
                M2C_FIELD(temp_r3_2, f32 *, 0x84) = sp40;
                M2C_FIELD(temp_r3_2, f32 *, 0x88) = sp44;
                M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(var_r26_2, s16 *, 0xC);
                M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(var_r26_2, s16 *, 0xE);
                M2C_FIELD(temp_r3_2, s32 *, 0x98) = (s32) M2C_FIELD(var_r26_2, s16 *, 0x10);
                sp10 = (s16) M2C_FIELD(temp_r3_2, s32 *, 0x90);
                sp12 = (s16) M2C_FIELD(temp_r3_2, s32 *, 0x94);
                sp14 = (s16) M2C_FIELD(temp_r3_2, s32 *, 0x98);
                fn_8008C92C(temp_r28 + 0x40, temp_r3_2 + 0x1E0, temp_r3_2 + 0x1F8, temp_r3_2 + 0x1D0, temp_r3_2, 6U, 0U, M2C_BITWISE(f32, fn_80014E84(temp_r28, (u32) &sp10, (u32) M2C_FIELD(temp_r3_2, u8 *, 0xAC), temp_r3_2 + 0x80)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                sp30 = lbl_8038A6D8;
                sp34 = lbl_8038A6D8;
                sp38 = lbl_8038A6DC;
                fn_800131C4(M2C_BITWISE(f32, fn_8001295C((u32) &sp54, (u32) (var_r26_2 + 0xC), 5U)), ((s32)0));
                M2C_FIELD(temp_r3_2, f32 *, 0xC0) = sp30;
                M2C_FIELD(temp_r3_2, f32 *, 0xC4) = sp34;
                M2C_FIELD(temp_r3_2, f32 *, 0xC8) = sp38;
                M2C_FIELD(temp_r3_2, f32 *, 0xDC) = (f32) lbl_8038A6E4;
                M2C_FIELD(temp_r3_2, u32 *, 0x34) = fn_80067D2C(0x5AU, temp_r3_2, 0U, temp_r28, 0x207DU);
                var_r22_3 = temp_r3_2;
                var_r25_2 = temp_r3_2;
                M2C_FIELD(temp_r3_2, u8 *, 0xE3) = 3U;
                var_r23_4 = (unsigned int *) ((u8 *)&lbl_8025F760 + 0x688);
                var_r21_2 = 0;
loop_49:
                if (var_r21_2 < (s8) M2C_FIELD(temp_r3_2, u8 *, 0xE3)) {
                    memcpy(var_r22_3 + 0x100, temp_r28, 0x40);
                    M2C_FIELD(var_r25_2, u32 *, 0x1C0) = fn_80067D2C(*var_r23_4, temp_r3_2, 0U, var_r22_3 + 0x100, 0x207DU);
                    var_r22_3 += 0x40;
                    var_r23_4 += 4;
                    var_r25_2 += 4;
                    var_r21_2 += 1;
                    goto loop_49;
                }
            }
            var_r24_2 += 1;
            var_r26_2 += 0x14;
        } while (var_r24_2 < 3U);
        temp_f31_3 = lbl_8038A6E0;
        var_r21_3 = (float *) ((u8 *)&lbl_8025F760 + 0x71C);
        var_r22_4 = (short *) ((u8 *)&lbl_8025F760 + 0x734);
        var_r23_5 = (float *) ((u8 *)&lbl_8025F760 + 0x740);
        temp_r24 = (u8 *)&lbl_8025F760 + 0x710;
        var_r25_3 = 0U;
        do {
            temp_f1 = M2C_FIELD(temp_r24, f32 *, 8);
            temp_f4_2 = M2C_FIELD(temp_r24, f32 *, 4);
            temp_f2 = temp_f1 + *var_r21_3;
            sp44 = temp_f1;
            sp3C = M2C_FIELD(&lbl_8025F760, f32 *, 0x710);
            sp40 = temp_f4_2;
            sp44 = temp_f2;
            var_f2_2 = *var_r23_5;
            sp24 = lbl_8038B6FC;
            sp3C = M2C_FIELD(&lbl_8025F760, f32 *, 0x710) * temp_f31_3;
            sp40 = temp_f4_2 * temp_f31_3;
            sp44 = temp_f2 * temp_f31_3;
            sp20 = lbl_8038B6F8;
            sp24 = *var_r22_4;
            if ((u8) lbl_80385C90 == 0) {
                var_f2_2 *= lbl_8038A6E8;
            }
            /* add `extern f32 fn_8011B7DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8011B7DC(temp_r31, (u32) &sp3C, (u32) &sp20, 0U, lbl_8038A6EC, var_f2_2);
            var_r25_3 += 1;
            var_r22_4 += 2;
            var_r23_5 += 4;
            var_r21_3 += 4;
        } while (var_r25_3 < 6U);
        /* Duplicate return node #55. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
