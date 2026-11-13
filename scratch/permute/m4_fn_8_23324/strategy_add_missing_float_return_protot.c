#include "types.h"

M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1BD8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_23324(u8 *arg0) {
    M2C_UNK sp48;
    M2C_UNK *sp44;
    void **sp40;
    M2C_UNK *sp3C;
    void **sp38;
    M2C_UNK *sp34;
    void **sp30;
    M2C_UNK *sp2C;
    void **sp28;
    M2C_UNK *sp24;
    void **sp20;
    void *sp1C;
    M2C_UNK sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 temp_f1;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    s8 var_r29;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    void ***var_r6_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp44 = temp_r4;
    sp40 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    sp3C = temp_r4_2;
    sp38 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp10, arg0 + 0x134, &sp14);
    M2C_FIELD(*sp40, M2C_UNK (**)(M2C_UNK *, void **, void *), 0x54)(&sp48, sp40, arg0);
    temp_f1 = M2C_FIELD(*sp38, f32 (**)(void ***, void **, M2C_UNK *), 0x38)(&sp28, sp38, &sp48);
    sp34 = sp2C;
    sp30 = sp28;
    if (sp2C != NULL) {
        *sp2C += 1;
    }
    if (sp2C != NULL) {
        temp_r0 = (int *) (*sp2C - 1);
        *sp2C = (int) temp_r0;
        if (temp_r0 == NULL) {
            if (sp2C != NULL) {
                temp_r3_3 = sp2C - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
                } else if (((unsigned int) (u32) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
                } else {
                    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    if (temp_r4_3 != NULL) {
                        *temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    if (temp_r4_4 != NULL) {
                        M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp28 != NULL) {
                M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp2C = NULL;
        sp28 = NULL;
    }
    var_r29 = 0;
    if (sp30 != NULL) {
        var_r6_2 = &sp30;
    } else {
        temp_r3_4 = fn_8_4AB4(8);
        if (temp_r3_4 != NULL) {
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
            M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1BD8;
        }
        fn_8_7634(&sp20, temp_r3_4);
        var_r29 = 1;
        var_r6_2 = &sp20;
    }
    spC = (int) (arg0 + 0x138);
    /* add `extern f32 fn_8_4131C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, var_r6_2);
    if ((var_r29 != 0) && (sp24 != NULL)) {
        temp_r0_2 = (int *) (*sp24 - 1);
        *sp24 = (int) temp_r0_2;
        if (temp_r0_2 == NULL) {
            if (sp24 != NULL) {
                temp_r3_5 = sp24 - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                } else if (((unsigned int) (u32) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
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
                    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_5;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                    }
                }
            }
            if (sp20 != NULL) {
                var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = NULL;
    }
    if (sp34 != NULL) {
        temp_r0_3 = (int *) (*sp34 - 1);
        *sp34 = (int) temp_r0_3;
        if (temp_r0_3 == NULL) {
            if (sp34 != NULL) {
                temp_r3_6 = sp34 - 0x10;
                if ((s32) temp_r3_6 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                } else if (((unsigned int) (u32) sp34 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp34 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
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
                    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_4)) {
                        lbl_8_bss_18 = temp_r3_6;
                        lbl_8_bss_1C += var_r6_4;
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
            if (sp30 != NULL) {
                var_f1 = M2C_FIELD(*sp30, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp34 = NULL;
        sp30 = NULL;
    }
    if (sp3C != NULL) {
        temp_r0_4 = (int *) (*sp3C - 1);
        *sp3C = (int) temp_r0_4;
        if (temp_r0_4 == NULL) {
            if (sp3C != NULL) {
                temp_r3_7 = sp3C - 0x10;
                if ((s32) temp_r3_7 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                } else if (((unsigned int) (u32) sp3C < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp3C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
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
                    var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_5)) {
                        lbl_8_bss_18 = temp_r3_7;
                        lbl_8_bss_1C += var_r6_5;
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
            if (sp38 != NULL) {
                var_f1 = M2C_FIELD(*sp38, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp3C = NULL;
        sp38 = NULL;
    }
    if (sp44 != NULL) {
        temp_r0_5 = (int *) (*sp44 - 1);
        *sp44 = (int) temp_r0_5;
        if (temp_r0_5 == NULL) {
            if (sp44 != NULL) {
                temp_r3_8 = sp44 - 0x10;
                if ((s32) temp_r3_8 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                } else if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                } else if (((unsigned int) (u32) sp44 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp44 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                } else {
                    temp_r4_11 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    if (temp_r4_11 != NULL) {
                        *temp_r4_11 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r4_12 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    if (temp_r4_12 != NULL) {
                        M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r7_5 = M2C_FIELD(temp_r3_8, u32 *, 8);
                    var_r6_6 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                        var_r6_6 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_8 + var_r6_6)) {
                        lbl_8_bss_18 = temp_r3_8;
                        lbl_8_bss_1C += var_r6_6;
                    } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
                        }
                        M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_8;
                    } else {
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_5 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = (unsigned char) (temp_r3_8);
                    }
                }
            }
            if (sp40 != NULL) {
                M2C_FIELD(*sp40, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp44 = NULL;
        sp40 = NULL;
    }
}
