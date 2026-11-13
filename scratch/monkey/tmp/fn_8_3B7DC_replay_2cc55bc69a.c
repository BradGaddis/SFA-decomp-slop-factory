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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3B7DC(void *arg0, M2C_UNK **arg1, u32 arg2, M2C_UNK **arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_5;
    M2C_UNK **var_r4_2;
    M2C_UNK **var_r4_4;
    M2C_UNK **var_r5_4;
    M2C_UNK **var_r6_2;
    M2C_UNK **var_r7;
    M2C_UNK **var_r7_3;
    M2C_UNK *temp_r0_11;
    M2C_UNK *temp_r0_14;
    M2C_UNK *temp_r30;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_6;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r4_5;
    M2C_UNK *var_r5_3;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r8_2;
    s32 temp_r0_10;
    s32 temp_r0_13;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r24;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r3_4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_4;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r0_12;
    u32 temp_r0_2;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r25;
    u32 temp_r29;
    u32 temp_r4;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u32 var_r0;
    u32 var_r28;
    u32 var_r3_2;
    u32 var_r3_3;
    u32 var_r3_5;
    u32 var_r3_6;
    u32 var_r3_7;
    u8 *var_r4;
    u8 *var_r5_2;

    if (arg2 != 0) {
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
                    var_r3 = *var_r3;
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
        temp_r25 = var_r6 + lbl_8_bss_1C;
        if (arg2 <= temp_r25) {
            if ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r25 - arg2)) {
                goto block_8;
            }
        } else {
block_8:
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r0 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = M2C_FIELD(arg0, u32 *, 0);
        temp_r29 = temp_r0 + arg2;
        if (temp_r29 <= temp_r4) {
            var_r6_2 = arg3;
            var_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r0 * 4);
            temp_r3_2 = (s32) (var_r5_2 - arg1) / 4;
            if ((u32) (var_r5_2 - ((temp_r3_2 - arg2) * 4)) <= arg3) {
                if (arg3 < var_r5_2) {
                    var_r6_2 = arg3 + (arg2 * 4);
                }
            }
            if ((u32) temp_r3_2 != 0U) {
                var_r4 = var_r5_2 + (arg2 * 4);
                var_r3_2 = (u32) ((var_r5_2 + 3) - arg1) >> 2U;
                if (var_r5_2 > arg1) {
                    temp_r0_2 = var_r3_2 >> 3U;
                    var_ctr_2 = temp_r0_2;
                    if (temp_r0_2 != 0) {
                        do {
                            M2C_FIELD(var_r4, s32 *, -4) = (s32) M2C_FIELD(var_r5_2, s32 *, -4);
                            M2C_FIELD(var_r4, s32 *, -8) = (s32) M2C_FIELD(var_r5_2, s32 *, -8);
                            M2C_FIELD(var_r4, s32 *, -0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, -0xC);
                            M2C_FIELD(var_r4, s32 *, -0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, -0x10);
                            M2C_FIELD(var_r4, s32 *, -0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, -0x14);
                            M2C_FIELD(var_r4, s32 *, -0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, -0x18);
                            M2C_FIELD(var_r4, s32 *, -0x1C) = (s32) M2C_FIELD(var_r5_2, s32 *, -0x1C);
                            temp_r0_3 = M2C_FIELD(var_r5_2, s32 *, -0x20);
                            var_r5_2 -= 0x20;
                            var_r4 -= 0x20;
                            M2C_FIELD(var_r4, s32 *, -0x20) = temp_r0_3;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                        var_r3_2 &= 7;
                        if (var_r3_2 != 0) {
                            goto block_18;
                        }
                    } else {
block_18:
                        var_ctr_3 = var_r3_2;
                        do {
                            temp_r0_4 = M2C_FIELD(var_r5_2, s32 *, -4);
                            var_r5_2 -= 4;
                            var_r4 -= 4;
                            M2C_FIELD(var_r4, s32 *, -4) = temp_r0_4;
                            var_ctr_3 -= 1;
                        } while (var_ctr_3 != 0);
                    }
                }
            }
            var_r4_2 = arg1;
            var_r3_3 = arg2;
            if (arg2 != 0) {
                temp_r0_5 = arg2 >> 3U;
                var_ctr_4 = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0) = *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 4) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 8) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0xC) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0x10) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0x14) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0x18) = (M2C_UNK *) *var_r6_2;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0x1C) = (M2C_UNK *) *var_r6_2;
                        var_r4_2 += 0x20;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                    var_r3_3 &= 7;
                    if (var_r3_3 != 0) {
                        goto block_24;
                    }
                } else {
block_24:
                    var_ctr_5 = var_r3_3;
                    do {
                        *var_r4_2 = *var_r6_2;
                        var_r4_2 += 4;
                        var_ctr_5 -= 1;
                    } while (var_ctr_5 != 0);
                }
            }
            M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + arg2);
            return;
        }
        temp_r30 = M2C_FIELD(arg0, M2C_UNK **, 8);
        var_r0 = 1;
        temp_r24 = (s32) (arg1 - temp_r30) / 4;
        if (temp_r4 != 0) {
            var_r0 = temp_r4;
        }
        var_r28 = var_r0;
loop_33:
        if (temp_r29 > var_r28) {
            if (var_r28 < (u32) (temp_r25 >> 1U)) {
                var_r28 *= 2;
            } else {
                var_r28 = temp_r25;
            }
            goto loop_33;
        }
        temp_r5 = var_r28 * 4;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r6_3 = NULL;
        } else {
            temp_r0_6 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0_6 == 0) {
                var_r3_4 = 0;
            } else {
                var_r3_4 = 0x1F - CLZ(temp_r0_6);
                if (var_r3_4 >= (s32) lbl_8_bss_34) {
                    var_r3_4 = -1;
                }
            }
            if (var_r3_4 != -1) {
                var_r4_3 = lbl_8_bss_24[var_r3_4];
                if (var_r4_3 != NULL) {
                    if (var_r4_3 >= (u32) lbl_8_bss_10) {
                        if (var_r4_3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                            goto block_44;
                        }
                        lbl_8_bss_24[var_r3_4] = *var_r4_3;
                        goto block_66;
                    }
block_44:
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r6_3 = NULL;
                } else {
                    goto block_46;
                }
            } else {
block_46:
                var_r4_3 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
                if (var_r3_4 == -1) {
                    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_7 = var_r7_2 + 0x10;
                if (temp_r0_7 > (u32) lbl_8_bss_1C) {
                    var_r8_2 = lbl_8_bss_28;
loop_61:
                    if (var_r8_2 != NULL) {
                        temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
                        temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_7;
                        if (temp_r6 == 0U) {
                            temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_2) {
                                lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            var_r4_3 = (M2C_UNK *) var_r8_2;
                        } else if (temp_r6 > 0x10U) {
                            var_r4_3 = var_r8_2 + temp_r6;
                            M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_7);
                        } else {
                            var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            goto loop_61;
                        }
                    }
                    if (var_r8_2 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r6_3 = NULL;
                    } else {
                        goto block_66;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_7;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_7;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_66:
                    if (var_r3_4 == -1) {
                        M2C_FIELD(var_r4_3, s32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(var_r4_3, s32 *, 8) = var_r3_4;
                    }
                    M2C_FIELD(var_r4_3, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_3;
                    }
                    var_r6_3 = var_r4_3 + 0x10;
                    M2C_FIELD(var_r4_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                    lbl_8_bss_2C = (M2C_UNK *) var_r4_3;
                    M2C_FIELD(var_r4_3, s32 *, 0xC) = 0;
                }
            }
        }
        M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6_3;
        var_r3_5 = arg2;
        var_r4_4 = &M2C_FIELD(arg0, M2C_UNK **, 8)[temp_r24];
        if (arg2 != 0) {
            temp_r0_8 = arg2 >> 3U;
            var_ctr_6 = temp_r0_8;
            if (temp_r0_8 != 0) {
                do {
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0) = *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 4) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 8) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0xC) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0x10) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0x14) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0x18) = (M2C_UNK *) *arg3;
                    M2C_FIELD(var_r4_4, M2C_UNK **, 0x1C) = (M2C_UNK *) *arg3;
                    var_r4_4 += 0x20;
                    var_ctr_6 -= 1;
                } while (var_ctr_6 != 0);
                var_r3_5 &= 7;
                if (var_r3_5 != 0) {
                    goto block_76;
                }
            } else {
block_76:
                var_ctr_7 = var_r3_5;
                do {
                    *var_r4_4 = *arg3;
                    var_r4_4 += 4;
                    var_ctr_7 -= 1;
                } while (var_ctr_7 != 0);
            }
        }
        if (temp_r30 != NULL) {
            var_r7_3 = &temp_r30[temp_r24];
            var_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
            var_r4_5 = temp_r30;
            var_r3_6 = (u32) ((var_r7_3 + 3) - temp_r30) >> 2U;
            if (temp_r30 < var_r7_3) {
                temp_r0_9 = var_r3_6 >> 3U;
                var_ctr_8 = temp_r0_9;
                if (temp_r0_9 != 0) {
                    do {
                        M2C_FIELD(var_r5_3, M2C_UNK **, 0) = M2C_FIELD(var_r4_5, M2C_UNK **, 0);
                        M2C_FIELD(var_r5_3, s32 *, 4) = (s32) M2C_FIELD(var_r4_5, s32 *, 4);
                        M2C_FIELD(var_r5_3, s32 *, 8) = (s32) M2C_FIELD(var_r4_5, s32 *, 8);
                        M2C_FIELD(var_r5_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r4_5, s32 *, 0xC);
                        M2C_FIELD(var_r5_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r4_5, s32 *, 0x10);
                        M2C_FIELD(var_r5_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r4_5, s32 *, 0x14);
                        M2C_FIELD(var_r5_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r4_5, s32 *, 0x18);
                        temp_r0_10 = M2C_FIELD(var_r4_5, s32 *, 0x1C);
                        var_r4_5 += 0x20;
                        M2C_FIELD(var_r5_3, s32 *, 0x1C) = temp_r0_10;
                        var_r5_3 += 0x20;
                        var_ctr_8 -= 1;
                    } while (var_ctr_8 != 0);
                    var_r3_6 &= 7;
                    if (var_r3_6 != 0) {
                        goto block_83;
                    }
                } else {
block_83:
                    var_ctr_9 = var_r3_6;
                    do {
                        temp_r0_11 = *var_r4_5;
                        var_r4_5 += 4;
                        *var_r5_3 = temp_r0_11;
                        var_r5_3 += 4;
                        var_ctr_9 -= 1;
                    } while (var_ctr_9 != 0);
                }
            }
            temp_r4_4 = &temp_r30[M2C_FIELD(arg0, u32 *, 4)];
            var_r5_4 = M2C_FIELD(arg0, M2C_UNK **, 8) + ((temp_r24 * 4) + (arg2 * 4));
            var_r3_7 = (u32) ((temp_r4_4 + 3) - var_r7_3) >> 2U;
            if (var_r7_3 < temp_r4_4) {
                temp_r0_12 = var_r3_7 >> 3U;
                var_ctr_10 = temp_r0_12;
                if (temp_r0_12 != 0) {
                    do {
                        M2C_FIELD(var_r5_4, M2C_UNK **, 0) = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
                        M2C_FIELD(var_r5_4, s32 *, 4) = (s32) M2C_FIELD(var_r7_3, s32 *, 4);
                        M2C_FIELD(var_r5_4, s32 *, 8) = (s32) M2C_FIELD(var_r7_3, s32 *, 8);
                        M2C_FIELD(var_r5_4, s32 *, 0xC) = (s32) M2C_FIELD(var_r7_3, s32 *, 0xC);
                        M2C_FIELD(var_r5_4, s32 *, 0x10) = (s32) M2C_FIELD(var_r7_3, s32 *, 0x10);
                        M2C_FIELD(var_r5_4, s32 *, 0x14) = (s32) M2C_FIELD(var_r7_3, s32 *, 0x14);
                        M2C_FIELD(var_r5_4, s32 *, 0x18) = (s32) M2C_FIELD(var_r7_3, s32 *, 0x18);
                        temp_r0_13 = M2C_FIELD(var_r7_3, s32 *, 0x1C);
                        var_r7_3 += 0x20;
                        M2C_FIELD(var_r5_4, s32 *, 0x1C) = temp_r0_13;
                        var_r5_4 += 0x20;
                        var_ctr_10 -= 1;
                    } while (var_ctr_10 != 0);
                    var_r3_7 &= 7;
                    if (var_r3_7 != 0) {
                        goto block_89;
                    }
                } else {
block_89:
                    var_ctr_11 = var_r3_7;
                    do {
                        temp_r0_14 = *var_r7_3;
                        var_r7_3 += 4;
                        *var_r5_4 = temp_r0_14;
                        var_r5_4 += 4;
                        var_ctr_11 -= 1;
                    } while (var_ctr_11 != 0);
                }
            }
            if (temp_r30 != NULL) {
                temp_r3_3 = temp_r30 - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (temp_r30 >= (u32) lbl_8_bss_10) {
                    if (temp_r30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_98;
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    var_r6_4 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + var_r6_4)) {
                        lbl_8_bss_18 = (u32) temp_r3_3;
                        lbl_8_bss_1C += var_r6_4;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
                        lbl_8_bss_24[M2C_FIELD(temp_r3_3, u32 *, 8)] = temp_r3_3;
                    }
                } else {
block_98:
                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
            }
        }
        M2C_FIELD(arg0, u32 *, 4) = temp_r29;
        M2C_FIELD(arg0, u32 *, 0) = var_r28;
    }
}