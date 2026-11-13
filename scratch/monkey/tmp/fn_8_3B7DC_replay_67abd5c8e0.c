#include "types.h"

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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3B7DC(void *arg0, s32 *arg1, u32 arg2, s32 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4_12;
    M2C_UNK **temp_r4_6;
    M2C_UNK *temp_r4_13;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    s32 *temp_r30;
    s32 *temp_r4_10;
    s32 *temp_r4_4;
    s32 *temp_r4_8;
    s32 *temp_r4_9;
    s32 *temp_r5_4;
    s32 *temp_r5_5;
    s32 *temp_r5_6;
    s32 *temp_r5_7;
    s32 *temp_r7_3;
    s32 *temp_r7_4;
    s32 temp_r24;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r5_3;
    s32 temp_r6;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_ctr_10;
    u32 temp_ctr_11;
    u32 temp_ctr_2;
    u32 temp_ctr_3;
    u32 temp_ctr_4;
    u32 temp_ctr_5;
    u32 temp_ctr_6;
    u32 temp_ctr_7;
    u32 temp_ctr_8;
    u32 temp_ctr_9;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r25;
    u32 temp_r29;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r4;
    u32 temp_r4_11;
    u32 temp_r6_2;
    u32 temp_r7_5;
    u32 temp_r8;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *temp_r5;
    void *temp_r5_2;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    u8 *phi_r5;
    u8 *phi_r4;
    u32 phi_ctr_2;
    u8 *phi_r5_2;
    u8 *phi_r4_2;
    u32 phi_ctr_3;
    s32 *phi_r6_2;
    s32 *phi_r4_3;
    u32 phi_ctr_4;
    s32 *phi_r4_4;
    u32 phi_ctr_5;
    u32 phi_r28;
    s32 phi_r3_2;
    s32 phi_r7;
    M2C_UNK *phi_r8;
    M2C_UNK *phi_r4_5;
    s32 *phi_r6_3;
    s32 *phi_r4_6;
    u32 phi_ctr_6;
    s32 *phi_r4_7;
    u32 phi_ctr_7;
    s32 *phi_r4_8;
    s32 *phi_r5_3;
    u32 phi_ctr_8;
    s32 *phi_r4_9;
    s32 *phi_r5_4;
    u32 phi_ctr_9;
    s32 *phi_r7_2;
    s32 *phi_r5_5;
    u32 phi_ctr_10;
    s32 *phi_r7_3;
    s32 *phi_r5_6;
    u32 phi_ctr_11;
    s32 phi_r6_4;
    M2C_UNK **phi_r7_4;
    s32 phi_r6_5;
    s32 phi_r8_2;
    s32 phi_r5_7;
    u32 phi_r3_3;
    u32 phi_r3_4;
    u32 phi_r0;
    u32 phi_r3_5;
    u32 phi_r3_6;
    u32 phi_r3_7;

    if (arg2 != 0) {
        phi_ctr = lbl_8_bss_34;
        phi_r6 = 0;
        phi_r7_4 = lbl_8_bss_24;
        phi_r6_5 = 0;
        phi_r8_2 = lbl_8_bss_30;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                phi_r3 = *phi_r7_4;
                phi_r5_7 = 0;
loop_4:
                if (phi_r3 != NULL) {
                    phi_r3 = *phi_r3;
                    phi_r5_7 += 1;
                    goto loop_4;
                }
                temp_r6 = phi_r6_5 + (((1 << (phi_r8_2 + 1)) + 0x10) * phi_r5_7);
                temp_ctr = phi_ctr - 1;
                phi_ctr = temp_ctr;
                phi_r6 = temp_r6;
                phi_r7_4 += 4;
                phi_r6_5 = temp_r6;
                phi_r8_2 += 1;
            } while (temp_ctr != 0U);
        }
        temp_r25 = phi_r6 + lbl_8_bss_1C;
        if ((arg2 > temp_r25) || ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r25 - arg2))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r0 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = M2C_FIELD(arg0, u32 *, 0);
        temp_r29 = temp_r0 + arg2;
        if (temp_r29 <= temp_r4) {
            temp_r5 = M2C_FIELD(arg0, s32 **, 8) + (temp_r0 * 4);
            temp_r3 = (s32) (temp_r5 - arg1) / 4;
            phi_r5 = temp_r5;
            phi_r5_2 = temp_r5;
            phi_r6_2 = arg3;
            if (((u32) (temp_r5 - ((temp_r3 - arg2) * 4)) <= arg3) && (arg3 < temp_r5)) {
                phi_r6_2 = arg3 + (arg2 * 4);
            }
            if ((u32) temp_r3 != 0U) {
                temp_r4_2 = temp_r5 + (arg2 * 4);
                temp_r3_2 = (u32) ((temp_r5 + 3) - arg1) >> 2U;
                phi_r4 = temp_r4_2;
                phi_r4_2 = temp_r4_2;
                phi_r3_3 = temp_r3_2;
                if (temp_r5 > arg1) {
                    temp_r0_2 = temp_r3_2 >> 3U;
                    phi_ctr_2 = temp_r0_2;
                    if (temp_r0_2 != 0) {
                        do {
                            M2C_FIELD(phi_r4, s32 *, -4) = (s32) M2C_FIELD(phi_r5, s32 *, -4);
                            M2C_FIELD(phi_r4, s32 *, -8) = (s32) M2C_FIELD(phi_r5, s32 *, -8);
                            M2C_FIELD(phi_r4, s32 *, -0xC) = (s32) M2C_FIELD(phi_r5, s32 *, -0xC);
                            M2C_FIELD(phi_r4, s32 *, -0x10) = (s32) M2C_FIELD(phi_r5, s32 *, -0x10);
                            M2C_FIELD(phi_r4, s32 *, -0x14) = (s32) M2C_FIELD(phi_r5, s32 *, -0x14);
                            M2C_FIELD(phi_r4, s32 *, -0x18) = (s32) M2C_FIELD(phi_r5, s32 *, -0x18);
                            M2C_FIELD(phi_r4, s32 *, -0x1C) = (s32) M2C_FIELD(phi_r5, s32 *, -0x1C);
                            temp_r5_2 = phi_r5 - 0x20;
                            temp_r4_3 = phi_r4 - 0x20;
                            M2C_FIELD(phi_r4, s32 *, -0x20) = (s32) M2C_FIELD(phi_r5, s32 *, -0x20);
                            temp_ctr_2 = phi_ctr_2 - 1;
                            phi_r5 = temp_r5_2;
                            phi_r4 = temp_r4_3;
                            phi_ctr_2 = temp_ctr_2;
                            phi_r5_2 = temp_r5_2;
                            phi_r4_2 = temp_r4_3;
                        } while (temp_ctr_2 != 0);
                        temp_r3_3 = temp_r3_2 & 7;
                        phi_r3_3 = temp_r3_3;
                        if (temp_r3_3 != 0) {
                            goto block_18;
                        }
                    } else {
block_18:
                        phi_ctr_3 = phi_r3_3;
                        do {
                            M2C_FIELD(phi_r4_2, s32 *, -4) = (s32) M2C_FIELD(phi_r5_2, s32 *, -4);
                            temp_ctr_3 = phi_ctr_3 - 1;
                            phi_r5_2 -= 4;
                            phi_r4_2 -= 4;
                            phi_ctr_3 = temp_ctr_3;
                        } while (temp_ctr_3 != 0);
                    }
                }
            }
            phi_r4_3 = arg1;
            phi_r4_4 = arg1;
            phi_r3_4 = arg2;
            if (arg2 != 0) {
                temp_r0_3 = arg2 >> 3U;
                phi_ctr_4 = temp_r0_3;
                if (temp_r0_3 != 0) {
                    do {
                        M2C_FIELD(phi_r4_3, s32 *, 0) = *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 4) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 8) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 0xC) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 0x10) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 0x14) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 0x18) = (s32) *phi_r6_2;
                        M2C_FIELD(phi_r4_3, s32 *, 0x1C) = (s32) *phi_r6_2;
                        temp_r4_4 = phi_r4_3 + 0x20;
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r4_3 = temp_r4_4;
                        phi_ctr_4 = temp_ctr_4;
                        phi_r4_4 = temp_r4_4;
                    } while (temp_ctr_4 != 0);
                    temp_r3_4 = arg2 & 7;
                    phi_r3_4 = temp_r3_4;
                    if (temp_r3_4 != 0) {
                        goto block_24;
                    }
                } else {
block_24:
                    phi_ctr_5 = phi_r3_4;
                    do {
                        *phi_r4_4 = *phi_r6_2;
                        temp_ctr_5 = phi_ctr_5 - 1;
                        phi_r4_4 += 4;
                        phi_ctr_5 = temp_ctr_5;
                    } while (temp_ctr_5 != 0);
                }
            }
            M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + arg2);
            return;
        }
        temp_r30 = M2C_FIELD(arg0, s32 **, 8);
        temp_r24 = (s32) (arg1 - temp_r30) / 4;
        phi_r0 = 1U;
        if (temp_r4 != 0) {
            phi_r0 = temp_r4;
        }
        phi_r28 = phi_r0;
loop_33:
        if (temp_r29 > phi_r28) {
            if (phi_r28 < (u32) (temp_r25 >> 1U)) {
                phi_r28 *= 2;
            } else {
                phi_r28 = temp_r25;
            }
            goto loop_33;
        }
        temp_r5_3 = phi_r28 * 4;
        if (temp_r5_3 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            phi_r6_3 = NULL;
        } else {
            temp_r0_4 = (u32) (temp_r5_3 - 1) >> lbl_8_bss_30;
            if (temp_r0_4 == 0) {
                phi_r3_2 = 0;
            } else {
                temp_r3_5 = 0x1F - CLZ(temp_r0_4);
                phi_r3_2 = temp_r3_5;
                if (temp_r3_5 >= (s32) lbl_8_bss_34) {
                    phi_r3_2 = -1;
                }
            }
            if ((phi_r3_2 != -1) && (temp_r7 = phi_r3_2 * 4, temp_r4_5 = *(lbl_8_bss_24 + temp_r7), phi_r4_5 = temp_r4_5, ((temp_r4_5 == NULL) == 0))) {
                if ((temp_r4_5 < (u32) lbl_8_bss_10) || (temp_r4_5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    phi_r6_3 = NULL;
                } else {
                    *(lbl_8_bss_24 + temp_r7) = *temp_r4_5;
                    goto block_66;
                }
            } else {
                phi_r7 = 1 << (lbl_8_bss_30 + (phi_r3_2 + 1));
                phi_r4_5 = (s32 *) lbl_8_bss_18;
                if (phi_r3_2 == -1) {
                    phi_r7 = (temp_r5_3 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_5 = phi_r7 + 0x10;
                if (temp_r0_5 > (u32) lbl_8_bss_1C) {
                    phi_r8 = lbl_8_bss_28;
loop_61:
                    if (phi_r8 != NULL) {
                        temp_r7_2 = M2C_FIELD(phi_r8, s32 *, 8);
                        temp_r6_2 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_5;
                        if (temp_r6_2 == 0U) {
                            temp_r4_6 = M2C_FIELD(phi_r8, s32 ***, 4);
                            if (temp_r4_6 != NULL) {
                                *temp_r4_6 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            temp_r4_7 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            if (temp_r4_7 != NULL) {
                                M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == phi_r8) {
                                lbl_8_bss_28 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            phi_r4_5 = phi_r8;
                        } else if (temp_r6_2 > 0x10U) {
                            M2C_FIELD(phi_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r0_5);
                            phi_r4_5 = phi_r8 + temp_r6_2;
                        } else {
                            phi_r8 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            goto loop_61;
                        }
                    }
                    if (phi_r8 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        phi_r6_3 = NULL;
                    } else {
                        goto block_66;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_5;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_5;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_66:
                    if (phi_r3_2 == -1) {
                        M2C_FIELD(phi_r4_5, s32 *, 8) = temp_r5_3;
                    } else {
                        M2C_FIELD(phi_r4_5, s32 *, 8) = phi_r3_2;
                    }
                    M2C_FIELD(phi_r4_5, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4_5;
                    }
                    M2C_FIELD(phi_r4_5, M2C_UNK **, 0) = lbl_8_bss_2C;
                    lbl_8_bss_2C = phi_r4_5;
                    M2C_FIELD(phi_r4_5, s32 *, 0xC) = 0;
                    phi_r6_3 = phi_r4_5 + 0x10;
                }
            }
        }
        M2C_FIELD(arg0, s32 **, 8) = phi_r6_3;
        temp_r6_3 = temp_r24 * 4;
        temp_r4_8 = M2C_FIELD(arg0, s32 **, 8) + temp_r6_3;
        phi_r4_6 = temp_r4_8;
        phi_r4_7 = temp_r4_8;
        phi_r3_5 = arg2;
        if (arg2 != 0) {
            temp_r0_6 = arg2 >> 3U;
            phi_ctr_6 = temp_r0_6;
            if (temp_r0_6 != 0) {
                do {
                    M2C_FIELD(phi_r4_6, s32 *, 0) = *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 4) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 8) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 0xC) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 0x10) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 0x14) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 0x18) = (s32) *arg3;
                    M2C_FIELD(phi_r4_6, s32 *, 0x1C) = (s32) *arg3;
                    temp_r4_9 = phi_r4_6 + 0x20;
                    temp_ctr_6 = phi_ctr_6 - 1;
                    phi_r4_6 = temp_r4_9;
                    phi_ctr_6 = temp_ctr_6;
                    phi_r4_7 = temp_r4_9;
                } while (temp_ctr_6 != 0);
                temp_r3_6 = arg2 & 7;
                phi_r3_5 = temp_r3_6;
                if (temp_r3_6 != 0) {
                    goto block_76;
                }
            } else {
block_76:
                phi_ctr_7 = phi_r3_5;
                do {
                    *phi_r4_7 = *arg3;
                    temp_ctr_7 = phi_ctr_7 - 1;
                    phi_r4_7 += 4;
                    phi_ctr_7 = temp_ctr_7;
                } while (temp_ctr_7 != 0);
            }
        }
        if (temp_r30 != NULL) {
            temp_r7_3 = temp_r30 + temp_r6_3;
            temp_r5_4 = M2C_FIELD(arg0, s32 **, 8);
            temp_r3_7 = (u32) ((temp_r7_3 + 3) - temp_r30) >> 2U;
            phi_r4_8 = temp_r30;
            phi_r5_3 = temp_r5_4;
            phi_r4_9 = temp_r30;
            phi_r5_4 = temp_r5_4;
            phi_r7_2 = temp_r7_3;
            phi_r7_3 = temp_r7_3;
            phi_r3_6 = temp_r3_7;
            if (temp_r30 < temp_r7_3) {
                temp_r0_7 = temp_r3_7 >> 3U;
                phi_ctr_8 = temp_r0_7;
                if (temp_r0_7 != 0) {
                    do {
                        M2C_FIELD(phi_r5_3, s32 *, 0) = M2C_FIELD(phi_r4_8, s32 *, 0);
                        M2C_FIELD(phi_r5_3, s32 *, 4) = (s32) M2C_FIELD(phi_r4_8, s32 *, 4);
                        M2C_FIELD(phi_r5_3, s32 *, 8) = (s32) M2C_FIELD(phi_r4_8, s32 *, 8);
                        M2C_FIELD(phi_r5_3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r4_8, s32 *, 0xC);
                        M2C_FIELD(phi_r5_3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r4_8, s32 *, 0x10);
                        M2C_FIELD(phi_r5_3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r4_8, s32 *, 0x14);
                        M2C_FIELD(phi_r5_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r4_8, s32 *, 0x18);
                        temp_r4_10 = phi_r4_8 + 0x20;
                        M2C_FIELD(phi_r5_3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4_8, s32 *, 0x1C);
                        temp_r5_5 = phi_r5_3 + 0x20;
                        temp_ctr_8 = phi_ctr_8 - 1;
                        phi_r4_8 = temp_r4_10;
                        phi_r5_3 = temp_r5_5;
                        phi_ctr_8 = temp_ctr_8;
                        phi_r4_9 = temp_r4_10;
                        phi_r5_4 = temp_r5_5;
                    } while (temp_ctr_8 != 0);
                    temp_r3_8 = temp_r3_7 & 7;
                    phi_r3_6 = temp_r3_8;
                    if (temp_r3_8 != 0) {
                        goto block_83;
                    }
                } else {
block_83:
                    phi_ctr_9 = phi_r3_6;
                    do {
                        *phi_r5_4 = *phi_r4_9;
                        temp_ctr_9 = phi_ctr_9 - 1;
                        phi_r4_9 += 4;
                        phi_r5_4 += 4;
                        phi_ctr_9 = temp_ctr_9;
                    } while (temp_ctr_9 != 0);
                }
            }
            temp_r4_11 = temp_r30 + (M2C_FIELD(arg0, u32 *, 4) * 4);
            temp_r5_6 = M2C_FIELD(arg0, s32 **, 8) + (temp_r6_3 + (arg2 * 4));
            temp_r3_9 = (u32) ((temp_r4_11 + 3) - temp_r7_3) >> 2U;
            phi_r5_5 = temp_r5_6;
            phi_r5_6 = temp_r5_6;
            phi_r3_7 = temp_r3_9;
            if (temp_r7_3 < temp_r4_11) {
                temp_r0_8 = temp_r3_9 >> 3U;
                phi_ctr_10 = temp_r0_8;
                if (temp_r0_8 != 0) {
                    do {
                        M2C_FIELD(phi_r5_5, s32 *, 0) = M2C_FIELD(phi_r7_2, s32 *, 0);
                        M2C_FIELD(phi_r5_5, s32 *, 4) = (s32) M2C_FIELD(phi_r7_2, s32 *, 4);
                        M2C_FIELD(phi_r5_5, s32 *, 8) = (s32) M2C_FIELD(phi_r7_2, s32 *, 8);
                        M2C_FIELD(phi_r5_5, s32 *, 0xC) = (s32) M2C_FIELD(phi_r7_2, s32 *, 0xC);
                        M2C_FIELD(phi_r5_5, s32 *, 0x10) = (s32) M2C_FIELD(phi_r7_2, s32 *, 0x10);
                        M2C_FIELD(phi_r5_5, s32 *, 0x14) = (s32) M2C_FIELD(phi_r7_2, s32 *, 0x14);
                        M2C_FIELD(phi_r5_5, s32 *, 0x18) = (s32) M2C_FIELD(phi_r7_2, s32 *, 0x18);
                        temp_r7_4 = phi_r7_2 + 0x20;
                        M2C_FIELD(phi_r5_5, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r7_2, s32 *, 0x1C);
                        temp_r5_7 = phi_r5_5 + 0x20;
                        temp_ctr_10 = phi_ctr_10 - 1;
                        phi_r7_2 = temp_r7_4;
                        phi_r5_5 = temp_r5_7;
                        phi_ctr_10 = temp_ctr_10;
                        phi_r7_3 = temp_r7_4;
                        phi_r5_6 = temp_r5_7;
                    } while (temp_ctr_10 != 0);
                    temp_r3_10 = temp_r3_9 & 7;
                    phi_r3_7 = temp_r3_10;
                    if (temp_r3_10 != 0) {
                        goto block_89;
                    }
                } else {
block_89:
                    phi_ctr_11 = phi_r3_7;
                    do {
                        *phi_r5_6 = *phi_r7_3;
                        temp_ctr_11 = phi_ctr_11 - 1;
                        phi_r7_3 += 4;
                        phi_r5_6 += 4;
                        phi_ctr_11 = temp_ctr_11;
                    } while (temp_ctr_11 != 0);
                }
            }
            if (temp_r30 != NULL) {
                temp_r3_11 = temp_r30 - 0x10;
                if (temp_r3_11 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_11, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((temp_r30 < (u32) lbl_8_bss_10) || (temp_r30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_12 = M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                    if (temp_r4_12 != NULL) {
                        *temp_r4_12 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                    }
                    temp_r4_13 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                    if (temp_r4_13 != NULL) {
                        M2C_FIELD(temp_r4_13, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_11) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                    }
                    temp_r7_5 = M2C_FIELD(temp_r3_11, u32 *, 8);
                    phi_r6_4 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                        phi_r6_4 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_11 + phi_r6_4)) {
                        lbl_8_bss_18 = temp_r3_11;
                        lbl_8_bss_1C += phi_r6_4;
                    } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_11;
                        }
                        M2C_FIELD(temp_r3_11, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_11;
                    } else {
                        M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_5 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_11, u32 *, 8) * 4)) = temp_r3_11;
                    }
                }
            }
        }
        M2C_FIELD(arg0, u32 *, 4) = temp_r29;
        M2C_FIELD(arg0, u32 *, 0) = phi_r28;
    }
}