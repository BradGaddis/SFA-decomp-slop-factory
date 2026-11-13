#include "types.h"

extern M2C_UNK fn_8_3B7D8();              /* extern */
extern f32 fn_8_49ED0();                              /* extern */
extern M2C_UNK fn_8_4AA88();           /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern M2C_UNK memcpy();                      /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern s32 *lbl_8_bss_28;
extern s32 *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3EE14(void *arg0, u8 *arg1, u32 arg2, u8 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *sp68;
    u32 sp64;
    u32 sp60;
    u32 sp5C;
    u32 sp58;
    u32 sp54;
    u32 sp50;
    M2C_UNK sp4C;
    M2C_UNK sp48;
    M2C_UNK sp44;
    M2C_UNK sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    u8 sp30;
    u8 sp28;
    u8 sp20;
    u8 sp18;
    u8 sp10;
    u8 sp8;
    M2C_UNK **temp_r4_14;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_15;
    M2C_UNK *temp_r4_8;
    f32 temp_f1;
    s32 temp_cr0_eq;
    s32 temp_r25_2;
    s32 temp_r3_3;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r27_3;
    u32 temp_r27_4;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r5;
    u32 temp_r6_2;
    u32 temp_r7_3;
    u32 temp_r8;
    void *temp_r25;
    void *temp_r25_3;
    void *temp_r25_4;
    void *temp_r26_4;
    void *temp_r26_5;
    u8 *temp_r27;
    void *temp_r27_2;
    u8 *temp_r3_4;
    void *temp_r3_6;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    u32 phi_r29;
    u8 *phi_r25;
    u8 *phi_r26;
    u8 *phi_r25_2;
    u8 *phi_r24;
    u8 *phi_r23;
    u8 *phi_r25_3;
    u8 *phi_r27;
    u32 *phi_r3_2;
    u32 phi_r26_2;
    void *phi_r30;
    u8 *phi_r25_4;
    u32 *phi_r3_3;
    u32 phi_r25_5;
    s32 phi_r3_4;
    s32 phi_r7;
    M2C_UNK *phi_r8;
    M2C_UNK *phi_r4;
    void *phi_r6_2;
    u8 *phi_r25_6;
    u8 *phi_r26_3;
    u32 phi_r29_2;
    u8 *phi_r26_4;
    u8 *phi_r25_7;
    u8 *phi_r26_5;
    s32 phi_r6_3;
    M2C_UNK **phi_r7_2;
    s32 phi_r6_4;
    s32 phi_r8_2;
    s32 phi_r5;
    u32 phi_r29_3;
    u32 phi_r0;

    phi_r29 = arg2;
    phi_r30 = arg3;
    phi_r29_2 = arg2;
    phi_r29_3 = arg2;
    if (arg2 != 0) {
        phi_ctr = lbl_8_bss_34;
        phi_r6 = 0;
        phi_r7_2 = lbl_8_bss_24;
        phi_r6_4 = 0;
        phi_r8_2 = lbl_8_bss_30;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                phi_r3 = *phi_r7_2;
                phi_r5 = 0;
loop_4:
                if (phi_r3 != NULL) {
                    phi_r3 = *phi_r3;
                    phi_r5 += 1;
                    goto loop_4;
                }
                temp_r6 = phi_r6_4 + (((1 << (phi_r8_2 + 1)) + 0x10) * phi_r5);
                temp_ctr = phi_ctr - 1;
                phi_ctr = temp_ctr;
                phi_r6 = temp_r6;
                phi_r7_2 += 4;
                phi_r6_4 = temp_r6;
                phi_r8_2 += 1;
            } while (temp_ctr != 0U);
        }
        temp_r26 = phi_r6 + lbl_8_bss_1C;
        if ((arg2 > temp_r26) || ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r26 - arg2))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r3 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = temp_r3 + arg2;
        if (temp_r4 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
            temp_r27 = M2C_FIELD(arg0, void **, 8) + (temp_r3 * 0xC);
            temp_r26_2 = (temp_r27 - arg1) / 12;
            phi_r27 = temp_r27;
            if (arg2 > temp_r26_2) {
                phi_r25 = temp_r27;
                phi_r25_2 = temp_r27;
loop_15:
                if (phi_r29 > temp_r26_2) {
                    if (phi_r25 != NULL) {
                        M2C_FIELD(phi_r25, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
                        fn_8_3B7D8(&sp4C, phi_r25);
                        temp_r4_2 = M2C_FIELD(arg3, s32 *, 8);
                        sp30 = sp34;
                        fn_8_4AFDC(phi_r25, temp_r4_2, temp_r4_2 + M2C_FIELD(arg3, s32 *, 0), &sp4C, &sp30);
                    }
                    temp_r25 = phi_r25 + 0xC;
                    temp_r29 = phi_r29 - 1;
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    phi_r29 = temp_r29;
                    phi_r25 = temp_r25;
                    phi_r25_2 = temp_r25;
                    phi_r29_3 = temp_r29;
                    goto loop_15;
                }
                phi_r26 = arg1;
loop_20:
                if (phi_r26 < temp_r27) {
                    if (phi_r25_2 != NULL) {
                        M2C_FIELD(phi_r25_2, s32 *, 4) = (s32) M2C_FIELD(phi_r26, s32 *, 4);
                        fn_8_3B7D8(&sp48, phi_r25_2);
                        temp_r4_3 = M2C_FIELD(phi_r26, s32 *, 8);
                        sp28 = sp2C;
                        fn_8_4AFDC(phi_r25_2, temp_r4_3, temp_r4_3 + M2C_FIELD(phi_r26, s32 *, 0), &sp48, &sp28);
                    }
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    phi_r26 += 0xC;
                    phi_r25_2 += 0xC;
                    goto loop_20;
                }
            } else {
                temp_r25_2 = arg2 * 0xC;
                phi_r24 = temp_r27 - temp_r25_2;
                phi_r23 = temp_r27;
loop_26:
                if (phi_r24 < temp_r27) {
                    if (phi_r23 != NULL) {
                        M2C_FIELD(phi_r23, s32 *, 4) = (s32) M2C_FIELD(phi_r24, s32 *, 4);
                        fn_8_3B7D8(&sp44, phi_r23);
                        temp_r4_4 = M2C_FIELD(phi_r24, s32 *, 8);
                        sp20 = sp24;
                        fn_8_4AFDC(phi_r23, temp_r4_4, temp_r4_4 + M2C_FIELD(phi_r24, s32 *, 0), &sp44, &sp20);
                    }
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    phi_r24 += 0xC;
                    phi_r23 += 0xC;
                    goto loop_26;
                }
                temp_r4_5 = (temp_r26_2 - arg2) * 0xC;
                if (((u32) (temp_r27 - temp_r4_5) <= arg3) && (arg3 < temp_r27)) {
                    phi_r30 = arg3 + temp_r25_2;
                }
                phi_r25_3 = arg1 + temp_r4_5;
loop_38:
                if (phi_r25_3 > arg1) {
                    temp_r27_2 = phi_r27 - 0xC;
                    sp50 = -1U;
                    temp_r25_3 = phi_r25_3 - 0xC;
                    phi_r25_3 = temp_r25_3;
                    phi_r27 = temp_r27_2;
                    if ((u32) M2C_FIELD(phi_r25_3, u32 *, -0xC) < 0U) {
                        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        abort();
                    }
                    temp_r4_6 = M2C_FIELD(temp_r25_3, u32 *, 0);
                    sp54 = temp_r4_6;
                    phi_r3_2 = &sp50;
                    if (temp_r4_6 < sp50) {
                        phi_r3_2 = &sp54;
                    }
                    temp_r26_3 = *phi_r3_2;
                    if (temp_r27_2 == temp_r25_3) {
                        fn_8_4B2A8(temp_r27_2, 0, 0, 0, 0);
                        fn_8_4AA88(temp_r27_2, temp_r26_3, 1);
                    } else {
                        fn_8_4AA88(temp_r27_2, temp_r26_3, 0);
                        memcpy(M2C_FIELD(temp_r27_2, s32 *, 8), M2C_FIELD(temp_r25_3, s32 *, 8), temp_r26_3);
                    }
                    goto loop_38;
                }
            }
            phi_r26_2 = phi_r29_3;
            phi_r25_4 = arg1;
loop_48:
            if (phi_r26_2 != 0) {
                sp58 = -1U;
                if ((u32) M2C_FIELD(phi_r30, u32 *, 0) < 0U) {
                    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    abort();
                }
                temp_r4_7 = M2C_FIELD(phi_r30, u32 *, 0);
                sp5C = temp_r4_7;
                phi_r3_3 = &sp58;
                if (temp_r4_7 < sp58) {
                    phi_r3_3 = &sp5C;
                }
                temp_r27_3 = *phi_r3_3;
                if (phi_r25_4 == phi_r30) {
                    fn_8_4B2A8(phi_r25_4, 0, 0, 0, 0);
                    fn_8_4AA88(phi_r25_4, temp_r27_3, 1);
                } else {
                    fn_8_4AA88(phi_r25_4, temp_r27_3, 0);
                    memcpy(M2C_FIELD(phi_r25_4, s32 *, 8), M2C_FIELD(phi_r30, s32 *, 8), temp_r27_3);
                }
                phi_r26_2 -= 1;
                phi_r25_4 += 0xC;
                goto loop_48;
            }
            return;
        }
        sp60 = 0;
        sp64 = 0;
        sp68 = NULL;
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0);
        phi_r0 = 1U;
        if (temp_r3_2 != 0) {
            phi_r0 = temp_r3_2;
        }
        phi_r25_5 = phi_r0;
loop_56:
        if (temp_r4 > phi_r25_5) {
            if (phi_r25_5 < (u32) (temp_r26 >> 1U)) {
                phi_r25_5 *= 2;
            } else {
                phi_r25_5 = temp_r26;
            }
            goto loop_56;
        }
        temp_r5 = phi_r25_5 * 0xC;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            phi_r6_2 = NULL;
        } else {
            temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {
                phi_r3_4 = 0;
            } else {
                temp_r3_3 = 0x1F - CLZ(temp_r0);
                phi_r3_4 = temp_r3_3;
                if (temp_r3_3 >= (s32) lbl_8_bss_34) {
                    phi_r3_4 = -1;
                }
            }
            if ((phi_r3_4 != -1) && (temp_r7 = phi_r3_4 * 4, temp_r4_8 = *(lbl_8_bss_24 + temp_r7), phi_r4 = temp_r4_8, ((temp_r4_8 == NULL) == 0))) {
                if ((temp_r4_8 < (u32) lbl_8_bss_10) || (temp_r4_8 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    phi_r6_2 = NULL;
                } else {
                    *(lbl_8_bss_24 + temp_r7) = *temp_r4_8;
                    goto block_89;
                }
            } else {
                phi_r7 = 1 << (lbl_8_bss_30 + (phi_r3_4 + 1));
                phi_r4 = (s32 *) lbl_8_bss_18;
                if (phi_r3_4 == -1) {
                    phi_r7 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_2 = phi_r7 + 0x10;
                if (temp_r0_2 > (u32) lbl_8_bss_1C) {
                    phi_r8 = lbl_8_bss_28;
loop_84:
                    if (phi_r8 != NULL) {
                        temp_r7_2 = M2C_FIELD(phi_r8, s32 *, 8);
                        temp_r6_2 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_2;
                        if (temp_r6_2 == 0U) {
                            temp_r4_9 = M2C_FIELD(phi_r8, s32 ***, 4);
                            if (temp_r4_9 != NULL) {
                                *temp_r4_9 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            temp_r4_10 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            if (temp_r4_10 != NULL) {
                                M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == phi_r8) {
                                lbl_8_bss_28 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            phi_r4 = phi_r8;
                        } else if (temp_r6_2 > 0x10U) {
                            M2C_FIELD(phi_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r0_2);
                            phi_r4 = phi_r8 + temp_r6_2;
                        } else {
                            phi_r8 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            goto loop_84;
                        }
                    }
                    if (phi_r8 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        phi_r6_2 = NULL;
                    } else {
                        goto block_89;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_2;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_2;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_89:
                    if (phi_r3_4 == -1) {
                        M2C_FIELD(phi_r4, u32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(phi_r4, u32 *, 8) = (u32) phi_r3_4;
                    }
                    M2C_FIELD(phi_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4;
                    }
                    M2C_FIELD(phi_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
                    lbl_8_bss_2C = phi_r4;
                    M2C_FIELD(phi_r4, s32 *, 0xC) = 0;
                    phi_r6_2 = phi_r4 + 0x10;
                }
            }
        }
        sp68 = phi_r6_2;
        sp60 = phi_r25_5;
        temp_r3_4 = M2C_FIELD(arg0, void **, 8);
        temp_r27_4 = temp_r3_4 + (M2C_FIELD(arg0, u32 *, 4) * 0xC);
        phi_r25_6 = temp_r3_4;
        phi_r26_3 = phi_r6_2;
        phi_r26_4 = phi_r6_2;
        phi_r25_7 = temp_r3_4;
        phi_r26_5 = phi_r6_2;
loop_99:
        if (phi_r25_6 < arg1) {
            if (phi_r26_3 != NULL) {
                M2C_FIELD(phi_r26_3, s32 *, 4) = (s32) M2C_FIELD(phi_r25_6, s32 *, 4);
                fn_8_3B7D8(&sp40, phi_r26_3);
                temp_r4_11 = M2C_FIELD(phi_r25_6, s32 *, 8);
                sp18 = sp1C;
                fn_8_4AFDC(phi_r26_3, temp_r4_11, temp_r4_11 + M2C_FIELD(phi_r25_6, s32 *, 0), &sp40, &sp18);
            }
            temp_r25_4 = phi_r25_6 + 0xC;
            temp_r26_4 = phi_r26_3 + 0xC;
            sp64 += 1;
            phi_r25_6 = temp_r25_4;
            phi_r26_3 = temp_r26_4;
            phi_r26_4 = temp_r26_4;
            phi_r25_7 = temp_r25_4;
            phi_r26_5 = temp_r26_4;
            goto loop_99;
        }
loop_104:
        if (phi_r29_2 != 0) {
            if (phi_r26_4 != NULL) {
                M2C_FIELD(phi_r26_4, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
                fn_8_3B7D8(&sp3C, phi_r26_4);
                temp_r4_12 = M2C_FIELD(arg3, s32 *, 8);
                sp10 = sp14;
                fn_8_4AFDC(phi_r26_4, temp_r4_12, temp_r4_12 + M2C_FIELD(arg3, s32 *, 0), &sp3C, &sp10);
            }
            temp_r26_5 = phi_r26_4 + 0xC;
            sp64 += 1;
            phi_r29_2 -= 1;
            phi_r26_4 = temp_r26_5;
            phi_r26_5 = temp_r26_5;
            goto loop_104;
        }
loop_109:
        if (phi_r25_7 < temp_r27_4) {
            if (phi_r26_5 != NULL) {
                M2C_FIELD(phi_r26_5, s32 *, 4) = (s32) M2C_FIELD(phi_r25_7, s32 *, 4);
                fn_8_3B7D8(&sp38, phi_r26_5);
                temp_r4_13 = M2C_FIELD(phi_r25_7, s32 *, 8);
                sp8 = spC;
                fn_8_4AFDC(phi_r26_5, temp_r4_13, temp_r4_13 + M2C_FIELD(phi_r25_7, s32 *, 0), &sp38, &sp8);
            }
            sp64 += 1;
            phi_r25_7 += 0xC;
            phi_r26_5 += 0xC;
            goto loop_109;
        }
        if (&sp60 != arg0) {
            temp_r3_5 = sp60;
            sp60 = M2C_FIELD(arg0, u32 *, 0);
            M2C_FIELD(arg0, u32 *, 0) = temp_r3_5;
            temp_r3_6 = sp68;
            sp68 = M2C_FIELD(arg0, void **, 8);
            M2C_FIELD(arg0, void **, 8) = temp_r3_6;
            temp_r3_7 = sp64;
            sp64 = M2C_FIELD(arg0, u32 *, 4);
            M2C_FIELD(arg0, u32 *, 4) = temp_r3_7;
        }
        temp_f1 = fn_8_49ED0(&sp60);
        temp_cr0_eq = sp68 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3_8 = sp68 - 0x10;
            if (temp_r3_8 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((sp68 < (u32) lbl_8_bss_10) || (sp68 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            temp_r4_14 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
            if (temp_r4_14 != NULL) {
                *temp_r4_14 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
            }
            temp_r4_15 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
            if (temp_r4_15 != NULL) {
                M2C_FIELD(temp_r4_15, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
            }
            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
            }
            temp_r7_3 = M2C_FIELD(temp_r3_8, u32 *, 8);
            phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((u32) lbl_8_bss_18 == (u32) (temp_r3_8 + phi_r6_3)) {
                lbl_8_bss_18 = temp_r3_8;
                lbl_8_bss_1C += phi_r6_3;
                return;
            }
            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_8;
                }
                M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                lbl_8_bss_28 = (M2C_UNK *) temp_r3_8;
                return;
            }
            M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = temp_r3_8;
        }
    }
}