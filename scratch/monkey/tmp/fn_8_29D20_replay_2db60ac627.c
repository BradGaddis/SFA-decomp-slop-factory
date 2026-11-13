#include "types.h"

extern M2C_UNK fn_8_2A9F4();                         /* extern */
extern f32 fn_8_7634();                   /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_29D20(u8 *arg0) {
    s32 *sp1C;
    void **sp18;
    s32 *sp14;
    void **sp10;
    s32 *spC;
    void **sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 *temp_r4;
    s32 *temp_r4_10;
    s32 *temp_r4_13;
    s32 *temp_r4_16;
    s32 *temp_r4_4;
    s32 *temp_r4_7;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 *temp_r5_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r30;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    void **temp_r3_2;
    void **temp_r3_5;
    void **temp_r3_8;
    void **temp_r4_11;
    void **temp_r4_14;
    void **temp_r4_17;
    void **temp_r4_2;
    void **temp_r4_5;
    void **temp_r4_8;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_9;
    void *temp_r4_12;
    void *temp_r4_15;
    void *temp_r4_18;
    void *temp_r4_3;
    void *temp_r4_6;
    void *temp_r4_9;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;
    u8 *phi_r31;
    s32 phi_r6_3;
    f32 phi_f1_2;
    s32 phi_r6_4;
    s32 phi_r30;
    s32 phi_r6_5;
    f32 phi_f1_3;
    s32 phi_r6_6;

    temp_f1 = fn_8_7634(&sp18, 0);
    phi_f1 = temp_f1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw7;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw9;
    if ((u32) (arg0 + 0xFC) != &sp18) {
        temp_r4 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == 0) {
                temp_r5 = M2C_FIELD(arg0, s32 **, 0x100);
                if (temp_r5 != NULL) {
                    temp_r3 = temp_r5 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        temp_r4_2 = M2C_FIELD(temp_r3, void ***, 4);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                        phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3 + phi_r6)) {
                            lbl_8_bss_18 = temp_r3;
                            lbl_8_bss_1C += phi_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
                            }
                            M2C_FIELD(temp_r3, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                        }
                    }
                }
                temp_r3_2 = M2C_FIELD(arg0, void ***, 0xFC);
                if (temp_r3_2 != NULL) {
                    phi_f1 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x100) = NULL;
            M2C_FIELD(arg0, void ***, 0xFC) = NULL;
        }
        M2C_FIELD(arg0, void ***, 0xFC) = sp18;
        M2C_FIELD(arg0, s32 **, 0x100) = sp1C;
        temp_r4_4 = M2C_FIELD(arg0, s32 **, 0x100);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    if (sp1C != NULL) {
        temp_r0_2 = *sp1C - 1;
        *sp1C = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (sp1C != NULL) {
                temp_r3_3 = sp1C - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp1C < (u32) lbl_8_bss_10) || (sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6_2)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
                    }
                }
            }
            if (sp18 != NULL) {
                M2C_FIELD(*sp18, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp1C = NULL;
        sp18 = NULL;
    }
    fn_8_2A9F4(arg0 + 0x134);
    phi_r31 = arg0;
    phi_r30 = 0;
    do {
        temp_f1_2 = fn_8_7634(&sp10, 0);
        phi_f1_2 = temp_f1_2;
        if ((u32) (phi_r31 + 0x114) != &sp10) {
            temp_r4_7 = M2C_FIELD(phi_r31, s32 **, 0x118);
            if (temp_r4_7 != NULL) {
                temp_r0_3 = *temp_r4_7 - 1;
                *temp_r4_7 = temp_r0_3;
                if (temp_r0_3 == 0) {
                    temp_r5_2 = M2C_FIELD(phi_r31, s32 **, 0x118);
                    if (temp_r5_2 != NULL) {
                        temp_r3_4 = temp_r5_2 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
                        } else if ((temp_r5_2 < (u32) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            phi_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                        } else {
                            temp_r4_8 = M2C_FIELD(temp_r3_4, void ***, 4);
                            if (temp_r4_8 != NULL) {
                                *temp_r4_8 = M2C_FIELD(temp_r3_4, void **, 0);
                            }
                            temp_r4_9 = M2C_FIELD(temp_r3_4, void **, 0);
                            if (temp_r4_9 != NULL) {
                                M2C_FIELD(temp_r4_9, void ***, 4) = (void **) M2C_FIELD(temp_r3_4, void ***, 4);
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_4, void **, 0);
                            }
                            temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_3)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += phi_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                            }
                        }
                    }
                    temp_r3_5 = M2C_FIELD(phi_r31, void ***, 0x114);
                    if (temp_r3_5 != NULL) {
                        phi_f1_2 = M2C_FIELD(*temp_r3_5, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(phi_r31, s32 **, 0x118) = NULL;
                M2C_FIELD(phi_r31, void ***, 0x114) = NULL;
            }
            M2C_FIELD(phi_r31, void ***, 0x114) = sp10;
            M2C_FIELD(phi_r31, s32 **, 0x118) = sp14;
            temp_r4_10 = M2C_FIELD(phi_r31, s32 **, 0x118);
            if (temp_r4_10 != NULL) {
                *temp_r4_10 += 1;
            }
        }
        if (sp14 != NULL) {
            temp_r0_4 = *sp14 - 1;
            *sp14 = temp_r0_4;
            if (temp_r0_4 == 0) {
                if (sp14 != NULL) {
                    temp_r3_6 = sp14 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp14 < (u32) lbl_8_bss_10) || (sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_11 = M2C_FIELD(temp_r3_6, void ***, 4);
                        if (temp_r4_11 != NULL) {
                            *temp_r4_11 = M2C_FIELD(temp_r3_6, void **, 0);
                        }
                        temp_r4_12 = M2C_FIELD(temp_r3_6, void **, 0);
                        if (temp_r4_12 != NULL) {
                            M2C_FIELD(temp_r4_12, void ***, 4) = (void **) M2C_FIELD(temp_r3_6, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_6, void **, 0);
                        }
                        temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                        phi_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            phi_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_6 + phi_r6_4)) {
                            lbl_8_bss_18 = temp_r3_6;
                            lbl_8_bss_1C += phi_r6_4;
                        } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_6;
                            }
                            M2C_FIELD(temp_r3_6, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3_6, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_6;
                        } else {
                            M2C_FIELD(temp_r3_6, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
                        }
                    }
                }
                if (sp10 != NULL) {
                    M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp14 = NULL;
            sp10 = NULL;
        }
        temp_r30 = phi_r30 + 1;
        phi_r31 += 8;
        phi_r30 = temp_r30;
    } while (temp_r30 < 4);
    fn_8_2A9F4(arg0 + 0x144);
    temp_f1_3 = fn_8_7634(&sp8, 0);
    phi_f1_3 = temp_f1_3;
    if ((void *) (arg0 + 0x10C) != &sp8) {
        temp_r4_13 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4_13 != NULL) {
            temp_r0_5 = *temp_r4_13 - 1;
            *temp_r4_13 = temp_r0_5;
            if (temp_r0_5 == 0) {
                temp_r5_3 = M2C_FIELD(arg0, s32 **, 0x110);
                if (temp_r5_3 != NULL) {
                    temp_r3_7 = temp_r5_3 - 0x10;
                    if ((s32) temp_r3_7 & 0xF) {
                        __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_3 = (*( f32 *)(void *)&__m2c_bw7);
                    } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                        __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_3 = (*( f32 *)(void *)&__m2c_bw8);
                    } else if ((temp_r5_3 < (u32) lbl_8_bss_10) || (temp_r5_3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw9 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        phi_f1_3 = (*( f32 *)(void *)&__m2c_bw9);
                    } else {
                        temp_r4_14 = M2C_FIELD(temp_r3_7, void ***, 4);
                        if (temp_r4_14 != NULL) {
                            *temp_r4_14 = M2C_FIELD(temp_r3_7, void **, 0);
                        }
                        temp_r4_15 = M2C_FIELD(temp_r3_7, void **, 0);
                        if (temp_r4_15 != NULL) {
                            M2C_FIELD(temp_r4_15, void ***, 4) = (void **) M2C_FIELD(temp_r3_7, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_7) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_7, void **, 0);
                        }
                        temp_r7_5 = M2C_FIELD(temp_r3_7, u32 *, 8);
                        phi_r6_5 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            phi_r6_5 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_7 + phi_r6_5)) {
                            lbl_8_bss_18 = temp_r3_7;
                            lbl_8_bss_1C += phi_r6_5;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_7;
                            }
                            M2C_FIELD(temp_r3_7, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3_7, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_7;
                        } else {
                            M2C_FIELD(temp_r3_7, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_5 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
                        }
                    }
                }
                temp_r3_8 = M2C_FIELD(arg0, void ***, 0x10C);
                if (temp_r3_8 != NULL) {
                    phi_f1_3 = M2C_FIELD(*temp_r3_8, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(arg0, s32 **, 0x110) = NULL;
            M2C_FIELD(arg0, void ***, 0x10C) = NULL;
        }
        M2C_FIELD(arg0, void ***, 0x10C) = sp8;
        M2C_FIELD(arg0, s32 **, 0x110) = spC;
        temp_r4_16 = M2C_FIELD(arg0, s32 **, 0x110);
        if (temp_r4_16 != NULL) {
            *temp_r4_16 += 1;
        }
    }
    if (spC != NULL) {
        temp_r0_6 = *spC - 1;
        *spC = temp_r0_6;
        if (temp_r0_6 == 0) {
            if (spC != NULL) {
                temp_r3_9 = spC - 0x10;
                if ((s32) temp_r3_9 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_9, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((spC < (u32) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_17 = M2C_FIELD(temp_r3_9, void ***, 4);
                    if (temp_r4_17 != NULL) {
                        *temp_r4_17 = M2C_FIELD(temp_r3_9, void **, 0);
                    }
                    temp_r4_18 = M2C_FIELD(temp_r3_9, void **, 0);
                    if (temp_r4_18 != NULL) {
                        M2C_FIELD(temp_r4_18, void ***, 4) = (void **) M2C_FIELD(temp_r3_9, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_9) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_9, void **, 0);
                    }
                    temp_r7_6 = M2C_FIELD(temp_r3_9, u32 *, 8);
                    phi_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        phi_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_9 + phi_r6_6)) {
                        lbl_8_bss_18 = temp_r3_9;
                        lbl_8_bss_1C += phi_r6_6;
                    } else if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_9;
                        }
                        M2C_FIELD(temp_r3_9, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_9, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_9;
                    } else {
                        M2C_FIELD(temp_r3_9, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_6 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_9, u32 *, 8) * 4)) = temp_r3_9;
                    }
                }
            }
            if (sp8 != NULL) {
                M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        spC = NULL;
        sp8 = NULL;
    }
}