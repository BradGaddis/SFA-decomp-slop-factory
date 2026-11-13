#include "types.h"

extern f32 fn_8_49C7C();                              /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern s32 *lbl_8_bss_18;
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

void fn_8_3F7E0(void *arg0, u8 *arg1, u32 arg2, u8 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *sp10;
    u32 spC;
    u32 sp8;
    M2C_UNK **temp_r4_10;
    M2C_UNK **temp_r4_14;
    M2C_UNK **temp_r4_18;
    M2C_UNK **temp_r4_6;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_11;
    M2C_UNK *temp_r4_13;
    M2C_UNK *temp_r4_15;
    M2C_UNK *temp_r4_19;
    M2C_UNK *temp_r4_7;
    f32 temp_f1;
    s32 *temp_r4_12;
    s32 *temp_r4_2;
    s32 *temp_r4_3;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r4_8;
    s32 *temp_r4_9;
    s32 *temp_r5_4;
    s32 *temp_r5_5;
    s32 *temp_r6_5;
    s32 *temp_r7_6;
    s32 *temp_r7_7;
    s32 temp_cr0_eq;
    s32 temp_cr0_gt;
    s32 temp_ctr_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_7;
    s32 temp_r5_3;
    s32 temp_r5_6;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7_4;
    s32 temp_r7_5;
    u32 temp_ctr;
    u32 temp_ctr_3;
    u32 temp_ctr_4;
    u32 temp_ctr_5;
    u32 temp_ctr_6;
    u32 temp_ctr_7;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r26;
    u32 temp_r30;
    u32 temp_r3_10;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_6;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6_3;
    u32 temp_r6_4;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_8;
    u32 temp_r8;
    void **temp_r3_3;
    void **temp_r3_5;
    u8 *temp_r27;
    void *temp_r27_2;
    void *temp_r28;
    void *temp_r3_11;
    void *temp_r3_8;
    void *temp_r3_9;
    u8 *temp_r4_16;
    void *temp_r4_17;
    void *temp_r5_2;
    void *temp_r7;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    u8 *phi_r5;
    s32 phi_ctr_2;
    u8 *phi_r5_2;
    u8 *phi_r6_2;
    u32 phi_ctr_3;
    u8 *phi_r8;
    u8 *phi_r7;
    u32 phi_ctr_4;
    u8 *phi_r28;
    u8 *phi_r27;
    s32 phi_r6_3;
    u32 phi_r30;
    u8 *phi_r28_2;
    void *phi_r31;
    s32 phi_r6_4;
    u32 phi_r27_2;
    s32 phi_r3_2;
    s32 phi_r7_2;
    M2C_UNK *phi_r8_2;
    M2C_UNK *phi_r4;
    void *phi_r6_5;
    u8 *phi_r3_3;
    u8 *phi_r4_2;
    u32 phi_ctr_5;
    u8 *phi_r3_4;
    u32 phi_ctr_6;
    void *phi_r4_3;
    u8 *phi_r3_5;
    u8 *phi_r4_4;
    u32 phi_ctr_7;
    s32 phi_r6_6;
    M2C_UNK **phi_r7_3;
    s32 phi_r6_7;
    s32 phi_r8_3;
    s32 phi_r5_3;
    u32 phi_r30_2;
    u32 phi_r0;

    phi_r30 = arg2;
    phi_r31 = arg3;
    phi_r30_2 = arg2;
    if (arg2 != 0) {
        phi_ctr = lbl_8_bss_34;
        phi_r6 = 0;
        phi_r7_3 = lbl_8_bss_24;
        phi_r6_7 = 0;
        phi_r8_3 = lbl_8_bss_30;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                phi_r3 = *phi_r7_3;
                phi_r5_3 = 0;
loop_4:
                if (phi_r3 != NULL) {
                    phi_r3 = *phi_r3;
                    phi_r5_3 += 1;
                    goto loop_4;
                }
                temp_r6 = phi_r6_7 + (((1 << (phi_r8_3 + 1)) + 0x10) * phi_r5_3);
                temp_ctr = phi_ctr - 1;
                phi_ctr = temp_ctr;
                phi_r6 = temp_r6;
                phi_r7_3 += 4;
                phi_r6_7 = temp_r6;
                phi_r8_3 += 1;
            } while (temp_ctr != 0U);
        }
        temp_r26 = phi_r6 + lbl_8_bss_1C;
        if ((arg2 > temp_r26) || ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r26 - arg2))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r5 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = temp_r5 + arg2;
        if (temp_r4 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
            temp_r27 = M2C_FIELD(arg0, void **, 8) + (temp_r5 * 8);
            temp_r6_2 = (s32) (temp_r27 - arg1) / 8;
            temp_cr0_gt = arg2 > (u32) temp_r6_2;
            phi_r27 = temp_r27;
            if (temp_cr0_gt != 0) {
                phi_r5 = temp_r27;
                phi_ctr_2 = arg2 - temp_r6_2;
                phi_r5_2 = temp_r27;
                if (temp_cr0_gt != 0) {
                    do {
                        if (phi_r5 != NULL) {
                            M2C_FIELD(phi_r5, s32 *, 0) = (s32) M2C_FIELD(arg3, s32 *, 0);
                            M2C_FIELD(phi_r5, s32 **, 4) = (s32 *) M2C_FIELD(arg3, s32 **, 4);
                            temp_r4_2 = M2C_FIELD(phi_r5, s32 **, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 += 1;
                            }
                        }
                        temp_r5_2 = phi_r5 + 8;
                        temp_r30 = phi_r30_2 - 1;
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r5 = temp_r5_2;
                        phi_ctr_2 = temp_ctr_2;
                        phi_r5_2 = temp_r5_2;
                        phi_r30 = temp_r30;
                        phi_r30_2 = temp_r30;
                    } while (temp_ctr_2 != 0);
                }
                phi_r6_2 = arg1;
                phi_ctr_3 = (u32) ((temp_r27 + 7) - arg1) >> 3U;
                if (arg1 < temp_r27) {
                    do {
                        if (phi_r5_2 != NULL) {
                            M2C_FIELD(phi_r5_2, s32 *, 0) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0);
                            M2C_FIELD(phi_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(phi_r6_2, s32 **, 4);
                            temp_r4_3 = M2C_FIELD(phi_r5_2, s32 **, 4);
                            if (temp_r4_3 != NULL) {
                                *temp_r4_3 += 1;
                            }
                        }
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r5_2 += 8;
                        phi_r6_2 += 8;
                        phi_ctr_3 = temp_ctr_3;
                    } while (temp_ctr_3 != 0);
                }
            } else {
                temp_r5_3 = arg2 * 8;
                temp_r7 = temp_r27 - temp_r5_3;
                phi_r8 = temp_r27;
                phi_r7 = temp_r7;
                phi_ctr_4 = (u32) ((temp_r27 + 7) - temp_r7) >> 3U;
                if (temp_r7 < temp_r27) {
                    do {
                        if (phi_r8 != NULL) {
                            M2C_FIELD(phi_r8, s32 *, 0) = (s32) M2C_FIELD(phi_r7, s32 *, 0);
                            M2C_FIELD(phi_r8, s32 **, 4) = (s32 *) M2C_FIELD(phi_r7, s32 **, 4);
                            temp_r4_4 = M2C_FIELD(phi_r8, s32 **, 4);
                            if (temp_r4_4 != NULL) {
                                *temp_r4_4 += 1;
                            }
                        }
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r8 += 8;
                        phi_r7 += 8;
                        phi_ctr_4 = temp_ctr_4;
                    } while (temp_ctr_4 != 0);
                }
                temp_r3 = (temp_r6_2 - arg2) * 8;
                if (((u32) (temp_r27 - temp_r3) <= arg3) && (arg3 < temp_r27)) {
                    phi_r31 = arg3 + temp_r5_3;
                }
                phi_r28 = arg1 + temp_r3;
loop_62:
                if (phi_r28 > arg1) {
                    temp_r28 = phi_r28 - 8;
                    temp_r27_2 = phi_r27 - 8;
                    phi_r28 = temp_r28;
                    phi_r27 = temp_r27_2;
                    if (temp_r27_2 != temp_r28) {
                        temp_r4_5 = M2C_FIELD(temp_r27_2, s32 **, 4);
                        if (temp_r4_5 != NULL) {
                            temp_r0 = *temp_r4_5 - 1;
                            *temp_r4_5 = temp_r0;
                            if (temp_r0 == 0) {
                                temp_r5_4 = M2C_FIELD(temp_r27_2, s32 **, 4);
                                if (temp_r5_4 != NULL) {
                                    temp_r3_2 = temp_r5_4 - 0x10;
                                    if ((s32) temp_r3_2 & 0xF) {
                                        fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                                        fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else if ((temp_r5_4 < (u32) lbl_8_bss_10) || (temp_r5_4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                                        fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else {
                                        temp_r4_6 = M2C_FIELD(temp_r3_2, s32 ***, 4);
                                        if (temp_r4_6 != NULL) {
                                            *temp_r4_6 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                                        }
                                        temp_r4_7 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                                        if (temp_r4_7 != NULL) {
                                            M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                                        }
                                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                                        }
                                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                                        phi_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                            phi_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                                        }
                                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6_3)) {
                                            lbl_8_bss_18 = temp_r3_2;
                                            lbl_8_bss_1C += phi_r6_3;
                                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                                            }
                                            M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                                            lbl_8_bss_28 = temp_r3_2;
                                        } else {
                                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                                        }
                                    }
                                }
                                temp_r3_3 = M2C_FIELD(temp_r27_2, void ***, 0);
                                if (temp_r3_3 != NULL) {
                                    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(M2C_UNK), 8)(1);
                                }
                            }
                            M2C_FIELD(temp_r27_2, s32 **, 4) = NULL;
                            M2C_FIELD(temp_r27_2, void ***, 0) = NULL;
                        }
                        M2C_FIELD(temp_r27_2, void ***, 0) = (void **) M2C_FIELD(temp_r28, void ***, 0);
                        M2C_FIELD(temp_r27_2, s32 **, 4) = (s32 *) M2C_FIELD(temp_r28, s32 **, 4);
                        temp_r4_8 = M2C_FIELD(temp_r27_2, s32 **, 4);
                        if (temp_r4_8 != NULL) {
                            *temp_r4_8 += 1;
                        }
                    }
                    goto loop_62;
                }
            }
            phi_r28_2 = arg1;
loop_96:
            if (phi_r30 != 0) {
                if (phi_r28_2 != phi_r31) {
                    temp_r4_9 = M2C_FIELD(phi_r28_2, s32 **, 4);
                    if (temp_r4_9 != NULL) {
                        temp_r0_2 = *temp_r4_9 - 1;
                        *temp_r4_9 = temp_r0_2;
                        if (temp_r0_2 == 0) {
                            temp_r5_5 = M2C_FIELD(phi_r28_2, s32 **, 4);
                            if (temp_r5_5 != NULL) {
                                temp_r3_4 = temp_r5_5 - 0x10;
                                if ((s32) temp_r3_4 & 0xF) {
                                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else if ((temp_r5_5 < (u32) lbl_8_bss_10) || (temp_r5_5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else {
                                    temp_r4_10 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                                    if (temp_r4_10 != NULL) {
                                        *temp_r4_10 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                                    }
                                    temp_r4_11 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                                    if (temp_r4_11 != NULL) {
                                        M2C_FIELD(temp_r4_11, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                                    }
                                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                                    }
                                    temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                                    phi_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                        phi_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                                    }
                                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_4)) {
                                        lbl_8_bss_18 = temp_r3_4;
                                        lbl_8_bss_1C += phi_r6_4;
                                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                        }
                                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                                        lbl_8_bss_28 = temp_r3_4;
                                    } else {
                                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
                                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                                    }
                                }
                            }
                            temp_r3_5 = M2C_FIELD(phi_r28_2, void ***, 0);
                            if (temp_r3_5 != NULL) {
                                M2C_FIELD(*temp_r3_5, M2C_UNK (**)(M2C_UNK), 8)(1);
                            }
                        }
                        M2C_FIELD(phi_r28_2, s32 **, 4) = NULL;
                        M2C_FIELD(phi_r28_2, void ***, 0) = NULL;
                    }
                    M2C_FIELD(phi_r28_2, void ***, 0) = (void **) M2C_FIELD(phi_r31, void ***, 0);
                    M2C_FIELD(phi_r28_2, s32 **, 4) = (s32 *) M2C_FIELD(phi_r31, s32 **, 4);
                    temp_r4_12 = M2C_FIELD(phi_r28_2, s32 **, 4);
                    if (temp_r4_12 != NULL) {
                        *temp_r4_12 += 1;
                    }
                }
                phi_r30 -= 1;
                phi_r28_2 += 8;
                goto loop_96;
            }
            return;
        }
        sp8 = 0;
        spC = 0;
        sp10 = NULL;
        temp_r3_6 = M2C_FIELD(arg0, u32 *, 0);
        phi_r0 = 1U;
        if (temp_r3_6 != 0) {
            phi_r0 = temp_r3_6;
        }
        phi_r27_2 = phi_r0;
loop_104:
        if (temp_r4 > phi_r27_2) {
            if (phi_r27_2 < (u32) (temp_r26 >> 1U)) {
                phi_r27_2 *= 2;
            } else {
                phi_r27_2 = temp_r26;
            }
            goto loop_104;
        }
        temp_r5_6 = phi_r27_2 * 8;
        if (temp_r5_6 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            phi_r6_5 = NULL;
        } else {
            temp_r0_3 = (u32) (temp_r5_6 - 1) >> lbl_8_bss_30;
            if (temp_r0_3 == 0) {
                phi_r3_2 = 0;
            } else {
                temp_r3_7 = 0x1F - CLZ(temp_r0_3);
                phi_r3_2 = temp_r3_7;
                if (temp_r3_7 >= (s32) lbl_8_bss_34) {
                    phi_r3_2 = -1;
                }
            }
            if ((phi_r3_2 != -1) && (temp_r7_4 = phi_r3_2 * 4, temp_r4_13 = *(lbl_8_bss_24 + temp_r7_4), phi_r4 = temp_r4_13, ((temp_r4_13 == NULL) == 0))) {
                if ((temp_r4_13 < (u32) lbl_8_bss_10) || (temp_r4_13 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    phi_r6_5 = NULL;
                } else {
                    *(lbl_8_bss_24 + temp_r7_4) = *temp_r4_13;
                    goto block_137;
                }
            } else {
                phi_r7_2 = 1 << (lbl_8_bss_30 + (phi_r3_2 + 1));
                phi_r4 = lbl_8_bss_18;
                if (phi_r3_2 == -1) {
                    phi_r7_2 = (temp_r5_6 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_4 = phi_r7_2 + 0x10;
                if (temp_r0_4 > (u32) lbl_8_bss_1C) {
                    phi_r8_2 = lbl_8_bss_28;
loop_132:
                    if (phi_r8_2 != NULL) {
                        temp_r7_5 = M2C_FIELD(phi_r8_2, s32 *, 8);
                        temp_r6_3 = (((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_4;
                        if (temp_r6_3 == 0U) {
                            temp_r4_14 = M2C_FIELD(phi_r8_2, M2C_UNK ***, 4);
                            if (temp_r4_14 != NULL) {
                                *temp_r4_14 = M2C_FIELD(phi_r8_2, M2C_UNK **, 0);
                            }
                            temp_r4_15 = M2C_FIELD(phi_r8_2, M2C_UNK **, 0);
                            if (temp_r4_15 != NULL) {
                                M2C_FIELD(temp_r4_15, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == phi_r8_2) {
                                lbl_8_bss_28 = M2C_FIELD(phi_r8_2, M2C_UNK **, 0);
                            }
                            phi_r4 = phi_r8_2;
                        } else if (temp_r6_3 > 0x10U) {
                            M2C_FIELD(phi_r8_2, s32 *, 8) = (s32) (temp_r7_5 - temp_r0_4);
                            phi_r4 = phi_r8_2 + temp_r6_3;
                        } else {
                            phi_r8_2 = M2C_FIELD(phi_r8_2, M2C_UNK **, 0);
                            goto loop_132;
                        }
                    }
                    if (phi_r8_2 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        phi_r6_5 = NULL;
                    } else {
                        goto block_137;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_4;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_4;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_137:
                    if (phi_r3_2 == -1) {
                        M2C_FIELD(phi_r4, s32 *, 8) = temp_r5_6;
                    } else {
                        M2C_FIELD(phi_r4, s32 *, 8) = phi_r3_2;
                    }
                    M2C_FIELD(phi_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4;
                    }
                    M2C_FIELD(phi_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
                    lbl_8_bss_2C = phi_r4;
                    M2C_FIELD(phi_r4, s32 *, 0xC) = 0;
                    phi_r6_5 = phi_r4 + 0x10;
                }
            }
        }
        sp10 = phi_r6_5;
        sp8 = phi_r27_2;
        temp_r4_16 = M2C_FIELD(arg0, void **, 8);
        temp_r6_4 = temp_r4_16 + (M2C_FIELD(arg0, u32 *, 4) * 8);
        phi_r3_3 = phi_r6_5;
        phi_r4_2 = temp_r4_16;
        phi_ctr_5 = (u32) ((arg1 + 7) - temp_r4_16) >> 3U;
        phi_r3_4 = phi_r6_5;
        phi_r4_3 = temp_r4_16;
        phi_r3_5 = phi_r6_5;
        phi_r4_4 = temp_r4_16;
        if (temp_r4_16 < arg1) {
            do {
                if (phi_r3_3 != NULL) {
                    M2C_FIELD(phi_r3_3, s32 *, 0) = (s32) M2C_FIELD(phi_r4_2, s32 *, 0);
                    M2C_FIELD(phi_r3_3, s32 **, 4) = (s32 *) M2C_FIELD(phi_r4_2, s32 **, 4);
                    temp_r7_6 = M2C_FIELD(phi_r3_3, s32 **, 4);
                    if (temp_r7_6 != NULL) {
                        *temp_r7_6 += 1;
                    }
                }
                temp_r4_17 = phi_r4_2 + 8;
                temp_r3_8 = phi_r3_3 + 8;
                spC += 1;
                temp_ctr_5 = phi_ctr_5 - 1;
                phi_r3_3 = temp_r3_8;
                phi_r4_2 = temp_r4_17;
                phi_ctr_5 = temp_ctr_5;
                phi_r3_4 = temp_r3_8;
                phi_r4_3 = temp_r4_17;
                phi_r3_5 = temp_r3_8;
                phi_r4_4 = temp_r4_17;
            } while (temp_ctr_5 != 0);
        }
        phi_ctr_6 = arg2;
        if (arg2 != 0) {
            do {
                if (phi_r3_4 != NULL) {
                    M2C_FIELD(phi_r3_4, s32 *, 0) = (s32) M2C_FIELD(arg3, s32 *, 0);
                    M2C_FIELD(phi_r3_4, s32 **, 4) = (s32 *) M2C_FIELD(arg3, s32 **, 4);
                    temp_r7_7 = M2C_FIELD(phi_r3_4, s32 **, 4);
                    if (temp_r7_7 != NULL) {
                        *temp_r7_7 += 1;
                    }
                }
                temp_r3_9 = phi_r3_4 + 8;
                spC += 1;
                temp_ctr_6 = phi_ctr_6 - 1;
                phi_r3_4 = temp_r3_9;
                phi_ctr_6 = temp_ctr_6;
                phi_r3_5 = temp_r3_9;
            } while (temp_ctr_6 != 0);
        }
        phi_ctr_7 = (u32) ((temp_r6_4 + 7) - phi_r4_3) >> 3U;
        if (phi_r4_3 < temp_r6_4) {
            do {
                if (phi_r3_5 != NULL) {
                    M2C_FIELD(phi_r3_5, s32 *, 0) = (s32) M2C_FIELD(phi_r4_4, s32 *, 0);
                    M2C_FIELD(phi_r3_5, s32 **, 4) = (s32 *) M2C_FIELD(phi_r4_4, s32 **, 4);
                    temp_r6_5 = M2C_FIELD(phi_r3_5, s32 **, 4);
                    if (temp_r6_5 != NULL) {
                        *temp_r6_5 += 1;
                    }
                }
                spC += 1;
                temp_ctr_7 = phi_ctr_7 - 1;
                phi_r3_5 += 8;
                phi_r4_4 += 8;
                phi_ctr_7 = temp_ctr_7;
            } while (temp_ctr_7 != 0);
        }
        if (&sp8 != arg0) {
            temp_r3_10 = sp8;
            sp8 = M2C_FIELD(arg0, u32 *, 0);
            M2C_FIELD(arg0, u32 *, 0) = temp_r3_10;
            temp_r3_11 = sp10;
            sp10 = M2C_FIELD(arg0, void **, 8);
            M2C_FIELD(arg0, void **, 8) = temp_r3_11;
            temp_r3_12 = spC;
            spC = M2C_FIELD(arg0, u32 *, 4);
            M2C_FIELD(arg0, u32 *, 4) = temp_r3_12;
        }
        temp_f1 = fn_8_49C7C(&sp8);
        temp_cr0_eq = sp10 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3_13 = sp10 - 0x10;
            if (temp_r3_13 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((s32) M2C_FIELD(temp_r3_13, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            temp_r4_18 = M2C_FIELD(temp_r3_13, M2C_UNK ***, 4);
            if (temp_r4_18 != NULL) {
                *temp_r4_18 = M2C_FIELD(temp_r3_13, M2C_UNK **, 0);
            }
            temp_r4_19 = M2C_FIELD(temp_r3_13, M2C_UNK **, 0);
            if (temp_r4_19 != NULL) {
                M2C_FIELD(temp_r4_19, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_13, M2C_UNK ***, 4);
            }
            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_13) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_13, M2C_UNK **, 0);
            }
            temp_r7_8 = M2C_FIELD(temp_r3_13, u32 *, 8);
            phi_r6_6 = (1 << (temp_r7_8 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_8 >= (u32) lbl_8_bss_34) {
                phi_r6_6 = ((temp_r7_8 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((M2C_UNK *) lbl_8_bss_18 == (u32) (temp_r3_13 + phi_r6_6)) {
                lbl_8_bss_18 = (M2C_UNK *) temp_r3_13;
                lbl_8_bss_1C += phi_r6_6;
                return;
            }
            if (temp_r7_8 >= (u32) lbl_8_bss_34) {
                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_13;
                }
                M2C_FIELD(temp_r3_13, M2C_UNK ***, 4) = NULL;
                M2C_FIELD(temp_r3_13, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                lbl_8_bss_28 = (M2C_UNK *) temp_r3_13;
                return;
            }
            M2C_FIELD(temp_r3_13, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_8 * 4));
            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_13, u32 *, 8) * 4)) = temp_r3_13;
        }
    }
}