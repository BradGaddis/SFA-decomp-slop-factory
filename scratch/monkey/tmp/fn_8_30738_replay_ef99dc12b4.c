#include "types.h"

M2C_UNK fn_8_3B174(void **, void *, s32);           /* extern */
f32 fn_8_7634(void *, M2C_UNK);                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_30738(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    M2C_UNK *sp18;
    void **sp14;
    M2C_UNK *sp10;
    void **spC;
    void *sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;

    var_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void ***, s32), 0x38)(&spC, arg3);
    sp18 = sp10;
    sp14 = spC;
    if (sp10 != NULL) {
        *sp10 += 1;
    }
    if (sp10 != NULL) {
        temp_r0 = (int *) (*sp10 - 1);
        *sp10 = (int) temp_r0;
        if (temp_r0 == NULL) {
            if (sp10 != NULL) {
                temp_r3 = sp10 - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                } else if (((unsigned int) (u32) sp10 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                } else {
                    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3 + var_r6)) {
                        lbl_8_bss_18 = temp_r3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                        }
                        M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3;
                    } else {
                        M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
                    }
                }
            }
            if (spC != NULL) {
                var_f1 = M2C_FIELD(*spC, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp10 = NULL;
        spC = NULL;
    }
    if (sp14 != NULL) {
        M2C_FIELD(arg0, void ***, 0) = sp14;
        M2C_FIELD(arg0, M2C_UNK **, 4) = sp18;
        temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 4);
        if (temp_r4_3 != NULL) {
            *temp_r4_3 += 1;
        }
        if (sp18 != NULL) {
            temp_r0_2 = (int *) (*sp18 - 1);
            *sp18 = (int) temp_r0_2;
            if (temp_r0_2 == NULL) {
                if (sp18 != NULL) {
                    temp_r3_2 = sp18 - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                    } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6_2)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0));
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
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
            temp_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void *, void *, M2C_UNK, void *), 0xB0)(arg0, arg1, 0, M2C_FIELD(sp8, void **, 0x1C));
            if (sp18 != NULL) {
                temp_r0_3 = (int *) (*sp18 - 1);
                *sp18 = (int) temp_r0_3;
                if (temp_r0_3 == NULL) {
                    if (sp18 != NULL) {
                        temp_r3_3 = sp18 - 0x10;
                        if ((s32) temp_r3_3 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
                        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
                        } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
                        } else {
                            temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                            if (temp_r4_6 != NULL) {
                                *temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                            }
                            temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                            if (temp_r4_7 != NULL) {
                                M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                            }
                            temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
                            var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6_3)) {
                                lbl_8_bss_18 = temp_r3_3;
                                lbl_8_bss_1C += var_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                                }
                                M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_3;
                            } else {
                                M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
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
            temp_f1_2 = fn_8_7634(arg0, 0);
            if (sp18 != NULL) {
                temp_r0_4 = (int *) (*sp18 - 1);
                *sp18 = (int) temp_r0_4;
                if (temp_r0_4 == NULL) {
                    if (sp18 != NULL) {
                        temp_r3_4 = sp18 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
                        } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
                        } else {
                            temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            if (temp_r4_8 != NULL) {
                                *temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r4_9 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            if (temp_r4_9 != NULL) {
                                M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                            }
                            temp_r7_4 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6_4)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += var_r6_4;
                            } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_4 * 4)));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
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
