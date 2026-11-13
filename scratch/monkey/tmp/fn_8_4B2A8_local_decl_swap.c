#include "types.h"

f32 fn_8_3B7D8(M2C_UNK *, void *);                  /* extern */
extern M2C_UNK memcpy();
M2C_UNK memset(void *, u8, u32);                    /* extern */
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
__declspec(section ".data") extern u8 lbl_8_data_2630;
__declspec(section ".data") extern u8 lbl_8_data_2631;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_E8C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_EB4;

void *fn_8_4B2A8(void *arg0, u32 arg1, u32 arg2, u32 arg3, u8 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    u32 sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **var_r7;
    M2C_UNK **var_r7_2;
    temp_r0_3 * M2C_UNK;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r5_3;
    M2C_UNK *temp_r6_2;
    M2C_UNK *var_r27;
    M2C_UNK *var_r3_2;
    M2C_UNK *var_r3_3;
    s32 var_r5_2;
    M2C_UNK *var_r8_3;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4_4;
    s32 temp_r5_2;
    s32 temp_r7;
    s32 var_r3_4;
    s32 var_r5;
    M2C_UNK *var_r4;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7_3;
    s32 var_r8;
    s32 var_r8_2;
    u32 *var_r3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r24;
    u32 temp_r24_2;
    u32 temp_r26;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 *temp_r4_7;

    sp8 = arg2;
    if (arg1 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_E8C, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
        abort();
    }
    var_r3 = &sp8;
    temp_r4 = M2C_FIELD(arg0, u32 *, 0) - arg1;
    sp14 = temp_r4;
    if (temp_r4 < sp8) {
        var_r3 = &sp14;
    }
    temp_r26 = *var_r3;
    var_f1 = fn_8_3B7D8(&sp10, arg0);
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 > 0U) {
        do {
            var_r3_2 = *var_r7;
            var_r5 = 0;
loop_7:
            if (var_r3_2 != NULL) {
                var_r3_2 = (int *) (*var_r3_2);
                var_r5 += 1;
                goto loop_7;
            }
            var_r7 += 4;
            temp_r3 = 1 << (var_r8 + 1);
            var_r8 += 1;
            var_r6 += (temp_r3 + 0x10) * var_r5;
            var_ctr -= 1;
        } while (var_ctr != 0U);
    }
    if (arg3 <= (u32) (var_r6 + (lbl_8_bss_1C - 1))) {
        temp_r24 = M2C_FIELD(arg0, u32 *, 0);
        var_f1 = fn_8_3B7D8(&spC, arg0);
        var_r8_2 = lbl_8_bss_30;
        var_r6_2 = 0;
        var_r7_2 = lbl_8_bss_24;
        var_ctr_2 = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3_3 = *var_r7_2;
                var_r5_2 = 0;
loop_13:
                if (var_r3_3 != NULL) {
                    var_r3_3 = (int *) (*var_r3_3);
                    var_r5_2 += 1;
                    goto loop_13;
                }
                var_r7_2 += 4;
                temp_r3_2 = 1 << (var_r8_2 + 1);
                var_r8_2 += 1;
                var_r6_2 += (temp_r3_2 + 0x10) * var_r5_2;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0U);
        }
        if ((u32) (temp_r24 - temp_r26) > (u32) ((var_r6_2 + (lbl_8_bss_1C - 1)) - arg3)) {
            goto block_16;
        }
    } else {
block_16:
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_EB4, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        abort();
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0);
    temp_r30 = arg3 + (temp_r5 - temp_r26);
    if (temp_r30 > (u32) M2C_FIELD(arg0, u32 *, 4)) {
        temp_r24_2 = (temp_r30 + 3) - (temp_r30 & 3);
        temp_r5_2 = temp_r24_2 + 1;
        if (temp_r5_2 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r27 = NULL;
        } else {
            temp_r0 = (u32) (temp_r5_2 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {
                var_r3_4 = 0;
            } else {
                var_r3_4 = 0x1F - CLZ(temp_r0);
                if (var_r3_4 >= (s32) lbl_8_bss_34) {
                    var_r3_4 = -1;
                }
            }
            if ((var_r3_4 != -1) && (var_r4 = lbl_8_bss_24[var_r3_4], ((var_r4 == NULL) == 0))) {
                if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) var_r4 < (u32) (unsigned int) lbl_8_bss_10) || (var_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r27 = NULL;
                } else {
                    lbl_8_bss_24[var_r3_4] = (int *) (*var_r4);
                    goto block_50;
                }
            } else {
                var_r4 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_3 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
                if (var_r3_4 == -1) {
                    var_r7_3 = (temp_r5_2 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_2 = var_r7_3 + 0x10;
                if (temp_r0_2 > (u32) lbl_8_bss_1C) {
                    var_r8_3 = lbl_8_bss_28;
loop_45:
                    if (var_r8_3 != NULL) {
                        temp_r7 = M2C_FIELD(var_r8_3, s32 *, 8);
                        temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_2;
                        if (temp_r6 == 0U) {
                            temp_r4_2 = M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_3) {
                                lbl_8_bss_28 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
                            }
                            var_r4 = (M2C_UNK *) var_r8_3;
                        } else if (temp_r6 > 0x10U) {
                            var_r4 = var_r8_3 + temp_r6;
                            M2C_FIELD(var_r8_3, s32 *, 8) = (s32) (temp_r7 - temp_r0_2);
                        } else {
                            var_r8_3 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
                            goto loop_45;
                        }
                    }
                    if (var_r8_3 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r27 = NULL;
                    } else {
                        goto block_50;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_2;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_2;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_50:
                    if (var_r3_4 == -1) {
                        M2C_FIELD(var_r4, s32 *, 8) = temp_r5_2;
                    } else {
                        M2C_FIELD(var_r4, s32 *, 8) = var_r3_4;
                    }
                    M2C_FIELD(var_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
                    }
                    var_r27 = var_r4 + 0x10;
                    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                    lbl_8_bss_2C = (M2C_UNK *) var_r4;
                    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
                }
            }
        }
        if ((M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 8) != NULL) {
            memcpy(var_r27, arg1);
        }
        if (arg3 != 0U) {
            memset(var_r27 + arg1, arg4, arg3);
        }
        temp_r6_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
        if (temp_r6_2 != NULL) {
            temp_r4_4 = arg1 + temp_r26;
            memcpy(var_r27 + (arg1 + arg3), temp_r6_2 + temp_r4_4, M2C_FIELD((unsigned int) arg0, u32 *, 0) - temp_r4_4);
        }
        *(var_r27 + temp_r30) = lbl_8_data_2630;
        temp_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
        temp_cr0_eq = temp_r5_3 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3_3 = (unsigned int) (temp_r5_3 - 0x10);
            if (temp_r3_3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5_3 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5_3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else {
                temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                if (temp_r4_5 != NULL) {
                    *temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                }
                temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                if (temp_r4_6 != NULL) {
                    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                }
                if ((M2C_UNK *) (u32) lbl_8_bss_2C == temp_r3_3) {
                    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                }
                temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + var_r6_3)) {
                    lbl_8_bss_18 = temp_r3_3;
                    lbl_8_bss_1C += var_r6_3;
                } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
                    }
                    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                    lbl_8_bss_28 = (M2C_UNK *) temp_r3_3;
                } else {
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7_2];
                    lbl_8_bss_24[M2C_FIELD(temp_r3_3, u32 *, 8)] = (M2C_UNK *) temp_r3_3;
                }
            }
        }
        M2C_FIELD(arg0, M2C_UNK **, 8) = var_r27;
        M2C_FIELD(arg0, u32 *, 4) = temp_r24_2;
        M2C_FIELD(arg0, u32 *, 0) = temp_r30;
    } else {
        temp_r0_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
        if (temp_r0_3 != NULL) {
            temp_r4_7 = (unsigned char *) (temp_r0_3 + arg1);
            memmove((u32) (temp_r4_7 + arg3), (u32) (temp_r4_7 + temp_r26), temp_r5 - (arg1 + temp_r26));
            if (arg3 != 0U) {
                memset(M2C_FIELD(arg0, M2C_UNK **, 8) + arg1, arg4, arg3);
            }
            *(M2C_FIELD(arg0, M2C_UNK **, 8) + temp_r30) = lbl_8_data_2631;
            M2C_FIELD(arg0, u32 *, 0) = temp_r30;
        }
    }
    return arg0;
}
