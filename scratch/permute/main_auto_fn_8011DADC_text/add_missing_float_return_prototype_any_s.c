#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F760;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385740;
extern u8 lbl_80385748;
extern const f32 lbl_8038A6D8;

    extern M2C_UNK fn_8011E66C;
    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_801216F8;
    extern M2C_UNK fn_801218F0;
    extern M2C_UNK fn_8011E0B8;
    extern M2C_UNK fn_8011EBFC;
    extern M2C_UNK fn_8011E978;
    extern M2C_UNK fn_8011E9A4;
u32 fn_8011DADC(u32 arg0) {
    f32 sp44;
    f32 sp38;
    s16 sp30;
    s16 sp28;
    s16 sp24;
    s16 sp22;
    s16 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    void *temp_r3_2;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r20;
    s32 *var_r24;
    s32 *var_r24_2;
    s32 *var_r26;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 var_r20_2;
    s32 var_r21_2;
    u32 var_r3;
    u8 temp_r25;
    s8 var_r0;
    s8 var_r20_3;
    s8 var_r21_4;
    s8 var_r23_3;
    u32 *var_r27;
    u32 temp_r0;
    u32 temp_r29;
    u32 temp_r31;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r21;
    u32 var_r22;
    u32 var_r23;
    u32 var_r23_2;
    u32 var_r25;
    s32 var_r22_2;
    u32 var_r3_2;
    u8 *var_r25_2;
    s32 var_r28;
    void *temp_r30;
    f32 temp_f28;
    u8 *var_r21_3;

    u8 *sp48;
    u8 *sp34;
    u8 *sp32;
    u8 *sp4C;
    u8 *sp40;
    u8 *sp3C;
    u8 *sp2C;
    u8 *sp2A;
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x160);
    *((s32 *) &var_r3) = temp_ret;
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        fn_8002010C(var_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        var_r24 = (int *) ((u8 *)&lbl_8025F760 + 0x2FC);
        M2C_FIELD(temp_r31, u32 (**)(u32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float)) (fn_8011E0B8);
        M2C_FIELD(temp_r31, u32 (**)(u32, f32), 0x2C) = (unsigned int (*)(unsigned int, float)) (fn_801218F0);
        M2C_FIELD(temp_r31, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
        var_r20 = var_r24;
        var_r21 = 0U;
        M2C_FIELD(temp_r31, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
        M2C_FIELD(temp_r31, u8 *, 0xC4) = 8U;
        do {
            temp_r3 = fn_8006F160(*var_r20);
            var_r21 += 1;
            var_r20 += 4;
            M2C_FIELD(temp_r31, u8 *, 0xC4) = (u8) (temp_r3 + M2C_FIELD(temp_r31, u8 *, 0xC4) + 1);
        } while (var_r21 < 6U);
        temp_r25 = M2C_FIELD(temp_r31, u8 *, 0xC4);
        var_r23 = fn_8015FFD4((s8) temp_r25 * 0xC0);
        if (var_r23 == 0) {
            var_r23 = 0;
        } else {
            temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
            temp_f28 = lbl_8038A6D8;
            temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
            var_r22 = var_r23;
            temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
            var_r21_2 = 0;
loop_7:
            if (var_r21_2 < (s8) temp_r25) {
                memcpy((void *) var_r22, temp_r31, 0x38);
                M2C_FIELD(var_r22, s32 *, 0x34) = -1;
                M2C_FIELD(var_r22, f32 *, 0x80) = temp_f28;
                M2C_FIELD(var_r22, f32 *, 0x84) = temp_f28;
                M2C_FIELD(var_r22, f32 *, 0x88) = temp_f28;
                M2C_FIELD(var_r22, s32 *, 0x90) = 0;
                M2C_FIELD(var_r22, s32 *, 0x94) = 0;
                M2C_FIELD(var_r22, s32 *, 0x98) = 0;
                memcpy(var_r22 + 0x40, (u32) &lbl_8021D1E0, 0x40);
                M2C_FIELD(var_r22, f32 *, 0x9C) = temp_f29;
                var_r21_2 += 1;
                M2C_FIELD(var_r22, f32 *, 0xA0) = temp_f30;
                M2C_FIELD(var_r22, f32 *, 0xA4) = temp_f31;
                M2C_FIELD(var_r22, s32 *, 0xA8) = 0;
                M2C_FIELD(var_r22, s8 *, 0xAC) = 0;
                M2C_FIELD(var_r22, s16 *, 0xB0) = 0;
                var_r22 += 0xC0;
                goto loop_7;
            }
        }
        M2C_FIELD(temp_r31, u32 *, 0xC0) = var_r23;
        temp_r0 = M2C_FIELD(temp_r31, u32 *, 0xC0);
        if (temp_r0 == 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, temp_r31);
        }
        var_r25 = temp_r0;
        var_r21_3 = (u8 *)&lbl_8025F760 + 0x25C;
        M2C_FIELD(temp_r31, u32 (**)(u32, f32, f32, f32), 0xC8) = (unsigned int (*)(unsigned int, float, float, float)) (fn_8011E66C);
        var_r20_2 = 0;
        do {
            temp_r3_2 = (void *) (var_r25 + 0x80);
            M2C_FIELD(var_r25, f32 *, 0x80) = (f32) M2C_FIELD(var_r21_3, f32 *, 8);
            M2C_FIELD(var_r25, f32 *, 0x84) = (f32) M2C_FIELD(var_r21_3, f32 *, 0xC);
            M2C_FIELD(var_r25, f32 *, 0x88) = (f32) M2C_FIELD(var_r21_3, f32 *, 0x10);
            fn_8015E8DC(temp_r3_2, temp_r3_2, ((s32)0));
            sp20 = (s16) M2C_FIELD(var_r25, s32 *, 0x90);
            sp22 = (s16) M2C_FIELD(var_r25, s32 *, 0x94);
            sp24 = (s16) M2C_FIELD(var_r25, s32 *, 0x98);
            fn_80014E84(var_r25 + 0x40, (u32) &sp20, (u32) M2C_FIELD(var_r25, u8 *, 0xAC), var_r25 + 0x80);
            M2C_FIELD(var_r25, u32 *, 0x34) = fn_80067D2C(M2C_FIELD(var_r21_3, u32 *, 4), var_r25, 0U, var_r25 + 0x40, 0x207DU);
            M2C_FIELD(var_r25, s32 *, 0xA8) = (s32) M2C_FIELD(var_r21_3, s32 *, 0);
            if (var_r20_2 < 4) {
                if (var_r20_2 < 0) {

                } else {
                    M2C_FIELD(var_r25, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r25, u8 *, 0xB1) | 0x10);
                }
            }
            var_r20_2 += 1;
            var_r21_3 += 0x14;
            var_r25 += 0xC0;
        } while (var_r20_2 < 8);
        var_r26 = (int *) ((u8 *)&lbl_8025F760 + 0x314);
        var_r27 = (unsigned int *) ((u8 *)&lbl_8025F760 + 0x32C);
        var_r23_2 = 0U;
        do {
  var_r28 = 0;
   spC = fn_8006F160(*var_r24) + 1;
loop_24:
            if (var_r28 < spC) {
                if (fn_8006F028((u32) *var_r24, (u32) var_r28, (u32) &sp44, (u32) &sp30) >= 0) {
                    M2C_FIELD(var_r25, f32 *, 0x80) = sp44;
                    M2C_FIELD(var_r25, f32 *, 0x84) = (float)(u32) (sp48);
                    M2C_FIELD(var_r25, f32 *, 0x88) = (float)(u32) (sp4C);
                    M2C_FIELD(var_r25, s32 *, 0x90) = (s32) sp30;
                    M2C_FIELD(var_r25, s32 *, 0x94) = (s32) sp32;
                    M2C_FIELD(var_r25, s32 *, 0x98) = (s32) sp34;
                    sp18 = (s16) M2C_FIELD(var_r25, s32 *, 0x90);
                    sp1A = (s16) M2C_FIELD(var_r25, s32 *, 0x94);
                    sp1C = (s16) M2C_FIELD(var_r25, s32 *, 0x98);
                    fn_80014E84(var_r25 + 0x40, (u32) &sp18, (u32) M2C_FIELD(var_r25, u8 *, 0xAC), var_r25 + 0x80);
                    M2C_FIELD(var_r25, s32 *, 0xA8) = (s32) *var_r26;
                    M2C_FIELD(var_r25, u32 *, 0x34) = fn_80067D2C(*var_r27, var_r25, 0U, var_r25 + 0x40, 0x107DU);
                    temp_r0_2 = *var_r24;
                    if (temp_r0_2 != 0xE) {
                        if (temp_r0_2 == 0x15) {
                            goto block_21;
                        }
                    } else {
block_21:
                        M2C_FIELD(var_r25, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r25, u8 *, 0xB1) | 0x10);
                    }
                    var_r25 += 0xC0;
                }
                var_r28 += 1;
                goto loop_24;
            }
            var_r23_2 += 1;
            var_r26 += 4;
            var_r27 += 4;
            var_r24 += 4;
        } while (var_r23_2 < 6U);
        var_r23_3 = 0;
        var_r24_2 = &lbl_80385740;
        do {
            var_r3 = fn_8006F160(*var_r24_2);
            var_r22_2 = 0;
            sp8 = var_r3 + 1;
            var_r21_4 = 0;
            var_r25_2 = &lbl_80385748;
loop_47:
            if (var_r22_2 < sp8) {
                var_r3 = fn_8006F028((u32) *var_r24_2, (u32) var_r22_2, (u32) &sp38, (u32) &sp28);
                if ((s32) var_r3 >= 0) {
                    var_r20_3 = -1;
                    if (var_r23_3 == 1) {
                        var_r3 = (u32) var_r21_4;
                        if (var_r3 < 6U) {
                            if (var_r22_2 == (s8) *var_r25_2) {
                                var_r0 = 0x18;
                                if ((s32) var_r3 < 4) {
                                    var_r0 = 0x14;
                                }
                                var_r20_3 = var_r0;
                                var_r25_2 += 1;
                                var_r21_4 += 1;
                            }
                        }
                    }
                    if (var_r23_3 == 2) {
                        if (M2C_FIELD(temp_r31, u8 *, 5) & 1) {
                            goto block_37;
                        }
                    } else {
block_37:
                        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r31, -1, 0x120);
                        temp_f1 = (*( f32 *)(void *)&(temp_ret_2));
                        var_r3 = temp_ret_2;
                        temp_r29 = var_r3;
                        if (temp_r29 != 0) {
                            M2C_FIELD(temp_r29, s8 *, 0x10C) = var_r23_3;
                            temp_r30 = (void *) (temp_r29 + 0x40);
                            if ((s8) (u8) M2C_FIELD(temp_r29, s8 *, 0x10C) != 0) {
                                fn_8002010C(var_r3, 4U, temp_f1, ((s32)0));
                                M2C_FIELD(temp_r30, s32 *, 0x68) = 0x1180;
                            } else {
                                fn_8002010C(var_r3, 4U, temp_f1, ((s32)0));
                                M2C_FIELD(temp_r30, s32 *, 0x68) = 0x12DF;
                            }
                            M2C_FIELD(temp_r29, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011E9A4);
                            M2C_FIELD(temp_r29, void (**)(void *), 0x28) = (void (*)(void *)) (fn_8011E978);
                            M2C_FIELD(temp_r29, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8011EBFC);
                            if ((s32) (u8) M2C_FIELD(temp_r29, s8 *, 0x10C) == 2) {
                                M2C_FIELD(temp_r30, u8 *, 0x70) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x70) | 0x80);
                            }
                            M2C_FIELD(temp_r30, f32 *, 0x40) = sp38;
                            M2C_FIELD(temp_r30, f32 *, 0x44) = (float)(u32) (sp3C);
                            M2C_FIELD(temp_r30, f32 *, 0x48) = (float)(u32) (sp40);
                            M2C_FIELD(temp_r30, s32 *, 0x50) = (s32) sp28;
                            M2C_FIELD(temp_r30, s32 *, 0x54) = (s32) sp2A;
                            M2C_FIELD(temp_r30, s32 *, 0x58) = (s32) sp2C;
                            sp10 = (s16) M2C_FIELD(temp_r29, s32 *, 0x90);
                            sp12 = (s16) M2C_FIELD(temp_r29, s32 *, 0x94);
                            sp14 = (s16) M2C_FIELD(temp_r29, s32 *, 0x98);
                            fn_80014E84(temp_r29 + 0x40, (u32) &sp10, (u32) M2C_FIELD(temp_r29, u8 *, 0xAC), temp_r29 + 0x80);
                            fn_8001F4C0((void *) temp_r29, 0xA);
                            var_r3_2 = 0x19B;
                            M2C_FIELD(temp_r29, s16 *, 0xE4) = 1;
                            M2C_FIELD(temp_r29, u16 *, 6) = (u16) (M2C_FIELD(temp_r29, u16 *, 6) & 0xFFFFFFFD);
                            if ((s8) (u8) M2C_FIELD(temp_r29, s8 *, 0x10C) != 0) {
                                var_r3_2 = 0x17E;
                            }
                            /* add `extern f32 fn_80067D2C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            var_r3 = fn_80067D2C(var_r3_2, temp_r29, 0U, (u32) temp_r30, 0x10FEU);
                            M2C_FIELD(temp_r29, u32 *, 0x34) = var_r3;
                            M2C_FIELD(temp_r29, u32 *, 0x110) = temp_r31;
                            M2C_FIELD(temp_r29, s32 *, 0x114) = (s32) M2C_FIELD(temp_r31, s32 *, 0);
                            M2C_FIELD(temp_r29, s8 *, 0x10E) = var_r20_3;
                        }
                    }
                }
                var_r22_2 += 1;
                goto loop_47;
            }
            var_r23_3 += 1;
            var_r24_2 += 4;
        } while (var_r23_3 < 2);
        /* Duplicate return node #49. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
