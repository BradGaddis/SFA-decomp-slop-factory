#include "types.h"

extern M2C_UNK fn_8_3B174();           /* extern */
extern f32 fn_8_7634();                     /* extern */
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

void fn_8_30738(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 *sp18;
    void **sp14;
    s32 *sp10;
    void **spC;
    void *sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 *temp_r4_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void **temp_r4;
    void **temp_r4_4;
    void **temp_r4_6;
    void **temp_r4_8;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4_2;
    void *temp_r4_5;
    void *temp_r4_7;
    void *temp_r4_9;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;
    s32 phi_r6_3;
    s32 phi_r6_4;

    temp_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void ***, s32), 0x38)(&spC, arg3);
    sp18 = sp10;
    sp14 = spC;
    phi_f1 = temp_f1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (sp10 != NULL) {
        *sp10 += 1;
    }
    if (sp10 != NULL) {
        temp_r0 = *sp10 - 1;
        *sp10 = temp_r0;
        if (temp_r0 == 0) {
            if (sp10 != NULL) {
                temp_r3 = sp10 - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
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
            if (spC != NULL) {
                phi_f1 = M2C_FIELD(*spC, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp10 = NULL;
        spC = NULL;
    }
    if (sp14 != NULL) {
        M2C_FIELD(arg0, void ***, 0) = sp14;
        M2C_FIELD(arg0, s32 **, 4) = sp18;
        temp_r4_3 = M2C_FIELD(arg0, s32 **, 4);
        if (temp_r4_3 != NULL) {
            *temp_r4_3 += 1;
        }
        if (sp18 != NULL) {
            temp_r0_2 = *sp18 - 1;
            *sp18 = temp_r0_2;
            if (temp_r0_2 == 0) {
                if (sp18 != NULL) {
                    temp_r3_2 = sp18 - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp18 < (u32) lbl_8_bss_10) || (sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_2, void ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_2, void **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6_2)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += phi_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                        }
                    }
                }
                if (sp14 != NULL) {
                    M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp18 = NULL;
            sp14 = NULL;
        }
    } else {
        fn_8_3B174(&sp8, arg1 + 0x18, arg3);
        if ((sp8 != (void *) (arg1 + 0x1C)) && ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) != 2)) {
            M2C_FIELD(arg1, s32 *, 0x2C) = arg2;
            M2C_FIELD(arg1, s32 *, 0x30) = 0;
            temp_f1_2 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void *, void *, M2C_UNK, void *), 0xB0)(arg0, arg1, 0, M2C_FIELD(sp8, void **, 0x1C));
            if (sp18 != NULL) {
                temp_r0_3 = *sp18 - 1;
                *sp18 = temp_r0_3;
                if (temp_r0_3 == 0) {
                    if (sp18 != NULL) {
                        temp_r3_3 = sp18 - 0x10;
                        if ((s32) temp_r3_3 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((sp18 < (u32) lbl_8_bss_10) || (sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_6 = M2C_FIELD(temp_r3_3, void ***, 4);
                            if (temp_r4_6 != NULL) {
                                *temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
                            }
                            temp_r4_7 = M2C_FIELD(temp_r3_3, void **, 0);
                            if (temp_r4_7 != NULL) {
                                M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_3) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
                            }
                            temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
                            phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6_3)) {
                                lbl_8_bss_18 = temp_r3_3;
                                lbl_8_bss_1C += phi_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                                }
                                M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                                M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_3;
                            } else {
                                M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
                            }
                        }
                    }
                    if (sp14 != NULL) {
                        M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp18 = NULL;
                sp14 = NULL;
            }
        } else {
            temp_f1_3 = fn_8_7634(arg0, 0);
            if (sp18 != NULL) {
                temp_r0_4 = *sp18 - 1;
                *sp18 = temp_r0_4;
                if (temp_r0_4 == 0) {
                    if (sp18 != NULL) {
                        temp_r3_4 = sp18 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((sp18 < (u32) lbl_8_bss_10) || (sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
                            temp_r7_4 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            phi_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                phi_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_4)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += phi_r6_4;
                            } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, void ***, 4) = NULL;
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                            }
                        }
                    }
                    if (sp14 != NULL) {
                        M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp18 = NULL;
                sp14 = NULL;
            }
        }
    }
}