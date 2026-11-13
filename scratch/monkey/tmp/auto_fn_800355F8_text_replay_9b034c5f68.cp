#include "types.h"
extern u32 sp35;
extern u32 sp18;
extern u32 sp14;

__declspec(section ".data") extern M2C_UNK lbl_8020A378;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern u8 lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
__declspec(section ".data") extern M2C_UNK lbl_802B27B0;
extern s32 lbl_80385AF4;
extern const f32 lbl_80385AF8;
extern s32 lbl_80385B14;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern M2C_UNK lbl_80385CF0;
extern M2C_UNK lbl_80385CF4;
extern f32 lbl_80385CF8;
extern f32 lbl_80385CFC;
extern M2C_UNK lbl_80385D04;
extern const M2C_UNK lbl_80387360;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern const f32 lbl_80387394;
extern const f32 lbl_80387398;
extern const f32 lbl_8038739C;
extern const f32 lbl_803873A0;
extern f32 lbl_803873A4;
extern f32 lbl_803873A8;
extern f32 lbl_803873AC;
extern const f32 lbl_803873B0;
extern const f32 lbl_803873B4;
extern f32 lbl_803873D0;
extern f32 lbl_803873D4;
extern f32 lbl_803873EC;

extern void *memcpy(...);
extern M2C_UNK fn_8016F89C(...);
extern M2C_UNK fn_8015EFD0(...);
extern M2C_UNK fn_8015F068(...);
extern M2C_UNK fn_8002045C(...);
extern M2C_UNK fn_8009145C(...);
extern M2C_UNK fn_8001DA20(...);
extern M2C_UNK fn_80091A44(...);
extern M2C_UNK fn_80036DFC(...);
u32 fn_800355F8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK spB0;
    u32 sp54;
    u32 sp58;
    u32 sp28;
    u32 saved_reg_lr;
extern M2C_UNK fn_80025BE4(...);
    extern M2C_UNK fn_8015D1C4();
extern M2C_UNK fn_80176FD8(...);
    M2C_UNK spAC;
    M2C_UNK sp60;
    M2C_UNK sp5C;
    f32 sp50;
    M2C_UNK sp40;
    M2C_UNK sp30;
    f32 sp24;
    f32 sp20;
    s8 sp13;
    s8 sp12;
    s8 sp11;
    u8 sp10;
    M2C_UNK *var_r0_2;
    M2C_UNK *var_r0_3;
    M2C_UNK *var_r26;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f6;
    s16 temp_r8;
    s16 temp_r8_2;
    s16 var_r0;
    s32 temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r27;
    s32 var_r20;
    s32 var_r25;
    s32 var_r28;
    s32 var_r28_2;
    u32 *temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r24;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r3;
    u8 temp_r0_3;
    u8 temp_r4_3;
    u8 temp_r5;
    u8 temp_r9;
    u8 var_r4_4;
    void *temp_r3;
    void *temp_r3_4;
    void *temp_r3_8;
    u8 *temp_r4;
    u8 *temp_r4_4;
    void *temp_r5_2;
    u8 *var_r29;
    void *var_r4;
    void *var_r4_3;
    void *var_r4_6;

    var_r3 = arg0;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(((u8 *)0), f64 *, -0x30) = (f64) saved_reg_f29;
    *((s32 *) &temp_r27) = lbl_80385B14;
    temp_r24 = var_r3;
    if (temp_r27 >= 0) {
        if (temp_r27 >= 4) {
            return var_r3;
        }
        fn_80176FD8((u32) &lbl_80385CF0, (u32) &lbl_80385CF4, (u32) &lbl_80385CF8, (u32) &lbl_80385CFC, 0U, 0U);
        temp_f2 = lbl_80385CF8 / lbl_803873D0;
        temp_f1 = lbl_80385CFC / lbl_803873D4;
        lbl_80385CE8 = temp_f2;
        lbl_80385CEC = temp_f1;
        lbl_80385CEC = temp_f1 * (temp_f2 / temp_f1);
        fn_8015D1C4();
        var_r29 = (u8 *)&lbl_802B27B0 + (temp_r27 * 0x50);
        var_r28 = 0;
        do {
            temp_r3 = M2C_FIELD(var_r29, void **, 0);
            if (temp_r3 != NULL) {
                var_r4 = M2C_FIELD(temp_r3, void **, 0);
                if ((u32) var_r4 != (u32) M2C_FIELD(var_r29, u32 *, 4)) {
                    M2C_FIELD(var_r29, void **, 0) = NULL;
                    M2C_FIELD(var_r29, u32 *, 4) = 0U;
                    M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
                    M2C_FIELD(var_r29, s16 *, 0xC) = 0;
                    M2C_FIELD(var_r29, s16 *, 0xA) = 0;
                    M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
                    M2C_FIELD(var_r29, s8 *, 0x13) = 0;
                } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && (M2C_FIELD(temp_r3, u8 *, 5) & 8) && (temp_r5 = M2C_FIELD(temp_r3, u8 *, 0xE6), ((temp_r5 < 4U) != 0))) {
                    if (lbl_802A2E54 & 1) {
                        var_r4 = (u8 *)&lbl_802A2B60 + (temp_r5 * 0x48);
                        var_r0 = M2C_FIELD(var_r4, s16 *, 0x18);
                    } else {
                        var_r4 = (u8 *)&lbl_802A2B60 + (temp_r5 * 0x48);
                        var_r0 = M2C_FIELD(var_r4, s16 *, 0x1C);
                    }
                    if (var_r0 <= 0) {
                        M2C_FIELD(var_r29, void **, 0) = NULL;
                        M2C_FIELD(var_r29, u32 *, 4) = 0U;
                        M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
                        M2C_FIELD(var_r29, s16 *, 0xC) = 0;
                        M2C_FIELD(var_r29, s16 *, 0xA) = 0;
                        M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
                        M2C_FIELD(var_r29, s8 *, 0x13) = 0;
                    } else {
                        goto block_15;
                    }
                } else {
block_15:
                    temp_r3_2 = fn_80025BE4((s32) temp_r3, (s32) var_r4, ((s32)0));
                    if (temp_r3_2 != 0) {
                        var_r0_2 = (int *) (temp_r3_2 + 0x40);
                    } else {
                        var_r0_2 = (int *) (NULL);
                    }
                    var_r4_2 = var_r0_2;
                    if (var_r0_2 == NULL) {
                        var_r4_2 = &lbl_802A2B50;
                    }
                    fn_8002045C((u32) &sp50, (u32) var_r4_2);
                    if ((sp50 < lbl_80387370) || (((s32)0), ((sp50 == lbl_803873D0) != 0)) || (sp54 < lbl_80387370) || (((s32)0), ((sp54 == lbl_803873EC) != 0)) || (sp58 < lbl_80387370)) {
                        M2C_FIELD(var_r29, void **, 0) = NULL;
                    } else {
                        M2C_FIELD(var_r29, s16 *, 0xA) = (s16) sp50;
                        M2C_FIELD(var_r29, s16 *, 0xC) = (s16) sp54;
                        temp_r8 = M2C_FIELD(var_r29, s16 *, 8);
                        temp_f5 = lbl_80387398 * (f32) lbl_80385AF4;
                        temp_r9 = M2C_FIELD(var_r29, u8 *, 0x12);
                        var_f4 = lbl_80387380;
                        if ((f32) temp_r8 < (temp_f5 * lbl_8038739C)) {
                            var_f4 = (lbl_80387394 * (f32) temp_r8) / temp_f5;
                        }
                        temp_r4 = (unsigned char *) (&lbl_8020A378 - 4);
                        M2C_STRUCT_COPY((s32) &spAC + 4, (s32) temp_r4 + 4, 0x50);
                        var_r4_3 = temp_r4 + 0x50;
                        if ((s32) temp_r9 < 4) {
                            temp_r3_3 = (u32) temp_r8 >> 0x1FU;
                            temp_r0 = (temp_r8 << 0x1D) - temp_r3_3;
                            temp_r0_2 = ((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r3_3;
                            if (temp_r0_2 < 4) {
                                if (temp_r0_2 < 2) {
                                    goto block_34;
                                }
                                M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387380;
                                M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387380;
                                M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387380;
                                M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
                            } else if ((temp_r0_2 >= 8) || (temp_r0_2 < 6)) {
block_34:
                                temp_r3_4 = &spB0 + (temp_r9 * 0x10);
                                M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0);
                                M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) M2C_FIELD(temp_r3_4, f32 *, 4);
                                M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) M2C_FIELD(temp_r3_4, f32 *, 8);
                                M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0xC);
                            } else {
                                M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387370;
                                M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387370;
                                M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387370;
                                M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
                            }
                        } else {
                            if (temp_r8 & 1) {
                                var_f0 = lbl_803873A0;
                            } else {
                                var_f0 = lbl_803873A4;
                            }
                            M2C_FIELD(temp_r24, f32 *, 0x74) = var_f0;
                        }
                        temp_f29 = (lbl_80387380 - var_f4) * lbl_803873B4;
                        var_r25 = 0;
                        M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) ((var_f4 * lbl_803873AC) + lbl_803873A8);
                        M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (lbl_803873B0 * var_f4);
                        temp_f2_2 = M2C_FIELD(temp_r24, f32 *, 0x5C);
                        var_f1 = lbl_80385CEC;
                        temp_f30 = -((temp_f2_2 * var_f1) + temp_f29);
                        temp_f29_2 = (temp_f2_2 * lbl_80385CE8) + temp_f29;
                        do {
                            temp_ret = fn_8015F068((u32) M2C_FIELD(temp_r24, s32 *, 0x68), (u32) var_r4_3, var_f1);
                            temp_f1_2 = M2C_BITWISE(f32, temp_ret);
                            M2C_FIELD(temp_r24, f32 *, 0x40) = (f32) ((temp_f29_2 * temp_f1_2) + (f32) (s16) sp50);
                            M2C_FIELD(temp_r24, f32 *, 0x44) = (f32) ((temp_f30 * M2C_BITWISE(f32, fn_8015EFD0((u32) M2C_FIELD(temp_r24, s32 *, 0x68), (u32) (u64) temp_ret, temp_f1_2))) + (f32) (s16) sp54);
                            temp_ret_2 = fn_8016F89C(temp_r24 + 0x40);
                            var_f1 = M2C_BITWISE(f32, temp_ret_2);
                            var_r4_3 = (void *) (u32) (u64) temp_ret_2;
                            var_r25 += 1;
                            M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x68) + 0x4000);
                        } while (var_r25 < 4);
                        if ((s16) M2C_FIELD(var_r29, s16 *, 8) == (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                                fn_80091A44((u32) temp_r27, 0xA1U, 0U, 0U, 0U, lbl_80387380, lbl_80387370, lbl_80387398, ((s32)0));
                            } else if (fn_8001DA20((u32) temp_r27, (u32) &sp40) != 0) {
                                fn_8009145C(0xA1U, (u32) &sp40, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387380, lbl_80387370);
                            }
                        }
                    }
                }
            }
            var_r28 += 1;
            var_r29 += 0x14;
        } while (var_r28 < 4);
        var_r28_2 = 0;
        sp10 = 0;
        var_r3 = (u32) &lbl_802A2B60;
        sp11 = 0;
        var_r26 = &lbl_802B25B0;
        sp12 = 0;
        sp13 = 0;
        do {
            if (((u32 *) M2C_FIELD(var_r26, u32 **, 0) != NULL) && ((var_r4_4 = M2C_FIELD(var_r26, u8 *, 0x10), ((temp_r27 == (s32) var_r4_4) != 0)) || (temp_r27 == (s32) M2C_FIELD(var_r26, u8 *, 0x11)))) {
                if (temp_r27 == (s32) var_r4_4) {
                    var_r4_4 = M2C_FIELD(var_r26, u8 *, 0x11);
                }
                if ((s16) M2C_FIELD(var_r26, s16 *, 0x12) == (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        fn_80091A44((u32) temp_r27, 0xA1U, 0U, 0U, 0U, lbl_80387380, lbl_80387370, lbl_80387398, ((s32)0));
                    } else if (((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13F) != 2) && (fn_8001DA20((u32) temp_r27, (u32) &sp30) != 0)) {
                        fn_8009145C(0xA1U, (u32) &sp30, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387380, lbl_80387370);
                    }
                }
                if (((u8) (&sp10)[var_r4_4] == 0) || (var_r3 = 0x43300000, ((s32)0), (((f32) M2C_FIELD(var_r26, s16 *, 0x12) == ((lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C) + lbl_80387380)) == 0))) {
                    temp_r3_5 = M2C_FIELD(var_r26, u32 **, 0);
                    temp_r4_2 = *temp_r3_5;
                    if (temp_r4_2 != (u32) M2C_FIELD(var_r26, u32 *, 8)) {
                        M2C_FIELD(var_r26, s32 *, 4) = 0;
                        M2C_FIELD(var_r26, u32 **, 0) = (unsigned int *) (NULL);
                        M2C_FIELD(var_r26, s32 *, 0xC) = 0;
                        M2C_FIELD(var_r26, u32 *, 8) = 0U;
                        var_r3 = (u32) (s32) (lbl_8038736C * -lbl_80385AF8);
                        M2C_FIELD(var_r26, s16 *, 0x12) = (s16) var_r3;
                        M2C_FIELD(var_r26, s16 *, 0x16) = 0;
                        M2C_FIELD(var_r26, s16 *, 0x14) = 0;
                        M2C_FIELD(var_r26, u8 *, 0x10) = 6U;
                        M2C_FIELD(var_r26, u8 *, 0x11) = 6U;
                        M2C_FIELD(var_r26, s8 *, 0x1C) = 0;
                    } else {
                        temp_r3_6 = fn_80025BE4((s32) temp_r3_5, (s32) temp_r4_2, ((s32)0));
                        if (temp_r3_6 != 0) {
                            var_r0_3 = (int *) (temp_r3_6 + 0x40);
                        } else {
                            var_r0_3 = (int *) (NULL);
                        }
                        var_r4_5 = var_r0_3;
                        if (var_r0_3 == NULL) {
                            var_r4_5 = &lbl_802A2B50;
                        }
                        var_r3 = fn_8002045C((u32) &sp20, (u32) var_r4_5);
                        var_f2 = sp20;
                        if (!(var_f2 < lbl_80387370)) {
                            ((s32)0);
                            if (var_f2 != lbl_803873D0) {
                                var_f3 = sp24;
                                if (!(var_f3 < lbl_80387370)) {
                                    ((s32)0);
                                    if ((var_f3 != lbl_803873EC) && !(sp28 < lbl_80387370)) {
                                        M2C_FIELD(var_r26, s16 *, 0x14) = (s16) var_f2;
                                        M2C_FIELD(var_r26, s16 *, 0x16) = (s16) var_f3;
                                        temp_r4_3 = M2C_FIELD(var_r26, u8 *, 0x10);
                                        if (((u8) *((u8 *)&lbl_80385D04 + temp_r4_3) != 0) && ((temp_r0_3 = M2C_FIELD(var_r26, u8 *, 0x11), ((temp_r4_3 == temp_r0_3) != 0)) || (temp_r27 != (s32) temp_r0_3))) {
                                            temp_r5_2 = (u8 *)&lbl_80387360 + (var_r4_4 * 2);
                                            var_f3 = (f32) lbl_80387378;
                                            var_f2 = sp20 + (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 0);
                                            sp20 = var_f2;
                                            sp24 += (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 1);
                                        }
                                        if (((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13F) == 2) && ((u8) M2C_FIELD(var_r26, u8 *, 0x10) == 0) && ((u8) M2C_FIELD(var_r26, u8 *, 0x11) == 0)) {
                                            fn_80036DFC(M2C_BITWISE(f32, (s32) sp20), var_f2, var_f3);
                                        } else {
                                            temp_r8_2 = M2C_FIELD(var_r26, s16 *, 0x12);
                                            temp_f2_3 = lbl_80387398 * (f32) lbl_80385AF4;
                                            var_f6 = lbl_80387380;
                                            if ((f32) temp_r8_2 < (temp_f2_3 * lbl_8038739C)) {
                                                var_f6 = (lbl_80387394 * (f32) temp_r8_2) / temp_f2_3;
                                            }
                                            temp_r4_4 = (unsigned char *) (&lbl_8020A378 - 4);
                                            M2C_STRUCT_COPY((s32) &sp5C + 4, (s32) temp_r4_4 + 4, 0x50);
                                            var_r4_6 = temp_r4_4 + 0x50;
                                            if ((s32) var_r4_4 < 4) {
                                                temp_r3_7 = (u32) temp_r8_2 >> 0x1FU;
                                                temp_r0_4 = (temp_r8_2 << 0x1D) - temp_r3_7;
                                                temp_r0_5 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_7;
                                                if (temp_r0_5 < 4) {
                                                    if (temp_r0_5 < 2) {
                                                        goto block_91;
                                                    }
                                                    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387380;
                                                    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387380;
                                                    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387380;
                                                    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
                                                } else if ((temp_r0_5 >= 8) || (temp_r0_5 < 6)) {
block_91:
                                                    temp_r3_8 = &sp60 + (var_r4_4 * 0x10);
                                                    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) M2C_FIELD(temp_r3_8, f32 *, 0);
                                                    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) M2C_FIELD(temp_r3_8, f32 *, 4);
                                                    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) M2C_FIELD(temp_r3_8, f32 *, 8);
                                                    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r3_8, f32 *, 0xC);
                                                } else {
                                                    M2C_FIELD(temp_r24, f32 *, 0x70) = (f32) lbl_80387370;
                                                    M2C_FIELD(temp_r24, f32 *, 0x74) = (f32) lbl_80387370;
                                                    M2C_FIELD(temp_r24, f32 *, 0x78) = (f32) lbl_80387370;
                                                    M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) lbl_80387380;
                                                }
                                            } else {
                                                if (temp_r8_2 & 1) {
                                                    var_f0_2 = lbl_803873A0;
                                                } else {
                                                    var_f0_2 = lbl_803873A4;
                                                }
                                                M2C_FIELD(temp_r24, f32 *, 0x74) = var_f0_2;
                                            }
                                            temp_f30_2 = (lbl_80387380 - var_f6) * lbl_803873B4;
                                            var_r20 = 0;
                                            M2C_FIELD(temp_r24, f32 *, 0x7C) = (f32) ((var_f6 * lbl_803873AC) + lbl_803873A8);
                                            M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (lbl_803873B0 * var_f6);
                                            temp_f2_4 = M2C_FIELD(temp_r24, f32 *, 0x5C);
                                            var_f1_2 = lbl_80385CEC;
                                            temp_f29_3 = -((temp_f2_4 * var_f1_2) + temp_f30_2);
                                            temp_f30_3 = (temp_f2_4 * lbl_80385CE8) + temp_f30_2;
                                            do {
                                                temp_ret_3 = fn_8015F068((u32) M2C_FIELD(temp_r24, s32 *, 0x68), (u32) var_r4_6, var_f1_2);
                                                temp_f1_3 = M2C_BITWISE(f32, temp_ret_3);
                                                M2C_FIELD(temp_r24, f32 *, 0x40) = (f32) ((temp_f30_3 * temp_f1_3) + (f32) (s16) sp20);
                                                M2C_FIELD(temp_r24, f32 *, 0x44) = (f32) ((temp_f29_3 * M2C_BITWISE(f32, fn_8015EFD0((u32) M2C_FIELD(temp_r24, s32 *, 0x68), (u32) (u64) temp_ret_3, temp_f1_3))) + (f32) (s16) sp24);
                                                temp_ret_4 = fn_8016F89C(temp_r24 + 0x40);
                                                var_f1_2 = M2C_BITWISE(f32, temp_ret_4);
                                                var_r4_6 = (void *) (u32) (u64) temp_ret_4;
                                                var_r20 += 1;
                                                M2C_FIELD(temp_r24, s32 *, 0x68) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x68) + 0x4000);
                                            } while (var_r20 < 4);
                                        }
                                        var_r3 = (u32) (&sp10)[var_r4_4];
                                        (&sp10)[var_r4_4] = var_r3 + 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            var_r28_2 += 1;
            var_r26 += 0x20;
        } while (var_r28_2 < 0x10);
        /* Duplicate return node #102. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
