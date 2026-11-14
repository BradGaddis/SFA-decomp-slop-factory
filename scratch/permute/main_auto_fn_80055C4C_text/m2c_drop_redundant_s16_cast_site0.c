#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227B68;
extern f32 lbl_80385B08;
extern u32 lbl_80385D68;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879E8;
extern const f32 lbl_803879EC;
extern const f32 lbl_80387A08;
extern const f32 lbl_80387A0C;
extern const f32 lbl_80387A10;
extern const f32 lbl_80387A14;
extern const f32 lbl_80387A18;
extern f32 lbl_80387A1C;

extern f32 fn_8003C92C();
extern f32 fn_800469A8();
extern f32 fn_8015ECE4();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
u32 fn_80055C4C(u32 arg0) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f2;
    f32 var_f30;
    f32 var_f31;
    s16 temp_r3_4;
    s32 var_r25;
    s32 var_r26;
    u32 temp_r25;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    void *__restrict temp_r29;
    void *__restrict temp_r31;
    u8 *temp_r3;
    void *__restrict temp_r3_3;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    void *__restrict var_r27;
    void *__restrict var_r28;

  temp_r31 = temp_r3 + 0xF0;
     temp_r3 = M2C_FIELD(arg0, void **, 0x338);
    if ((u8) M2C_FIELD(temp_r3, u8 *, 0x161) != 0) {
        temp_r0 = M2C_FIELD(temp_r31, u8 *, 0x72);
        switch ((s32) temp_r0) {                    /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r31, f32 *, 0x74);
            M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(temp_r31, f32 *, 0x78);
            M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(temp_r31, f32 *, 0x7C);
            M2C_FIELD(temp_r31, f32 *, 0x80) = (f32) lbl_803879E4;
            M2C_FIELD(temp_r31, u8 *, 0x72) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x72) + 1);
            break;
        case 1:                                     /* switch 1 */
            M2C_FIELD(temp_r31, f32 *, 0x80) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x80) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(temp_r31, f32 *, 0x80) == lbl_803879EC) {
                M2C_FIELD(arg0, s8 *, 0x260) = 1;
                M2C_FIELD(temp_r31, u8 *, 0x72) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x72) + 1);
            }
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x334) = (f32) (M2C_FIELD(arg0, f32 *, 0x334) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x334) < lbl_803879E4) {
                M2C_FIELD(arg0, f32 *, 0x334) = (f32) lbl_803879E4;
                M2C_FIELD(arg0, s8 *, 0x156) = 0;
                M2C_FIELD(arg0, u8 *, 0x10C) = (u8) (M2C_FIELD(arg0, u8 *, 0x10C) | 1);
            }
            break;
        }
    } else {
        temp_r0_2 = M2C_FIELD(temp_r31, u8 *, 0x72);
        switch ((s32) temp_r0_2) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, u8 *, 0x10C) = (u8) (M2C_FIELD(arg0, u8 *, 0x10C) & ~1);
            M2C_FIELD(arg0, s8 *, 0x156) = 1;
            M2C_FIELD(temp_r31, u8 *, 0x70) = 1U;
            M2C_FIELD(temp_r31, u8 *, 0x72) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x72) + 1);
            /* fallthrough */
        case 1:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0x334) = (f32) (M2C_FIELD(arg0, f32 *, 0x334) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x334) == lbl_803879E8) {
                M2C_FIELD(arg0, f32 *, 0x334) = (f32) lbl_803879E8;
                M2C_FIELD(arg0, s8 *, 0x260) = 0;
                M2C_FIELD(temp_r31, u8 *, 0x72) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x72) + 1);
            }
            /* fallthrough */
        case 2:                                     /* switch 2 */
            if ((u8) M2C_FIELD(temp_r31, u8 *, 0x70) != 0) {
                temp_r3_2 = fn_800203E4(0x1000U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
                temp_f2 = M2C_FIELD(temp_r31, f32 *, 0x5C);
                temp_r25 = temp_r3_2 * 0x10;
                temp_ret = fn_8003C92C(temp_r3_2, temp_f2 * lbl_80387A08, temp_f2);
                temp_f1 = M2C_BITWISE(f32, temp_ret);
                temp_ret_2 = fn_8015F068(temp_r25, (u32) (u64) temp_ret, temp_f1);
                M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) ((temp_f1 * M2C_BITWISE(f32, temp_ret_2)) + M2C_FIELD(temp_r31, f32 *, 0x50));
                temp_f2_2 = M2C_FIELD(temp_r31, f32 *, 0x60);
                temp_ret_3 = fn_8003C92C(temp_ret_2, -temp_f2_2 * lbl_80387A08, temp_f2_2 * lbl_80387A08);
                temp_f1_2 = M2C_BITWISE(f32, temp_ret_3);
                M2C_FIELD(temp_r31, f32 *, 4) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x54) + temp_f1_2);
                M2C_FIELD(temp_r31, f32 *, 8) = (f32) ((temp_f1 * M2C_BITWISE(f32, fn_8015EFD0(temp_r25, (u32) (u64) temp_ret_3, temp_f1_2))) + M2C_FIELD(temp_r31, f32 *, 0x58));
                M2C_FIELD(temp_r31, u8 *, 0x70) = 0U;
                M2C_FIELD(temp_r31, void **, 0x84) = NULL;
            }
            M2C_FIELD(temp_r31, f32 *, 0x8C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x8C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(temp_r31, f32 *, 0x8C) == lbl_803879E4) {
                if ((void *) M2C_FIELD(temp_r31, void **, 0x84) != NULL) {
                    M2C_FIELD(temp_r31, u8 *, 0x70) = 1U;
                    M2C_FIELD(temp_r31, void **, 0x84) = NULL;
                    M2C_FIELD(temp_r31, f32 *, 0x8C) = (f32) lbl_80387A0C;
                } else {
                    temp_f29 = M2C_FIELD(temp_r31, f32 *, 0x60);
                    temp_f0 = M2C_FIELD(temp_r31, f32 *, 0x5C);
                    if ((u32) lbl_80385D68 == 0U) {
                        var_r28 = NULL;
                    } else {
                        var_f31 = lbl_80387A10;
                        var_r28 = NULL;
                        temp_f28 = temp_f0 * temp_f0;
                        var_r26 = 0;
                        *((s32 *) &var_f30) = var_f31;
                        var_r25 = 0;
                        var_r27 = NULL;
                        do {
                            temp_r4 = (void *)(lbl_80385D68 + var_r25);
                            temp_r29 = M2C_FIELD(temp_r4, void **, 0x38);
                            if (temp_r29 != NULL) {
                                if ((u32) M2C_FIELD(temp_r29, u32 *, 0) == (u32) M2C_FIELD(temp_r4, u32 *, 0x78)) {
                                    var_f2 = M2C_FIELD(temp_r31, f32 *, 0x54);
                                    temp_f1_3 = temp_f29 * lbl_80387A08;
                                    temp_f3 = M2C_FIELD(temp_r29, f32 *, 0x84);
                                    if ((temp_f3 > (var_f2 - temp_f1_3)) && (temp_f3 < (var_f2 + temp_f1_3)) && (temp_f1_4 = M2C_FIELD(temp_r29, f32 *, 0x88) - M2C_FIELD(temp_r31, f32 *, 0x58), var_f2 = M2C_FIELD(temp_r29, f32 *, 0x80) - M2C_FIELD(temp_r31, f32 *, 0x50), ((((var_f2 * var_f2) + (temp_f1_4 * temp_f1_4)) < temp_f28) != 0))) {
                                        var_r0 = 1U;
                                    } else {
                                        var_r0 = 0U;
                                    }
                                    if (var_r0 != 0U) {
                                        sp10 = M2C_FIELD(temp_r29, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x80);
                                        sp14 = M2C_FIELD(temp_r29, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x84);
                                        temp_f1_5 = M2C_FIELD(temp_r29, f32 *, 0x88);
                                        sp18 = temp_f1_5 - M2C_FIELD(arg0, f32 *, 0x88);
                                        temp_f1_6 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_5, var_f2, temp_f3, M2C_ERROR(/* Read from unset register $f4 */)));
                                        if ((var_f30 > temp_f1_6) != 0) {
                                            var_f31 = var_f30;
                                            var_r28 = var_r27;
                                            var_f30 = temp_f1_6;
                                            var_r27 = temp_r29;
                                        } else if (var_f31 > temp_f1_6) {
                                            var_f31 = temp_f1_6;
                                            var_r28 = temp_r29;
                                        }
                                    }
                                } else {
                                    M2C_FIELD(temp_r4, void **, 0x38) = NULL;
                                }
                            }
                            var_r26 += 1;
                            var_r25 += 4;
                        } while (var_r26 < 0x10);
                        if (var_r28 != NULL) {

                        } else if (var_r27 != NULL) {
                            var_r28 = var_r27;
                        } else {
                            var_r28 = NULL;
                        }
                    }
                    M2C_FIELD(temp_r31, void **, 0x84) = var_r28;
                    temp_r3_3 = M2C_FIELD(temp_r31, void **, 0x84);
                    if (temp_r3_3 != NULL) {
                        M2C_FIELD(temp_r31, u32 *, 0x88) = (u32) M2C_FIELD(temp_r3_3, u32 *, 0);
                        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x84), f32 *, 0x80);
                        M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x84), f32 *, 0x84);
                        M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x84), f32 *, 0x88);
                        M2C_FIELD(temp_r31, f32 *, 0x8C) = (f32) lbl_80387A14;
                    }
                }
            } else {
                temp_r4_2 = M2C_FIELD(temp_r31, void **, 0x84);
                if (temp_r4_2 != NULL) {
                    if ((u32) M2C_FIELD(temp_r4_2, u32 *, 0) == (u32) M2C_FIELD(temp_r31, u32 *, 0x88)) {
                        temp_f3_2 = M2C_FIELD(temp_r31, f32 *, 0x54);
                        temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x60) * lbl_80387A08;
                        temp_f4 = M2C_FIELD(temp_r4_2, f32 *, 0x84);
                        temp_f1_7 = M2C_FIELD(temp_r31, f32 *, 0x5C);
                        if ((temp_f4 > (temp_f3_2 - temp_f2_3)) && (temp_f4 < (temp_f3_2 + temp_f2_3)) && (temp_f2_4 = M2C_FIELD(temp_r4_2, f32 *, 0x88) - M2C_FIELD(temp_r31, f32 *, 0x58), temp_f3_3 = M2C_FIELD(temp_r4_2, f32 *, 0x80) - M2C_FIELD(temp_r31, f32 *, 0x50), ((((temp_f3_3 * temp_f3_3) + (temp_f2_4 * temp_f2_4)) < (temp_f1_7 * temp_f1_7)) != 0))) {
                            var_r0_2 = 1U;
                        } else {
                            var_r0_2 = 0U;
                        }
                        if (var_r0_2 != 0U) {
                            M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0x80);
                            M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x84), f32 *, 0x84);
                            M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x84), f32 *, 0x88);
                        } else {
                            M2C_FIELD(temp_r31, void **, 0x84) = NULL;
                        }
                    } else {
                        M2C_FIELD(temp_r31, void **, 0x84) = NULL;
                    }
                }
            }
            break;
        }
    }
    temp_f28_2 = M2C_FIELD(temp_r31, f32 *, 0x10);
    fn_800208FC(arg0, (u32) temp_r31, (u32) temp_r31, (u32) &sp8, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (sp8 < lbl_80387A18) {
        M2C_FIELD(temp_r31, u8 *, 0x70) = 1U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x71) == 0) {
        M2C_FIELD(temp_r31, f32 *, 0x68) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x68) - lbl_80385B08);
    }
    if (M2C_FIELD(temp_r31, f32 *, 0x68) < lbl_803879E4) {
        M2C_FIELD(temp_r31, f32 *, 0x68) = M2C_BITWISE(f32, fn_800469A8(arg0));
        temp_r3_4 = M2C_FIELD(temp_r31, s16 *, 0x64);
        M2C_FIELD(temp_r31, s16 *, 0x64) = (s16) (temp_r3_4 - 1);
        if (M2C_FIELD(temp_r31, s16 *, 0x64) <= 0) {
            M2C_FIELD(temp_r31, s16 *, 0x64) = 3;
            M2C_FIELD(temp_r31, f32 *, 0x68) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x68) + M2C_BITWISE(f32, fn_8003C92C((u32) temp_r3_4, lbl_80387A08, lbl_80387A0C)));
        }
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x71) == 0) {
        M2C_FIELD(temp_r31, f32 *, 0x6C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x6C) - lbl_80385B08);
    }
    var_f1 = M2C_FIELD(temp_r31, f32 *, 0x6C);
    if (var_f1 < lbl_803879E4) {
        var_f1 = M2C_BITWISE(f32, fn_8003C92C(fn_80045AA8(arg0, (s16) (u16) M2C_FIELD(arg0, s32 *, 0x98) > 0), lbl_80387A0C, lbl_80387A1C));
        M2C_FIELD(temp_r31, f32 *, 0x6C) = var_f1;
    }
    if (temp_f28_2 > M2C_FIELD(temp_r31, f32 *, 0x10)) {
        fn_8004A6E8(arg0, -1U, var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        var_r3 = fn_800482C4(arg0, 1U);
    } else {
        fn_8004A6E8(arg0, 1U, var_f1, M2C_ERROR(/* Read from unset register $f2 */));
        var_r3 = fn_800482C4(arg0, 0U);
    }
    if (M2C_FIELD(arg0, f32 *, 0x334) > lbl_803879E4) {
        var_r3 = fn_800FE83C(M2C_FIELD(arg0, u32 *, 0x94), (u32) *((u8 *)&lbl_80227B68 + (M2C_FIELD(arg0, u8 *, 0x2B0) * 2)), M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
        if ((u8) M2C_FIELD(arg0, u8 *, 0x2B2) != 0) {
            var_r3 = fn_8010B150(arg0 + 0x80, (s32) M2C_FIELD(arg0, u8 *, 0x2B1));
        }
    }
    return var_r3;
}
