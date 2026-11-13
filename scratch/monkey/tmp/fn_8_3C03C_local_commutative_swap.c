#include "types.h"

extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B70;

void fn_8_3C03C(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_4;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r29;
    M2C_UNK *temp_r3_2;
    temp_r4_2 * M2C_UNK;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r8_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_4;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r11;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r3_3;

    if (arg1 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        var_r8 = lbl_8_bss_30;
        var_r6 = 0;
        var_r7 = lbl_8_bss_24;
        var_ctr = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3 = *var_r7;
                var_r5 = 0;
loop_4:
                if (var_r3 != NULL) {
                    var_r3 = (int *) (*var_r3);
                    var_r5 += 1;
                    goto loop_4;
                }
                var_r7 += 4;
                temp_r3 = 1 << (var_r8 + 1);
                var_r8 += 1;
                var_r6 += (temp_r3 + 0x10) * var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0U);
        }
        if (arg1 > (u32) (var_r6 + lbl_8_bss_1C)) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B70, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r5 = arg1 * 4;
        temp_r29 = M2C_FIELD(arg0, M2C_UNK **, 8);
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r6_2 = NULL;
        } else {
            temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {
                var_r3_2 = 0;
            } else {
                var_r3_2 = 0x1F - CLZ(temp_r0);
                if (var_r3_2 >= (s32) lbl_8_bss_34) {
                    var_r3_2 = -1;
                }
            }
            if ((var_r3_2 != -1) && (var_r4 = lbl_8_bss_24[var_r3_2], ((var_r4 == NULL) == 0))) {
                if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) var_r4 < (u32) (unsigned int) lbl_8_bss_10) || (var_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r6_2 = NULL;
                } else {
                    lbl_8_bss_24[var_r3_2] = (int *) (*var_r4);
                    goto block_40;
                }
            } else {
                var_r4 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
                if (var_r3_2 == -1) {
                    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r11 = var_r7_2 + 0x10;
                if (temp_r11 > (u32) lbl_8_bss_1C) {
                    var_r8_2 = lbl_8_bss_28;
loop_35:
                    if (var_r8_2 != NULL) {
                        temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
                        temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
                        if (temp_r6 == 0U) {
                            temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            if (temp_r4 != NULL) {
                                *temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            if (temp_r4_2 != NULL) {
                                M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_2) {
                                lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            var_r4 = (M2C_UNK *) var_r8_2;
                        } else if (temp_r6 > 0x10U) {
                            var_r4 = var_r8_2 + temp_r6;
                            M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r11);
                        } else {
                            var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            goto loop_35;
                        }
                    }
                    if (var_r8_2 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r6_2 = NULL;
                    } else {
                        goto block_40;
                    }
                } else {
                    temp_r7_2 = lbl_8_bss_1C - temp_r11;
                    lbl_8_bss_1C = temp_r7_2;
                    lbl_8_bss_18 += temp_r11;
                    if (temp_r7_2 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r7_2;
                    }
block_40:
                    if (var_r3_2 == -1) {
                        M2C_FIELD(var_r4, s32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(var_r4, s32 *, 8) = var_r3_2;
                    }
                    M2C_FIELD(var_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
                    }
                    var_r6_2 = var_r4 + 0x10;
                    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                    lbl_8_bss_2C = (M2C_UNK *) var_r4;
                    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
                }
            }
        }
        M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6_2;
        if (temp_r29 != NULL) {
            var_r5_2 = temp_r29;
            var_r6_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
            temp_r4_3 = (int **) (&temp_r29[M2C_FIELD(arg0, s32 *, 4)]);
            var_r3_3 = (int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((int *) ((u32) ((temp_r4_3 + 3) - temp_r29) >> 2U))))))))))))))));
            if ((int **) temp_r29 < temp_r4_3) {
                temp_r0_2 = var_r3_3 >> 3U;
                var_ctr_2 = temp_r0_2;
                if (temp_r0_2 != 0) {
                    do {
                        M2C_FIELD(var_r6_3, M2C_UNK **, 0) = M2C_FIELD(var_r5_2, M2C_UNK **, 0);
                        M2C_FIELD(var_r6_3, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
                        M2C_FIELD(var_r6_3, s32 *, 8) = (s32) M2C_FIELD(var_r5_2, s32 *, 8);
                        M2C_FIELD(var_r6_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
                        M2C_FIELD(var_r6_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
                        M2C_FIELD(var_r6_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
                        M2C_FIELD(var_r6_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
                        temp_r0_3 = M2C_FIELD(var_r5_2, s32 *, 0x1C);
                        var_r5_2 += 0x20;
                        M2C_FIELD(var_r6_3, s32 *, 0x1C) = temp_r0_3;
                        var_r6_3 += 0x20;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                    var_r3_3 &= 7;
                    if (var_r3_3 != 0) {
                        goto block_51;
                    }
                } else {
block_51:
                    var_ctr_3 = var_r3_3;
                    do {
                        temp_r0_4 = (int *) (*var_r5_2);
                        var_r5_2 += 4;
                        *var_r6_3 = (int) (temp_r0_4);
                        var_r6_3 += 4;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
            if (temp_r29 != NULL) {
                temp_r3_2 = temp_r29 - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) temp_r29 < (u32) lbl_8_bss_10) || ((unsigned int) temp_r29 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
                        lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (void *) ((u32) temp_r3_2 + var_r6_4)) {
                        lbl_8_bss_18 = (u32) temp_r3_2;
                        lbl_8_bss_1C += var_r6_4;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_3];
                        lbl_8_bss_24[M2C_FIELD(temp_r3_2, u32 *, 8)] = temp_r3_2;
                    }
                }
            }
        }
        M2C_FIELD(arg0, u32 *, 0) = arg1;
    }
}
