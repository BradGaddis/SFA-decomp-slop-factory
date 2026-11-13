#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

M2C_UNK fn_8_7634(void *, M2C_UNK);                 /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_2D3C8(void *arg0, void *arg1, s32 arg2, void *arg3) {
    M2C_UNK *sp14;
    void **sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    temp_r0 * M2C_UNK;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r4;

    temp_r4 = M2C_FIELD(arg1, void ***, 4);
    if (temp_r4 != NULL) {
        var_f1 = M2C_FIELD(*temp_r4, f32 (**)(void ***, void *, s32, s32, s32), 0xBC)(&sp8, arg1, arg2, M2C_FIELD(arg3, s32 *, 4), M2C_FIELD(arg3, s32 *, 8));
        sp14 = spC;
        sp10 = sp8;
        if (spC != NULL) {
            *spC += 1;
        }
        if (spC != NULL) {
            temp_r0 = (int *) (*spC - 1);
            *spC = (int) (temp_r0);
            if (temp_r0 == NULL) {
                if (spC != NULL) {
                    temp_r3 = spC - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    } else if (((unsigned int) spC < (u32) lbl_8_bss_10) || ((unsigned int) spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    } else {
                        temp_r4_2 = (int **) (((CObj *)(temp_r3))->f04);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = (int *) (((CObj *)(temp_r3))->f00);
                        }
                        temp_r4_3 = (int *) (((CObj *)(temp_r3))->f00);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                            lbl_8_bss_2C = (int *) (((CObj *)(temp_r3))->f00);
                        }
                        temp_r7 = ((CObj *)(temp_r3))->f08;
                        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (var_r6 + temp_r3)) {
                            lbl_8_bss_18 = temp_r3;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                            }
                            ((CObj *)(temp_r3))->f04 = (void *) 0;
                            ((CObj *)(temp_r3))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            ((CObj *)(temp_r3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                            *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3))->f08 * 4)) = (unsigned char) (temp_r3);
                        }
                    }
                }
                if (sp8 != NULL) {
                    var_f1 = M2C_FIELD(*sp8, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            spC = (M2C_UNK *) 0;
            sp8 = (void **) 0;
        }
        if (sp10 != NULL) {
            M2C_FIELD(arg0, void ***, 0) = sp10;
            M2C_FIELD(arg0, M2C_UNK **, 4) = sp14;
            temp_r4_4 = M2C_FIELD(arg0, M2C_UNK **, 4);
            if (temp_r4_4 != NULL) {
                *temp_r4_4 += 1;
            }
            if (sp14 != NULL) {
                temp_r0_2 = (int *) (*sp14 - 1);
                *sp14 = (int) (temp_r0_2);
                if (temp_r0_2 == NULL) {
                    if (sp14 != NULL) {
                        temp_r3_2 = sp14 - 0x10;
                        if ((s32) temp_r3_2 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((unsigned int) ((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) sp14 < (u32) (unsigned int) lbl_8_bss_10) || (sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                            if (temp_r4_5 != NULL) {
                                *temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                            }
                            temp_r4_6 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                            if (temp_r4_6 != NULL) {
                                M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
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
                                M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                                *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                            }
                        }
                    }
                    if (sp10 != NULL) {
                        M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp14 = (M2C_UNK *) 0;
                sp10 = (void **) 0;
            }
        } else {
            if (sp14 != NULL) {
                temp_r0_3 = (int *) (*sp14 - 1);
                *sp14 = (int) (temp_r0_3);
                if (temp_r0_3 == NULL) {
                    if (sp14 != NULL) {
                        temp_r3_3 = sp14 - 0x10;
                        if ((s32) temp_r3_3 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((unsigned int) ((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) sp14 < (u32) (unsigned int) lbl_8_bss_10) || (sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                            if (temp_r4_7 != NULL) {
                                *temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                            }
                            temp_r4_8 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                            if (temp_r4_8 != NULL) {
                                M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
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
                    if (sp10 != NULL) {
                        M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp14 = (M2C_UNK *) 0;
                sp10 = (void **) 0;
            }
            goto block_90;
        }
    } else {
block_90:
        fn_8_7634(arg0, 0);
    }
}
