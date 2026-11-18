#include "types.h"
extern u32 sp8;

f32 fn_8_10734(void *, void ***);                   /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
M2C_UNK fn_8_40460(void *, s32, void *, u8, M2C_UNK *, M2C_UNK, void *); /* extern */
f32 fn_8_4131C(M2C_UNK *, void *, s32 *, void ***); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
M2C_UNK fn_8_7634(void ***, void *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1CA4;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_FDD0(u8 *arg0) {
    M2C_UNK *sp40;
    void **sp3C;
    M2C_UNK *sp38;
    void **sp34;
    M2C_UNK *sp30;
    void **sp2C;
    M2C_UNK *sp28;
    void **sp24;
    void *sp20;
    M2C_UNK sp1C;
    M2C_UNK *temp_r0_3;
    M2C_UNK sp14;
    s32 sp10;
    M2C_UNK spC;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    void *sp18;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r28;
    s32 var_r30;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void *temp_r3;
    u8 *temp_r3_2;
    void *temp_r3_3;
    void *temp_r5;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp40 = temp_r4;
    sp3C = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp20 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp1C, arg0 + 0x134, &sp20);
    temp_r28 = M2C_FIELD(*sp3C, s32 (**)(void **), 0x60)(sp3C);
    temp_r3_2 = fn_8_4AB4(0x24);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        temp_r5 = temp_r3_2 + 0xC;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_11E4;
        M2C_FIELD(temp_r3_2, s32 *, 8) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, u8 *, 0x10) = sp8;
        M2C_FIELD(temp_r3_2, void **, 0x14) = temp_r5;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1CA4;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
        fn_8_40460(temp_r3_2 + 0x18, temp_r28, temp_r5, sp8, &lbl_8_data_11E4, 0, temp_r3_2);
    }
    var_r30 = 0;
loop_66:
    if (var_r30 < temp_r28) {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x138);
        temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC);
        sp38 = temp_r4_2;
        sp34 = M2C_FIELD(temp_r3_3, void ***, 8);
        if (temp_r4_2 != NULL) {
            *temp_r4_2 += 1;
        }
        sp18 = M2C_FIELD(arg0, void **, 0x138);
        fn_8_39790(&sp14, arg0 + 0x134, &sp18);
        sp30 = sp38;
        sp2C = sp34;
        if (sp38 != NULL) {
            *sp38 += 1;
        }
        /* add `extern f32 fn_8_10734(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f1 = fn_8_10734(temp_r3_2, &sp2C);
        if (sp30 != NULL) {
            temp_r0 = (int *)(*sp30 - 1);
            *sp30 = (int)(temp_r0);
            if (temp_r0 == NULL) {
                if (sp30 != NULL) {
                    temp_r3_4 = sp30 - 0x10;
                    if ((s32) temp_r3_4 & 0xF) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                    } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                    } else if (((unsigned int) (u32) sp30 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                    } else {
                        temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                        if (temp_r4_3 != NULL) {
                            *temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                        }
                        temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                        if (temp_r4_4 != NULL) {
                            M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                        }
                        temp_r7 = M2C_FIELD(temp_r3_4, u32 *, 8);
                        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                            lbl_8_bss_18 = temp_r3_4;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                            }
                            M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_4;
                        } else {
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                        }
                    }
                }
                if (sp2C != NULL) {
                    var_f1 = M2C_FIELD(*sp2C, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            sp30 = NULL;
            sp2C = NULL;
        }
        if (sp38 != NULL) {
            temp_r0_2 = (int *) (*sp38 - 1);
            *sp38 = (int) temp_r0_2;
            if (temp_r0_2 == NULL) {
                if (sp38 != NULL) {
                    temp_r3_5 = sp38 - 0x10;
                    if ((s32) temp_r3_5 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                    } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                    } else if (((unsigned int) (u32) sp38 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                    } else {
                        temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        if (temp_r4_5 != NULL) {
                            *temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        if (temp_r4_6 != NULL) {
                            M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6_2)) {
                            lbl_8_bss_18 = temp_r3_5;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                            }
                            M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_5;
                        } else {
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0));
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                        }
                    }
                }
                if (sp34 != NULL) {
                    M2C_FIELD(*sp34, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp38 = NULL;
            sp34 = NULL;
        }
        var_r30 += 1;
        goto loop_66;
    }
    fn_8_7634(&sp24, temp_r3_2);
    sp10 = (int) (arg0 + 0x138);
    var_f1_2 = fn_8_4131C(&spC, arg0 + 0x134, &sp10, &sp24);
    if (sp28 != NULL) {
        temp_r0_3 = (int *) (*sp28 - 1);
        *sp28 = (int) temp_r0_3;
        if (temp_r0_3 == NULL) {
            if (sp28 != NULL) {
                temp_r3_6 = sp28 - 0x10;
                if ((s32) temp_r3_6 & 0xF) {
                    var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2));
                } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                    var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2));
                } else if (((unsigned int) (u32) sp28 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2));
                } else {
                    temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                    if (temp_r4_7 != NULL) {
                        *temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    }
                    temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    if (temp_r4_8 != NULL) {
                        M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_6, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_6;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                        }
                        M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_6;
                    } else {
                        M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char) (temp_r3_6);
                    }
                }
            }
            if (sp24 != NULL) {
                var_f1_2 = M2C_FIELD(*sp24, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp28 = NULL;
        sp24 = NULL;
    }
    if (sp40 != NULL) {
        temp_r0_4 = (int *) (*sp40 - 1);
        *sp40 = (int) temp_r0_4;
        if (temp_r0_4 == NULL) {
            if (sp40 != NULL) {
                temp_r3_7 = sp40 - 0x10;
                if ((s32) temp_r3_7 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2);
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2);
                } else if (((unsigned int) (u32) sp40 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp40 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2);
                } else {
                    temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    if (temp_r4_9 != NULL) {
                        *temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r4_10 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    if (temp_r4_10 != NULL) {
                        M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r7_4 = M2C_FIELD(temp_r3_7, u32 *, 8);
                    var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_4)) {
                        lbl_8_bss_18 = temp_r3_7;
                        lbl_8_bss_1C += var_r6_4;
                    } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                        }
                        M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_7;
                    } else {
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_4 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char) (temp_r3_7);
                    }
                }
            }
            if (sp3C != NULL) {
                M2C_FIELD(*sp3C, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp40 = NULL;
        sp3C = NULL;
    }
}
