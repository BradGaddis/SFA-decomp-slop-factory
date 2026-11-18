#include "types.h"
extern u32 fn_80123034();
extern u32 fn_800CA318();
extern u32 fn_801239BC();

extern void fn_12_6C18();
extern void fn_12_6C1C();
extern void fn_12_6E34();
extern void fn_12_6EB4();
__declspec(section ".data") extern u8 lbl_12_bss_20;
__declspec(section ".data") extern M2C_UNK lbl_12_bss_8;
__declspec(section ".data") extern M2C_UNK lbl_12_data_20;
__declspec(section ".data") extern M2C_UNK lbl_12_data_80;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_1C8;
__declspec(section ".data") extern s32 lbl_12_rodata_1EC;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_244;
__declspec(section ".data") extern f32 lbl_12_rodata_254;
__declspec(section ".data") extern f32 lbl_12_rodata_258;
__declspec(section ".data") extern f32 lbl_12_rodata_25C;
__declspec(section ".data") extern f32 lbl_12_rodata_2EC;
__declspec(section ".data") extern f32 lbl_12_rodata_308;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

u32 fn_12_6018(s32 arg0, void *arg1) {
    s32 spC4;
    s32 spC0;
    s32 __attribute__((aligned(16))) spBC;
    s32 spB8;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    M2C_UNK sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    M2C_UNK sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    M2C_UNK sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    s32 temp_r0;
    s32 temp_r24_2;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    u32 temp_r23;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r24;
    void *temp_r25;
    void *temp_r25_2;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    s32 phi_r7;
    s16 phi_r6;
    u8 *phi_r8;
    s32 phi_r24;
    s32 phi_r22;
    u32 phi_r21;
    u32 phi_r23;
    M2C_UNK *phi_r23_2;
    u8 *phi_r27;
    f32 phi_f1;
    s32 phi_r28;
    s32 phi_r7_2;
    s16 phi_r6_2;
    u8 *phi_r8_2;
    s32 phi_r25;
    s32 phi_r20;
    u32 phi_r21_2;
    u32 phi_r26;
    M2C_UNK *phi_r20_2;
    u8 *phi_r23_3;
    f32 phi_f1_2;
    s32 phi_r24_2;
    s32 phi_r6_3;
    s16 phi_r4;
    u8 *phi_r7_3;
    s32 phi_r24_3;
    s32 phi_r22_2;
    u32 phi_r21_3;
    u32 phi_r23_4;
    s32 phi_r30;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x200);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
        M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = fn_801239BC;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFFFFFD);
        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x29C);
        temp_r3_2 = temp_ret_2;
        M2C_FIELD(temp_r3, u32 *, 0x1F0) = temp_r3_2;
        if (temp_r3_2 != 0) {
            fn_8002010C(M2C_FIELD(temp_r3, u32 *, 0x1F0), 0U, (*( f32 *)(void *)&(temp_ret_2)));
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), M2C_UNK **, 0x24) = (int *)(&fn_12_6EB4);
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u32 *, 0x294) = temp_r3;
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), s32 *, 0x298) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
            M2C_FIELD(temp_r3, s32 *, 0x1F4) = (s32) M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), s32 *, 0);
            temp_r0 = M2C_FIELD(arg1, u8 *, 0x31) & 0xF;
            if (temp_r0 != 1) {
                if (temp_r0 < 1) {
                    goto block_9;
                }
                if (temp_r0 < 3) {
                    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x292) = 2U;
                    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x291) = 4U;
                    temp_r26 = M2C_FIELD(temp_r3, u32 *, 0x1F0);
                    phi_r30 = 0x169F;
                    if ((s8) M2C_FIELD(temp_r26, u8 *, 0x291) > 0) {
                        phi_r7 = 0;
                        phi_r8 = (void *) temp_r26;
loop_69:
                        if (phi_r7 < (s8) M2C_FIELD(temp_r26, u8 *, 0x291)) {
                            if ((s8) M2C_FIELD(temp_r26, u8 *, 0x292) == 0) {
                                phi_r6 = -0x1000;
                                if (phi_r7 & 1) {
                                    phi_r6 = 0x1000;
                                }
                                M2C_FIELD(phi_r8, s16 *, 0x278) = phi_r6;
                            } else {
                                M2C_FIELD(phi_r8, s16 *, 0x278) = 0;
                            }
                            M2C_FIELD(phi_r8, s16 *, 0x27A) = -0x8000;
                            M2C_FIELD(phi_r8, s16 *, 0x27C) = 0;
                            phi_r7 += 1;
                            phi_r8 += 6;
                            goto loop_69;
                        }
                        if ((s8) lbl_12_bss_20 == 0) {
                            fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                            lbl_12_bss_20 = 1;
                        }
                        sp5C = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0);
                        temp_r25 = &sp5C + ((s8) M2C_FIELD(temp_r26, u8 *, 0x292) * 0xC);
                        sp60 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 4);
                        sp64 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 8);
                        sp68 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0xC);
                        sp6C = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x10);
                        sp70 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x14);
                        sp74 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x18);
                        sp78 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x1C);
                        sp7C = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x20);
                        phi_r24 = 0;
                        phi_r22 = 0;
                        phi_r21 = temp_r26;
loop_80:
                        if (phi_r24 < (s8) M2C_FIELD(temp_r26, u8 *, 0x291)) {
                            phi_r23 = 1U;
loop_77:
                            sp8 = lbl_12_rodata_1EC;
                            temp_r9 = M2C_FIELD(temp_r25, void **, 0);
                            sp24 = M2C_FIELD(temp_r9, s32 *, 0);
                            sp28 = M2C_FIELD(temp_r9, s32 *, 4);
                            if ((fn_800D13CC(&sp24, M2C_FIELD(temp_r25, s32 *, 4) + phi_r22, phi_r21 + 0x278, M2C_FIELD(temp_r26, s32 *, 0x10) + 0x40, &sp8) == -1) && (phi_r23 != 0U)) {
                                fn_800D335C((u32) &sp14, (u32) M2C_FIELD(temp_r25, void **, 0), 0U, (u32) M2C_FIELD(temp_r25, u16 *, 8), 0U, 0U, 0U, 1U, (f32) (s8) M2C_FIELD(temp_r25, u8 *, 0xA));
                                temp_r6 = M2C_FIELD(temp_r25, void **, 0);
                                temp_r5 = M2C_FIELD(temp_r6, s32 *, 0);
                                sp1C = temp_r5;
                                sp20 = M2C_FIELD(temp_r6, s32 *, 4);
                                if (fn_800D14F0(&sp1C, 0x2B00, temp_r5, (s32) temp_r6) == 0) {
                                    fn_800C9B60(M2C_FIELD(temp_r25, void **, 0));
                                }
                                phi_r23 = 0U;
                                goto loop_77;
                            }
                            phi_r24 += 1;
                            phi_r22 += 0xC;
                            phi_r21 += 6;
                            goto loop_80;
                        }
                    }
                } else {
block_9:
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x1D8) = (int *)(&fn_12_6E34);
                    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), s8 *, 0x290) = 6;
                    temp_f31 = lbl_12_rodata_234;
                    temp_f30 = lbl_12_rodata_25C;
                    temp_f29 = lbl_12_rodata_308;
                    temp_f27 = lbl_12_rodata_258;
                    temp_f26 = lbl_12_rodata_244;
                    temp_f25 = lbl_12_rodata_240;
                    phi_r23_2 = &lbl_12_data_80;
                    phi_r27 = (unsigned char *)(M2C_FIELD(temp_r3, u32 *, 0x1F0) + 0x38);
                    phi_r28 = 0;
                    phi_r30 = 0x16AF;
                    do {
                        M2C_FIELD(phi_r27, f32 *, 0) = (f32) M2C_FIELD(phi_r23_2, f32 *, 0);
                        M2C_FIELD(phi_r27, f32 *, 4) = (f32) M2C_FIELD(phi_r23_2, f32 *, 4);
                        M2C_FIELD(phi_r27, f32 *, 8) = (f32) M2C_FIELD(phi_r23_2, f32 *, 8);
                        if (M2C_FIELD(phi_r23_2, f32 *, 4) < temp_f31) {
                            phi_f1 = lbl_12_rodata_2EC;
                        } else {
                            phi_f1 = lbl_12_rodata_25C;
                        }
                        M2C_FIELD(phi_r27, f32 *, 0xC) = (f32) (M2C_FIELD(phi_r27, f32 *, 0) + temp_f31);
                        M2C_FIELD(phi_r27, f32 *, 0x10) = (f32) (M2C_FIELD(phi_r27, f32 *, 4) + phi_f1);
                        M2C_FIELD(phi_r27, f32 *, 0x14) = (f32) (M2C_FIELD(phi_r27, f32 *, 8) + temp_f30);
                        M2C_FIELD(phi_r27, f32 *, 0x18) = (f32) M2C_FIELD(phi_r27, f32 *, 0xC);
                        M2C_FIELD(phi_r27, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r27, f32 *, 0x10);
                        M2C_FIELD(phi_r27, f32 *, 0x20) = (f32) (M2C_FIELD(phi_r27, f32 *, 0x20) + temp_f29);
                        M2C_FIELD(phi_r27, s32 *, 0x24) = (s32) (temp_r3 + 0x40);
                        temp_r28 = phi_r28 + 1;
                        M2C_FIELD(phi_r27, f32 *, 0x30) = (f32) (temp_f26 * ((f32) fn_80015AFC(3) / temp_f27));
                        M2C_FIELD(phi_r27, f32 *, 0x34) = (f32) lbl_80385B08;
                        M2C_FIELD(phi_r27, f32 *, 0x38) = temp_f25;
                        M2C_FIELD(phi_r27, s8 *, 0x40) = 0xC8;
                        M2C_FIELD(phi_r27, s8 *, 0x41) = 0x7F;
                        M2C_FIELD(phi_r27, s8 *, 0x42) = 0x2F;
                        M2C_FIELD(phi_r27, s8 *, 0x43) = 0xFF;
                        M2C_FIELD(phi_r27, s8 *, 0x44) = 1;
                        phi_r23_2 += 0xC;
                        phi_r27 += 0x48;
                        phi_r28 = temp_r28;
                    } while (temp_r28 < 6);
                    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x292) = 1U;
                    M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x291) = 2U;
                    temp_r23 = M2C_FIELD(temp_r3, u32 *, 0x1F0);
                    if ((s8) M2C_FIELD(temp_r23, u8 *, 0x291) > 0) {
                        phi_r7_2 = 0;
                        phi_r8_2 = (void *) temp_r23;
loop_22:
                        if (phi_r7_2 < (s8) M2C_FIELD(temp_r23, u8 *, 0x291)) {
                            if ((s8) M2C_FIELD(temp_r23, u8 *, 0x292) == 0) {
                                phi_r6_2 = -0x1000;
                                if (phi_r7_2 & 1) {
                                    phi_r6_2 = 0x1000;
                                }
                                M2C_FIELD(phi_r8_2, s16 *, 0x278) = phi_r6_2;
                            } else {
                                M2C_FIELD(phi_r8_2, s16 *, 0x278) = 0;
                            }
                            M2C_FIELD(phi_r8_2, s16 *, 0x27A) = -0x8000;
                            M2C_FIELD(phi_r8_2, s16 *, 0x27C) = 0;
                            phi_r7_2 += 1;
                            phi_r8_2 += 6;
                            goto loop_22;
                        }
                        if ((s8) lbl_12_bss_20 == 0) {
                            fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                            lbl_12_bss_20 = 1;
                        }
                        spA4 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0);
                        temp_r24 = &spA4 + ((s8) M2C_FIELD(temp_r23, u8 *, 0x292) * 0xC);
                        spA8 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 4);
                        spAC = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 8);
                        spB0 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0xC);
                        spB4 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x10);
                        spB8 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x14);
                        spBC = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x18);
                        spC0 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x1C);
                        spC4 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x20);
                        phi_r25 = 0;
                        phi_r20 = 0;
                        phi_r21_2 = temp_r23;
loop_33:
                        if (phi_r25 < (s8) M2C_FIELD(temp_r23, u8 *, 0x291)) {
                            phi_r26 = 1U;
loop_30:
                            sp10 = lbl_12_rodata_1EC;
                            temp_r9_2 = M2C_FIELD(temp_r24, void **, 0);
                            sp54 = M2C_FIELD(temp_r9_2, s32 *, 0);
                            sp58 = M2C_FIELD(temp_r9_2, s32 *, 4);
                            if ((fn_800D13CC(&sp54, M2C_FIELD(temp_r24, s32 *, 4) + phi_r20, phi_r21_2 + 0x278, M2C_FIELD(temp_r23, s32 *, 0x10) + 0x40, &sp10) == -1) && (phi_r26 != 0U)) {
                                fn_800D335C((u32) &sp44, (u32) M2C_FIELD(temp_r24, void **, 0), 0U, (u32) M2C_FIELD(temp_r24, u16 *, 8), 0U, 0U, 0U, 1U, (f32) (s8) M2C_FIELD(temp_r24, u8 *, 0xA));
                                temp_r6_2 = M2C_FIELD(temp_r24, void **, 0);
                                temp_r5_2 = M2C_FIELD(temp_r6_2, s32 *, 0);
                                sp4C = temp_r5_2;
                                sp50 = M2C_FIELD(temp_r6_2, s32 *, 4);
                                if (fn_800D14F0(&sp4C, 0x2B00, temp_r5_2, (s32) temp_r6_2) == 0) {
                                    fn_800C9B60(M2C_FIELD(temp_r24, void **, 0));
                                }
                                phi_r26 = 0U;
                                goto loop_30;
                            }
                            phi_r25 += 1;
                            phi_r20 += 0xC;
                            phi_r21_2 += 6;
                            goto loop_33;
                        }
                    }
                }
            } else {
                M2C_FIELD(temp_r3, M2C_UNK **, 0x1D8) = (int *)(&fn_12_6E34);
                M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), s8 *, 0x290) = 8;
                temp_f31_2 = lbl_12_rodata_234;
                temp_f25_2 = lbl_12_rodata_25C;
                temp_f26_2 = lbl_12_rodata_308;
                temp_f28 = lbl_12_rodata_258;
                temp_f29_2 = lbl_12_rodata_244;
                temp_f30_2 = lbl_12_rodata_240;
                phi_r20_2 = &lbl_12_data_20;
                phi_r23_3 = (unsigned char *)(M2C_FIELD(temp_r3, u32 *, 0x1F0) + 0x38);
                phi_r24_2 = 0;
                phi_r30 = 0x5B1;
                do {
                    M2C_FIELD(phi_r23_3, f32 *, 0) = (f32) M2C_FIELD(phi_r20_2, f32 *, 0);
                    M2C_FIELD(phi_r23_3, f32 *, 4) = (f32) M2C_FIELD(phi_r20_2, f32 *, 4);
                    M2C_FIELD(phi_r23_3, f32 *, 8) = (f32) M2C_FIELD(phi_r20_2, f32 *, 8);
                    if (M2C_FIELD(phi_r20_2, f32 *, 4) < temp_f31_2) {
                        phi_f1_2 = lbl_12_rodata_2EC;
                    } else {
                        phi_f1_2 = lbl_12_rodata_25C;
                    }
                    M2C_FIELD(phi_r23_3, f32 *, 0xC) = (f32) (M2C_FIELD(phi_r23_3, f32 *, 0) + temp_f31_2);
                    M2C_FIELD(phi_r23_3, f32 *, 0x10) = (f32) (M2C_FIELD(phi_r23_3, f32 *, 4) + phi_f1_2);
                    M2C_FIELD(phi_r23_3, f32 *, 0x14) = (f32) (M2C_FIELD(phi_r23_3, f32 *, 8) + temp_f25_2);
                    M2C_FIELD(phi_r23_3, f32 *, 0x18) = (f32) M2C_FIELD(phi_r23_3, f32 *, 0xC);
                    M2C_FIELD(phi_r23_3, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r23_3, f32 *, 0x10);
                    M2C_FIELD(phi_r23_3, f32 *, 0x20) = (f32) (M2C_FIELD(phi_r23_3, f32 *, 0x20) + temp_f26_2);
                    M2C_FIELD(phi_r23_3, s32 *, 0x24) = (s32) (temp_r3 + 0x40);
                    temp_r24_2 = phi_r24_2 + 1;
                    M2C_FIELD(phi_r23_3, f32 *, 0x30) = (f32) (temp_f29_2 * ((f32) fn_80015AFC(3) / temp_f28));
                    M2C_FIELD(phi_r23_3, f32 *, 0x34) = (f32) lbl_80385B08;
                    M2C_FIELD(phi_r23_3, f32 *, 0x38) = temp_f30_2;
                    M2C_FIELD(phi_r23_3, s8 *, 0x40) = 0x5F;
                    M2C_FIELD(phi_r23_3, s8 *, 0x41) = 0xFF;
                    M2C_FIELD(phi_r23_3, s8 *, 0x42) = 0xFF;
                    M2C_FIELD(phi_r23_3, s8 *, 0x43) = 0xFF;
                    M2C_FIELD(phi_r23_3, s8 *, 0x44) = 0;
                    phi_r20_2 += 0xC;
                    phi_r23_3 += 0x48;
                    phi_r24_2 = temp_r24_2;
                } while (temp_r24_2 < 8);
                M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x292) = 0U;
                M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x1F0), u8 *, 0x291) = 4U;
                temp_r26_2 = M2C_FIELD(temp_r3, u32 *, 0x1F0);
                if ((s8) M2C_FIELD(temp_r26_2, u8 *, 0x291) > 0) {
                    phi_r6_3 = 0;
                    phi_r7_3 = (void *) temp_r26_2;
loop_48:
                    if (phi_r6_3 < (s8) M2C_FIELD(temp_r26_2, u8 *, 0x291)) {
                        if ((s8) M2C_FIELD(temp_r26_2, u8 *, 0x292) == 0) {
                            phi_r4 = -0x1000;
                            if (phi_r6_3 & 1) {
                                phi_r4 = 0x1000;
                            }
                            M2C_FIELD(phi_r7_3, s16 *, 0x278) = phi_r4;
                        } else {
                            M2C_FIELD(phi_r7_3, s16 *, 0x278) = 0;
                        }
                        M2C_FIELD(phi_r7_3, s16 *, 0x27A) = -0x8000;
                        M2C_FIELD(phi_r7_3, s16 *, 0x27C) = 0;
                        phi_r6_3 += 1;
                        phi_r7_3 += 6;
                        goto loop_48;
                    }
                    if ((s8) lbl_12_bss_20 == 0) {
                        fn_801EF254((u32) &lbl_12_bss_8, (u32) fn_800CA318, 0U, 8U, 3U);
                        lbl_12_bss_20 = 1;
                    }
                    sp80 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0);
                    temp_r25_2 = &sp80 + ((s8) M2C_FIELD(temp_r26_2, u8 *, 0x292) * 0xC);
                    sp84 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 4);
                    sp88 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 8);
                    sp8C = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0xC);
                    sp90 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x10);
                    sp94 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x14);
                    sp98 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x18);
                    sp9C = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x1C);
                    spA0 = M2C_FIELD(&lbl_12_rodata_1C8, s32 *, 0x20);
                    phi_r24_3 = 0;
                    phi_r22_2 = 0;
                    phi_r21_3 = temp_r26_2;
loop_59:
                    if (phi_r24_3 < (s8) M2C_FIELD(temp_r26_2, u8 *, 0x291)) {
                        phi_r23_4 = 1U;
loop_56:
                        spC = lbl_12_rodata_1EC;
                        temp_r9_3 = M2C_FIELD(temp_r25_2, void **, 0);
                        sp3C = M2C_FIELD(temp_r9_3, s32 *, 0);
                        sp40 = M2C_FIELD(temp_r9_3, s32 *, 4);
                        if ((fn_800D13CC(&sp3C, M2C_FIELD(temp_r25_2, s32 *, 4) + phi_r22_2, phi_r21_3 + 0x278, M2C_FIELD(temp_r26_2, s32 *, 0x10) + 0x40, &spC) == -1) && (phi_r23_4 != 0U)) {
                            fn_800D335C((u32) &sp2C, (u32) M2C_FIELD(temp_r25_2, void **, 0), 0U, (u32) M2C_FIELD(temp_r25_2, u16 *, 8), 0U, 0U, 0U, 1U, (f32) (s8) M2C_FIELD(temp_r25_2, u8 *, 0xA));
                            temp_r6_3 = M2C_FIELD(temp_r25_2, void **, 0);
                            temp_r5_3 = M2C_FIELD(temp_r6_3, s32 *, 0);
                            sp34 = temp_r5_3;
                            sp38 = M2C_FIELD(temp_r6_3, s32 *, 4);
                            if (fn_800D14F0(&sp34, 0x2B00, temp_r5_3, (s32) temp_r6_3) == 0) {
                                fn_800C9B60(M2C_FIELD(temp_r25_2, void **, 0));
                            }
                            phi_r23_4 = 0U;
                            goto loop_56;
                        }
                        phi_r24_3 += 1;
                        phi_r22_2 += 0xC;
                        phi_r21_3 += 6;
                        goto loop_59;
                    }
                }
            }
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_6C1C);
            M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float))(fn_80123034);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_12_6C18);
            if (fn_80123238(temp_r3, (u32) arg1) != 0) {
                M2C_FIELD(temp_r3, s32 *, 0xA8) = phi_r30;
                fn_8001F4C0((void *) temp_r3, 0xFFFF);
                M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
                M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) (lbl_12_rodata_25C * (f32) M2C_FIELD(arg1, u8 *, 0x33));
                M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_12_rodata_254;
            } else {
                fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
            }
            goto block_84;
        }
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        return 0U;
    }
block_84:
    return temp_r3;
}
