#include "types.h"

extern M2C_UNK fn_8_3B7D8();           /* extern */
extern f32 fn_8_49ED0();                              /* extern */
extern M2C_UNK fn_8_4AA88();        /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern M2C_UNK memcpy();                      /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3EE14(void *arg0, M2C_UNK *arg1, u32 arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp68;
    u32 sp64;
    u32 sp60;
    u32 sp5C;
    u32 sp58;
    u32 sp54;
    u32 sp50;
    M2C_UNK sp4C;
    M2C_UNK sp48;
    M2C_UNK sp44;
    M2C_UNK sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    u8 sp30;
    u8 sp28;
    u8 sp20;
    u8 sp18;
    u8 sp10;
    u8 sp8;
    M2C_UNK **temp_r4_13;
    M2C_UNK **temp_r4_8;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4_14;
    M2C_UNK *temp_r4_9;
    M2C_UNK *var_r23;
    M2C_UNK *var_r25;
    M2C_UNK *var_r25_3;
    M2C_UNK *var_r25_5;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_3;
    M2C_UNK *var_r27;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r8_2;
    f32 temp_f1;
    s32 temp_cr0_eq;
    s32 temp_r25;
    s32 temp_r3;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r7;
    s32 var_r3_4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r7_2;
    s32 var_r8;
    u32 *var_r3_2;
    u32 *var_r3_3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r27;
    u32 temp_r27_2;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r4;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_r0;
    u32 var_r25_4;
    u32 var_r26_2;
    u32 var_r29;
    u8 *var_r24;
    u8 *var_r25_2;
    u8 *var_r30;

    var_r29 = arg2;
    var_r30 = arg3;
    if (var_r29 != 0) {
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
        temp_r26 = var_r6 + lbl_8_bss_1C;
        if (var_r29 <= temp_r26) {
            if ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r26 - var_r29)) {
                goto block_8;
            }
        } else {
block_8:
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = temp_r3_2 + var_r29;
        if (temp_r4 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
            var_r27 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r3_2 * 0xC);
            temp_r26_2 = (var_r27 - arg1) / 12;
            if (var_r29 > temp_r26_2) {
                var_r25 = var_r27;
loop_15:
                if (var_r29 > temp_r26_2) {
                    if (var_r25 != NULL) {
                        M2C_FIELD(var_r25, s32 *, 4) = (s32) M2C_FIELD(var_r30, s32 *, 4);
                        fn_8_3B7D8(&sp4C, var_r25);
                        temp_r4_2 = M2C_FIELD(var_r30, s32 *, 8);
                        sp30 = sp34;
                        fn_8_4AFDC(var_r25, temp_r4_2, temp_r4_2 + M2C_FIELD(var_r30, s32 *, 0), &sp4C, &sp30);
                    }
                    var_r25 += 0xC;
                    var_r29 -= 1;
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    goto loop_15;
                }
                var_r26 = arg1;
loop_20:
                if (var_r26 < var_r27) {
                    if (var_r25 != NULL) {
                        M2C_FIELD(var_r25, s32 *, 4) = (s32) M2C_FIELD(var_r26, s32 *, 4);
                        fn_8_3B7D8(&sp48, var_r25);
                        temp_r4_3 = M2C_FIELD(var_r26, s32 *, 8);
                        sp28 = sp2C;
                        fn_8_4AFDC(var_r25, temp_r4_3, temp_r4_3 + M2C_FIELD(var_r26, M2C_UNK **, 0), &sp48, &sp28);
                    }
                    var_r26 += 0xC;
                    var_r25 += 0xC;
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    goto loop_20;
                }
            } else {
                temp_r25 = var_r29 * 0xC;
                var_r23 = var_r27;
                var_r24 = var_r27 - temp_r25;
loop_26:
                if (var_r24 < var_r27) {
                    if (var_r23 != NULL) {
                        M2C_FIELD(var_r23, s32 *, 4) = (s32) M2C_FIELD(var_r24, s32 *, 4);
                        fn_8_3B7D8(&sp44, var_r23);
                        temp_r4_4 = M2C_FIELD(var_r24, s32 *, 8);
                        sp20 = sp24;
                        fn_8_4AFDC(var_r23, temp_r4_4, temp_r4_4 + M2C_FIELD(var_r24, s32 *, 0), &sp44, &sp20);
                    }
                    var_r24 += 0xC;
                    var_r23 += 0xC;
                    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                    goto loop_26;
                }
                temp_r4_5 = (temp_r26_2 - var_r29) * 0xC;
                if ((u32) (var_r27 - temp_r4_5) <= var_r30) {
                    if (var_r30 < var_r27) {
                        var_r30 += temp_r25;
                    }
                }
                var_r25_2 = arg1 + temp_r4_5;
loop_38:
                if (var_r25_2 > arg1) {
                    var_r27 -= 0xC;
                    sp50 = -1U;
                    temp_r0 = M2C_FIELD(var_r25_2, u32 *, -0xC);
                    var_r25_2 -= 0xC;
                    if (temp_r0 < 0U) {
                        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        abort();
                    }
                    temp_r4_6 = M2C_FIELD(var_r25_2, u32 *, 0);
                    var_r3_2 = &sp50;
                    sp54 = temp_r4_6;
                    if (temp_r4_6 < sp50) {
                        var_r3_2 = &sp54;
                    }
                    temp_r26_3 = *var_r3_2;
                    if (var_r27 == var_r25_2) {
                        fn_8_4B2A8(var_r27, 0, 0, 0, 0);
                        fn_8_4AA88(var_r27, temp_r26_3, 1);
                    } else {
                        fn_8_4AA88(var_r27, temp_r26_3, 0);
                        memcpy(M2C_FIELD(var_r27, s32 *, 8), M2C_FIELD(var_r25_2, s32 *, 8), temp_r26_3);
                    }
                    goto loop_38;
                }
            }
            var_r26_2 = var_r29;
            var_r25_3 = arg1;
loop_48:
            if (var_r26_2 != 0) {
                sp58 = -1U;
                if ((u32) M2C_FIELD(var_r30, u32 *, 0) < 0U) {
                    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    abort();
                }
                temp_r4_7 = M2C_FIELD(var_r30, u32 *, 0);
                var_r3_3 = &sp58;
                sp5C = temp_r4_7;
                if (temp_r4_7 < sp58) {
                    var_r3_3 = &sp5C;
                }
                temp_r27 = *var_r3_3;
                if (var_r25_3 == var_r30) {
                    fn_8_4B2A8(var_r25_3, 0, 0, 0, 0);
                    fn_8_4AA88(var_r25_3, temp_r27, 1);
                } else {
                    fn_8_4AA88(var_r25_3, temp_r27, 0);
                    memcpy(M2C_FIELD(var_r25_3, s32 *, 8), M2C_FIELD(var_r30, s32 *, 8), temp_r27);
                }
                var_r25_3 += 0xC;
                var_r26_2 -= 1;
                goto loop_48;
            }
            return;
        }
        var_r0 = 1;
        sp60 = 0;
        sp64 = 0;
        sp68 = NULL;
        temp_r3_3 = M2C_FIELD(arg0, u32 *, 0);
        if (temp_r3_3 != 0) {
            var_r0 = temp_r3_3;
        }
        var_r25_4 = var_r0;
loop_56:
        if (temp_r4 > var_r25_4) {
            if (var_r25_4 < (u32) (temp_r26 >> 1U)) {
                var_r25_4 *= 2;
            } else {
                var_r25_4 = temp_r26;
            }
            goto loop_56;
        }
        temp_r5 = var_r25_4 * 0xC;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r6_2 = NULL;
        } else {
            temp_r0_2 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0_2 == 0) {
                var_r3_4 = 0;
            } else {
                var_r3_4 = 0x1F - CLZ(temp_r0_2);
                if (var_r3_4 >= (s32) lbl_8_bss_34) {
                    var_r3_4 = -1;
                }
            }
            if (var_r3_4 != -1) {
                var_r4 = lbl_8_bss_24[var_r3_4];
                if (var_r4 != NULL) {
                    if (var_r4 >= (u32) lbl_8_bss_10) {
                        if (var_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                            goto block_67;
                        }
                        lbl_8_bss_24[var_r3_4] = *var_r4;
                        goto block_89;
                    }
block_67:
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r6_2 = NULL;
                } else {
                    goto block_69;
                }
            } else {
block_69:
                var_r4 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
                if (var_r3_4 == -1) {
                    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_3 = var_r7_2 + 0x10;
                if (temp_r0_3 > (u32) lbl_8_bss_1C) {
                    var_r8_2 = lbl_8_bss_28;
loop_84:
                    if (var_r8_2 != NULL) {
                        temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
                        temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_3;
                        if (temp_r6 == 0U) {
                            temp_r4_8 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            if (temp_r4_8 != NULL) {
                                *temp_r4_8 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            temp_r4_9 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            if (temp_r4_9 != NULL) {
                                M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_2) {
                                lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            var_r4 = (M2C_UNK *) var_r8_2;
                        } else if (temp_r6 > 0x10U) {
                            var_r4 = var_r8_2 + temp_r6;
                            M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_3);
                        } else {
                            var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            goto loop_84;
                        }
                    }
                    if (var_r8_2 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r6_2 = NULL;
                    } else {
                        goto block_89;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_3;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_3;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_89:
                    if (var_r3_4 == -1) {
                        M2C_FIELD(var_r4, u32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(var_r4, u32 *, 8) = (u32) var_r3_4;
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
        sp68 = var_r6_2;
        var_r26_3 = var_r6_2;
        sp60 = var_r25_4;
        temp_r3_4 = M2C_FIELD(arg0, M2C_UNK **, 8);
        var_r25_5 = temp_r3_4;
        temp_r27_2 = temp_r3_4 + (M2C_FIELD(arg0, u32 *, 4) * 0xC);
loop_99:
        if (var_r25_5 < arg1) {
            if (var_r26_3 != NULL) {
                M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r25_5, s32 *, 4);
                fn_8_3B7D8(&sp40, var_r26_3);
                temp_r4_10 = M2C_FIELD(var_r25_5, s32 *, 8);
                sp18 = sp1C;
                fn_8_4AFDC(var_r26_3, temp_r4_10, temp_r4_10 + M2C_FIELD(var_r25_5, M2C_UNK **, 0), &sp40, &sp18);
            }
            var_r25_5 += 0xC;
            var_r26_3 += 0xC;
            sp64 += 1;
            goto loop_99;
        }
loop_104:
        if (var_r29 != 0) {
            if (var_r26_3 != NULL) {
                M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r30, s32 *, 4);
                fn_8_3B7D8(&sp3C, var_r26_3);
                temp_r4_11 = M2C_FIELD(var_r30, s32 *, 8);
                sp10 = sp14;
                fn_8_4AFDC(var_r26_3, temp_r4_11, temp_r4_11 + M2C_FIELD(var_r30, s32 *, 0), &sp3C, &sp10);
            }
            var_r26_3 += 0xC;
            var_r29 -= 1;
            sp64 += 1;
            goto loop_104;
        }
loop_109:
        if (var_r25_5 < temp_r27_2) {
            if (var_r26_3 != NULL) {
                M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r25_5, s32 *, 4);
                fn_8_3B7D8(&sp38, var_r26_3);
                temp_r4_12 = M2C_FIELD(var_r25_5, s32 *, 8);
                sp8 = spC;
                fn_8_4AFDC(var_r26_3, temp_r4_12, temp_r4_12 + M2C_FIELD(var_r25_5, M2C_UNK **, 0), &sp38, &sp8);
            }
            var_r25_5 += 0xC;
            var_r26_3 += 0xC;
            sp64 += 1;
            goto loop_109;
        }
        if (&sp60 != arg0) {
            temp_r3_5 = sp60;
            sp60 = M2C_FIELD(arg0, u32 *, 0);
            M2C_FIELD(arg0, u32 *, 0) = temp_r3_5;
            temp_r3_6 = sp68;
            sp68 = M2C_FIELD(arg0, M2C_UNK **, 8);
            M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_6;
            temp_r3_7 = sp64;
            sp64 = M2C_FIELD(arg0, u32 *, 4);
            M2C_FIELD(arg0, u32 *, 4) = temp_r3_7;
        }
        temp_f1 = fn_8_49ED0(&sp60);
        temp_cr0_eq = sp68 == NULL;
        if (temp_cr0_eq == 0) {
            if (temp_cr0_eq == 0) {
                temp_r3_8 = sp68 - 0x10;
                if ((s32) temp_r3_8 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    return;
                }
                if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    return;
                }
                if (sp68 >= (u32) lbl_8_bss_10) {
                    if (sp68 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_120;
                    }
                    temp_r4_13 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    if (temp_r4_13 != NULL) {
                        *temp_r4_13 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r4_14 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    if (temp_r4_14 != NULL) {
                        M2C_FIELD(temp_r4_14, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                        lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_8, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_8 + var_r6_3)) {
                        lbl_8_bss_18 = (u32) temp_r3_8;
                        lbl_8_bss_1C += var_r6_3;
                        return;
                    }
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
                        }
                        M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_8;
                        return;
                    }
                    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
                    lbl_8_bss_24[M2C_FIELD(temp_r3_8, u32 *, 8)] = temp_r3_8;
                } else {
block_120:
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
            }
        }
    }
}