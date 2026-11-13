#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8_2F98(M2C_UNK *, s32);                  /* extern */
M2C_UNK *fn_8_3178(M2C_UNK *, M2C_UNK *, s32, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
s32 fn_8_74D8();                                    /* extern */
s32 fn_8_7900(M2C_UNK);                             /* extern */
f32 fn_8_8C0C(M2C_UNK *, M2C_UNK *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_AFC;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B30;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B5C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B88;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BA0;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BB8;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BDC;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FA8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;

    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
    extern M2C_UNK __m2c_bw4;
    extern M2C_UNK __m2c_bw3;
    extern M2C_UNK __m2c_bw7;
    extern M2C_UNK __m2c_bw6;
    extern M2C_UNK __m2c_bw5;
    extern M2C_UNK __m2c_bw8;
M2C_UNK *fn_8_68C8(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r27;
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r4_4;
    M2C_UNK *var_r4_5;
    M2C_UNK *var_r7;
    M2C_UNK *var_r7_2;
    M2C_UNK *var_r7_3;
    M2C_UNK *var_r7_4;
    M2C_UNK *var_r7_5;
    f32 var_f1;
    s32 temp_r6;
    s32 temp_r6_10;
    s32 temp_r6_11;
    s32 temp_r6_12;
    s32 temp_r6_13;
    s32 temp_r6_2;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_7;
    s32 temp_r6_8;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r4_6;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r10;
    u32 temp_r10_2;
    u32 temp_r10_3;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r6_3;
    u32 temp_r6_6;
    u32 temp_r6_9;
    u32 temp_r7;
    u32 temp_r7_2;

    var_f1 = farg0;
    temp_r0 = 0x4BU >> lbl_8_bss_30;
    if (temp_r0 == 0) {
        var_r3 = 0;
    } else {
        var_r3 = 0x1F - CLZ(temp_r0);
        if (var_r3 >= (s32) lbl_8_bss_34) {
            var_r3 = -1;
        }
    }
    if (var_r3 != -1) {
        temp_r6 = var_r3 * 4;
        var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
        if (var_r4 != NULL) {
            if ((u32) var_r4 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_8;
                }
                *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
                goto block_30;
            }
block_8:
            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
            var_f1 = (*( f32 *)(void *)&__m2c_bw1);
            var_r26_2 = NULL;
        } else {
            goto block_10;
        }
    } else {
block_10:
        var_r6 = 0x50;
        var_r4 = lbl_8_bss_18;
        if (var_r3 != -1) {
            var_r6 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
        }
        temp_r10 = var_r6 + 0x10;
        if (temp_r10 > (u32) lbl_8_bss_1C) {
            var_r7 = lbl_8_bss_28;
loop_25:
            if (var_r7 != NULL) {
                temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
                temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10;
                if (temp_r5 == 0U) {
                    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    var_r4 = var_r7;
                } else if (temp_r5 > 0x10U) {
                    var_r4 = var_r7 + temp_r5;
                    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r10);
                } else {
                    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    goto loop_25;
                }
            }
            if (var_r7 == NULL) {
                __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
                var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                var_r26_2 = NULL;
            } else {
                goto block_30;
            }
        } else {
            temp_r6_3 = lbl_8_bss_1C - temp_r10;
            lbl_8_bss_1C = temp_r6_3;
            lbl_8_bss_18 += temp_r10;
            if (temp_r6_3 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r6_3;
            }
block_30:
            if (var_r3 == -1) {
                M2C_FIELD(var_r4, s32 *, 8) = 0x4C;
            } else {
                M2C_FIELD(var_r4, s32 *, 8) = var_r3;
            }
            M2C_FIELD(var_r4, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
            }
            var_r26_2 = var_r4 + 0x10;
            M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4;
            M2C_FIELD(var_r4, s32 *, 0xC) = 0;
        }
    }
    if (var_r26_2 != NULL) {
        M2C_FIELD(var_r26_2, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_FA8;
        M2C_FIELD(var_r26_2, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_AFC;
        M2C_FIELD(var_r26_2, s32 *, 0xC) = 0;
        M2C_FIELD(var_r26_2, s32 *, 0x10) = 0;
        M2C_FIELD(var_r26_2, s32 *, 0x14) = 0;
        M2C_FIELD(var_r26_2, s32 *, 0x18) = 0;
        M2C_FIELD(var_r26_2, s32 *, 0x1C) = 0;
        M2C_FIELD(var_r26_2, s32 *, 0x20) = 0;
        var_f1 = fn_8_8C0C(var_r26_2 + 0x24, &lbl_8_data_AFC);
    }
    temp_r0_2 = 0x17U >> lbl_8_bss_30;
    if (temp_r0_2 == 0) {
        var_r3_2 = 0;
    } else {
        var_r3_2 = 0x1F - CLZ(temp_r0_2);
        if (var_r3_2 >= (s32) lbl_8_bss_34) {
            var_r3_2 = -1;
        }
    }
    if (var_r3_2 != -1) {
        temp_r6_4 = var_r3_2 * 4;
        var_r4_2 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6_4, M2C_UNK *, 0));
        if (var_r4_2 != NULL) {
            if ((u32) var_r4_2 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4_2 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_46;
                }
                *(lbl_8_bss_24 + temp_r6_4) = *var_r4_2;
                goto block_68;
            }
block_46:
            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
            var_r31 = NULL;
        } else {
            goto block_48;
        }
    } else {
block_48:
        var_r6_2 = 0x20;
        var_r4_2 = lbl_8_bss_18;
        if (var_r3_2 != -1) {
            var_r6_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
        }
        temp_r10_2 = var_r6_2 + 0x10;
        if (temp_r10_2 > (u32) lbl_8_bss_1C) {
            var_r7_2 = lbl_8_bss_28;
loop_63:
            if (var_r7_2 != NULL) {
                temp_r6_5 = M2C_FIELD(var_r7_2, s32 *, 8);
                temp_r5_2 = (((temp_r6_5 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10_2;
                if (temp_r5_2 == 0U) {
                    temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
                    if (temp_r4_3 != NULL) {
                        *temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
                    }
                    temp_r4_4 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
                    if (temp_r4_4 != NULL) {
                        M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7_2) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
                    }
                    var_r4_2 = var_r7_2;
                } else if (temp_r5_2 > 0x10U) {
                    var_r4_2 = var_r7_2 + temp_r5_2;
                    M2C_FIELD(var_r7_2, s32 *, 8) = (s32) (temp_r6_5 - temp_r10_2);
                } else {
                    var_r7_2 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
                    goto loop_63;
                }
            }
            if (var_r7_2 == NULL) {
                __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                var_r31 = NULL;
            } else {
                goto block_68;
            }
        } else {
            temp_r6_6 = lbl_8_bss_1C - temp_r10_2;
            lbl_8_bss_1C = temp_r6_6;
            lbl_8_bss_18 += temp_r10_2;
            if (temp_r6_6 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r6_6;
            }
block_68:
            if (var_r3_2 == -1) {
                M2C_FIELD(var_r4_2, s32 *, 8) = 0x18;
            } else {
                M2C_FIELD(var_r4_2, s32 *, 8) = var_r3_2;
            }
            M2C_FIELD(var_r4_2, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
            }
            var_r31 = var_r4_2 + 0x10;
            M2C_FIELD(var_r4_2, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4_2;
            M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
        }
    }
    if (var_r31 != NULL) {
        M2C_FIELD(var_r31, M2C_UNK **, 4) = &lbl_8_data_BB8;
        M2C_FIELD(var_r31, M2C_UNK **, 4) = &lbl_8_data_BDC;
        M2C_FIELD(var_r31, s32 *, 8) = 0;
        M2C_FIELD(var_r31, s32 *, 0xC) = 0;
        M2C_FIELD(var_r31, s32 *, 0x10) = 0;
        M2C_FIELD(var_r31, s32 *, 0x14) = 0;
    }
    temp_r0_3 = 0xFU >> lbl_8_bss_30;
    if (temp_r0_3 == 0) {
        var_r3_3 = 0;
    } else {
        var_r3_3 = 0x1F - CLZ(temp_r0_3);
        if (var_r3_3 >= (s32) lbl_8_bss_34) {
            var_r3_3 = -1;
        }
    }
    if (var_r3_3 != -1) {
        temp_r6_7 = var_r3_3 * 4;
        var_r4_3 = (int *) (*(lbl_8_bss_24 + temp_r6_7));
        if (var_r4_3 != NULL) {
            if ((u32) var_r4_3 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4_3 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_84;
                }
                *(lbl_8_bss_24 + temp_r6_7) = *var_r4_3;
                goto block_106;
            }
block_84:
            __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw5);
            var_r30 = NULL;
        } else {
            goto block_86;
        }
    } else {
block_86:
        var_r6_3 = 0x10;
        var_r4_3 = lbl_8_bss_18;
        if (var_r3_3 != -1) {
            var_r6_3 = 1 << (lbl_8_bss_30 + (var_r3_3 + 1));
        }
        temp_r10_3 = var_r6_3 + 0x10;
        if (temp_r10_3 > (u32) lbl_8_bss_1C) {
            var_r7_3 = lbl_8_bss_28;
loop_101:
            if (var_r7_3 != NULL) {
                temp_r6_8 = M2C_FIELD(var_r7_3, s32 *, 8);
                temp_r5_3 = (((temp_r6_8 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10_3;
                if (temp_r5_3 == 0U) {
                    temp_r4_5 = M2C_FIELD(var_r7_3, M2C_UNK ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7_3) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
                    }
                    var_r4_3 = var_r7_3;
                } else if (temp_r5_3 > 0x10U) {
                    var_r4_3 = var_r7_3 + temp_r5_3;
                    M2C_FIELD(var_r7_3, s32 *, 8) = (s32) (temp_r6_8 - temp_r10_3);
                } else {
                    var_r7_3 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
                    goto loop_101;
                }
            }
            if (var_r7_3 == NULL) {
                __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw6);
                var_r30 = NULL;
            } else {
                goto block_106;
            }
        } else {
            temp_r6_9 = lbl_8_bss_1C - temp_r10_3;
            lbl_8_bss_1C = temp_r6_9;
            lbl_8_bss_18 += temp_r10_3;
            if (temp_r6_9 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r6_9;
            }
block_106:
            if (var_r3_3 == -1) {
                M2C_FIELD(var_r4_3, s32 *, 8) = 0x10;
            } else {
                M2C_FIELD(var_r4_3, s32 *, 8) = var_r3_3;
            }
            M2C_FIELD(var_r4_3, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_3;
            }
            var_r30 = var_r4_3 + 0x10;
            M2C_FIELD(var_r4_3, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4_3;
            M2C_FIELD(var_r4_3, s32 *, 0xC) = 0;
        }
    }
    if (var_r30 != NULL) {
        M2C_FIELD(var_r30, M2C_UNK **, 4) = &lbl_8_data_B88;
        M2C_FIELD(var_r30, M2C_UNK **, 4) = &lbl_8_data_BA0;
        M2C_FIELD(var_r30, s32 *, 8) = 0;
        M2C_FIELD(var_r30, s32 *, 0xC) = 0;
    }
    temp_r0_4 = 0x23U >> lbl_8_bss_30;
    if (temp_r0_4 == 0) {
        var_r3_4 = 0;
    } else {
        var_r3_4 = 0x1F - CLZ(temp_r0_4);
        if (var_r3_4 >= (s32) lbl_8_bss_34) {
            var_r3_4 = -1;
        }
    }
    if (var_r3_4 != -1) {
        temp_r6_10 = var_r3_4 * 4;
        var_r4_4 = (int *) (*(lbl_8_bss_24 + temp_r6_10));
        if (var_r4_4 != NULL) {
            if ((u32) var_r4_4 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4_4 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_122;
                }
                *(lbl_8_bss_24 + temp_r6_10) = *var_r4_4;
                goto block_144;
            }
block_122:
            __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw7);
            var_r27 = NULL;
        } else {
            goto block_124;
        }
    } else {
block_124:
        var_r6_4 = 0x30;
        var_r4_4 = lbl_8_bss_18;
        if (var_r3_4 != -1) {
            var_r6_4 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
        }
        temp_r0_5 = var_r6_4 + 0x10;
        if (temp_r0_5 > (u32) lbl_8_bss_1C) {
            var_r7_4 = lbl_8_bss_28;
loop_139:
            if (var_r7_4 != NULL) {
                temp_r6_11 = M2C_FIELD(var_r7_4, s32 *, 8);
                temp_r5_4 = (((temp_r6_11 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_5;
                if (temp_r5_4 == 0U) {
                    temp_r4_7 = M2C_FIELD(var_r7_4, M2C_UNK ***, 4);
                    if (temp_r4_7 != NULL) {
                        *temp_r4_7 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
                    }
                    temp_r4_8 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
                    if (temp_r4_8 != NULL) {
                        M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7_4) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
                    }
                    var_r4_4 = var_r7_4;
                } else if (temp_r5_4 > 0x10U) {
                    var_r4_4 = var_r7_4 + temp_r5_4;
                    M2C_FIELD(var_r7_4, s32 *, 8) = (s32) (temp_r6_11 - temp_r0_5);
                } else {
                    var_r7_4 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
                    goto loop_139;
                }
            }
            if (var_r7_4 == NULL) {
                __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw8);
                var_r27 = NULL;
            } else {
                goto block_144;
            }
        } else {
            temp_r7 = lbl_8_bss_1C - temp_r0_5;
            lbl_8_bss_1C = temp_r7;
            lbl_8_bss_18 += temp_r0_5;
            if (temp_r7 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r7;
            }
block_144:
            if (var_r3_4 == -1) {
                M2C_FIELD(var_r4_4, s32 *, 8) = 0x24;
            } else {
                M2C_FIELD(var_r4_4, s32 *, 8) = var_r3_4;
            }
            M2C_FIELD(var_r4_4, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_4;
            }
            var_r27 = var_r4_4 + 0x10;
            M2C_FIELD(var_r4_4, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4_4;
            M2C_FIELD(var_r4_4, s32 *, 0xC) = 0;
        }
    }
    if (var_r27 != NULL) {
        M2C_FIELD(var_r27, M2C_UNK **, 4) = &lbl_8_data_B30;
        M2C_FIELD(var_r27, M2C_UNK **, 4) = &lbl_8_data_B5C;
        M2C_FIELD(var_r27, s32 *, 8) = 0;
        M2C_FIELD(var_r27, s32 *, 0xC) = 0;
        M2C_FIELD(var_r27, s32 *, 0x10) = 0;
        M2C_FIELD(var_r27, s32 *, 0x14) = 0;
        M2C_FIELD(var_r27, s32 *, 0x18) = 0;
        M2C_FIELD(var_r27, s32 *, 0x1C) = 0;
        M2C_FIELD(var_r27, s32 *, 0x20) = 0;
    }
    temp_r0_6 = 0x137U >> lbl_8_bss_30;
    if (temp_r0_6 == 0) {
        var_r3_5 = 0;
    } else {
        var_r3_5 = 0x1F - CLZ(temp_r0_6);
        if (var_r3_5 >= (s32) lbl_8_bss_34) {
            var_r3_5 = -1;
        }
    }
    if (var_r3_5 != -1) {
        temp_r6_12 = var_r3_5 * 4;
        var_r4_5 = (int *) (*(lbl_8_bss_24 + temp_r6_12));
        if (var_r4_5 != NULL) {
            if ((u32) var_r4_5 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4_5 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_160;
                }
                *(lbl_8_bss_24 + temp_r6_12) = *var_r4_5;
                goto block_182;
            }
block_160:
            fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r26 = NULL;
        } else {
            goto block_162;
        }
    } else {
block_162:
        var_r6_5 = 0x140;
        var_r4_5 = lbl_8_bss_18;
        if (var_r3_5 != -1) {
            var_r6_5 = 1 << (lbl_8_bss_30 + (var_r3_5 + 1));
        }
        temp_r0_7 = var_r6_5 + 0x10;
        if (temp_r0_7 > (u32) lbl_8_bss_1C) {
            var_r7_5 = lbl_8_bss_28;
loop_177:
            if (var_r7_5 != NULL) {
                temp_r6_13 = M2C_FIELD(var_r7_5, s32 *, 8);
                temp_r5_5 = (((temp_r6_13 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_7;
                if (temp_r5_5 == 0U) {
                    temp_r4_9 = M2C_FIELD(var_r7_5, M2C_UNK ***, 4);
                    if (temp_r4_9 != NULL) {
                        *temp_r4_9 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
                    }
                    temp_r4_10 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
                    if (temp_r4_10 != NULL) {
                        M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_5, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7_5) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
                    }
                    var_r4_5 = var_r7_5;
                } else if (temp_r5_5 > 0x10U) {
                    var_r4_5 = var_r7_5 + temp_r5_5;
                    M2C_FIELD(var_r7_5, s32 *, 8) = (s32) (temp_r6_13 - temp_r0_7);
                } else {
                    var_r7_5 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
                    goto loop_177;
                }
            }
            if (var_r7_5 == NULL) {
                fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r26 = NULL;
            } else {
                goto block_182;
            }
        } else {
            temp_r7_2 = lbl_8_bss_1C - temp_r0_7;
            lbl_8_bss_1C = temp_r7_2;
            lbl_8_bss_18 += temp_r0_7;
            if (temp_r7_2 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r7_2;
            }
block_182:
            if (var_r3_5 == -1) {
                M2C_FIELD(var_r4_5, s32 *, 8) = 0x138;
            } else {
                M2C_FIELD(var_r4_5, s32 *, 8) = var_r3_5;
            }
            M2C_FIELD(var_r4_5, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_5;
            }
            var_r26 = var_r4_5 + 0x10;
            M2C_FIELD(var_r4_5, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4_5;
            M2C_FIELD(var_r4_5, s32 *, 0xC) = 0;
        }
    }
    if (var_r26 != NULL) {
        sp8 = 0;
        var_r26 = fn_8_3178(var_r26, var_r26_2, arg0, var_r31, var_r30, 0, var_r27, 0x3C);
    }
    if (M2C_FIELD(M2C_FIELD(var_r26, void **, 0xC), s32 *, 0x28) & 1) {
        var_r4_6 = fn_8_7900(0x178);
        if (var_r4_6 != 0) {
            var_r4_6 = fn_8_74D8();
        }
        fn_8_2F98(var_r26, var_r4_6);
    }
    return var_r26;
}
