#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */

u32 fn_801658B0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0) {
    f32 *var_r4_2;
    f32 *var_r4_3;
    f32 *var_r4_5;
    f32 *var_r4_6;
    f32 *var_r5;
    f32 *var_r5_3;
    f32 *var_r6;
    f32 *var_r6_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_r0_13;
    f32 temp_r0_3;
    s32 temp_r0_12;
    s32 temp_r0_2;
    s32 var_r31;
    s32 var_r4;
    s32 var_r4_4;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r7_4;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_19;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_13;
    u32 var_ctr_14;
    u32 var_ctr_15;
    u32 var_ctr_16;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r3_3;
    u32 var_r3_4;
    u32 var_r3_5;
    u32 var_r3_6;
    u32 var_r3_7;
    u32 var_r3_8;
    u32 var_r5_2;
    u32 var_r6_2;
    u32 var_r6_4;
    u32 var_r8;
    u32 var_r8_2;
    u32 var_r9_2;
    u32 var_r9;

    u32 spC;
    u32 sp8;
    var_r31 = 4;
    if ((s32) (M2C_FIELD(arg0, u8 *, 0x66) & 3) == 3) {
        var_r31 = 2;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = fn_8017528C();
    fn_80175298(M2C_FIELD(arg4, M2C_UNK *, 0) + (M2C_FIELD(arg0, u8 *, 0x67) * (var_r31 * M2C_FIELD(arg0, u16 *, 0x64))));
    fn_801818A4();
    var_r5 = M2C_FIELD(arg0, f32 **, 0x60);
    var_r4 = M2C_FIELD(arg4, M2C_UNK *, 0);
    var_r3 = (u32) ((var_r31 * (M2C_FIELD(arg0, u16 *, 0x64) * 3)) + 3) >> 2U;
    if (var_r3 != 0) {
        temp_r0 = var_r3 >> 3U;
        *((s32 *) &var_ctr) = temp_r0;
        if (temp_r0 != 0) {
            do {
                M2C_FIELD(var_r4, s32 *, 0) = (s32) M2C_FIELD(var_r5, f32 *, 0);
                M2C_FIELD(var_r4, s32 *, 4) = (s32) M2C_FIELD(var_r5, s32 *, 4);
                M2C_FIELD(var_r4, s32 *, 8) = (s32) M2C_FIELD(var_r5, s32 *, 8);
                M2C_FIELD(var_r4, s32 *, 0xC) = (s32) M2C_FIELD(var_r5, s32 *, 0xC);
                M2C_FIELD(var_r4, s32 *, 0x10) = (s32) M2C_FIELD(var_r5, s32 *, 0x10);
                M2C_FIELD(var_r4, s32 *, 0x14) = (s32) M2C_FIELD(var_r5, s32 *, 0x14);
                M2C_FIELD(var_r4, s32 *, 0x18) = (s32) M2C_FIELD(var_r5, s32 *, 0x18);
                temp_r0_2 = M2C_FIELD(var_r5, s32 *, 0x1C);
                var_r5 += 0x20;
                M2C_FIELD(var_r4, s32 *, 0x1C) = temp_r0_2;
                var_r4 += 0x20;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r3 &= 7;
            if (var_r3 != 0) {
                goto block_6;
            }
        } else {
block_6:
            *((s32 *) &var_ctr_2) = var_r3;
            do {
                temp_r0_3 = *var_r5;
                var_r5 += 4;
                M2C_FIELD(var_r4, M2C_UNK *, 0) = temp_r0_3;
                var_r4 += 4;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    if (var_r31 == 2) {
        M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
        var_r5_2 = arg1;
loop_17:
        if ((s32) var_r5_2 != 0) {
            temp_r0_4 = M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67);
            var_r7 = M2C_FIELD(arg4, M2C_UNK *, 0);
            *((s32 *) &var_r3_2) = temp_r0_4;
            if (temp_r0_4 != 0) {
                temp_r0_5 = temp_r0_4 >> 2U;
                *((s32 *) &var_ctr_3) = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
                        M2C_FIELD(var_r7, s16 *, 0) = spC;
                        M2C_FIELD(var_r7, s16 *, 2) = spC;
                        M2C_FIELD(var_r7, s16 *, 4) = spC;
                        M2C_FIELD(var_r7, s16 *, 6) = spC;
                        var_r7 += 8;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r3_2 &= 3;
                    if (var_r3_2 != 0) {
                        goto block_14;
                    }
                } else {
block_14:
                    *((s32 *) &var_ctr_4) = var_r3_2;
                    do {
                        M2C_FIELD(var_r7, M2C_UNK *, 0) = spC;
                        var_r7 += 2;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
            }
            var_r5_2 -= 1;
            goto loop_17;
        }
    } else {
        *((s32 *) &var_r8) = arg3;
        var_r9 = arg2;
        var_r5_2 = arg1;
loop_27:
        if ((s32) var_r5_2 != 0) {
            temp_r0_6 = M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67);
            var_r6 = M2C_FIELD(arg0, f32 **, 0x60);
            var_r4_2 = M2C_FIELD(M2C_FIELD(var_r9, M2C_UNK *, 0), f32 **, 0x60);
            var_r7_2 = M2C_FIELD(arg4, M2C_UNK *, 0);
            var_r3_3 = temp_r0_6;
            if (temp_r0_6 != 0) {
                temp_r0_7 = temp_r0_6 >> 2U;
                var_ctr_5 = temp_r0_7;
                if (temp_r0_7 != 0) {
                    do {
                        M2C_FIELD(var_r7_2, f32 *, 0) = (f32) ((M2C_FIELD(var_r8, M2C_UNK *, 0) * (M2C_FIELD(var_r4_2, f32 *, 0) - M2C_FIELD(var_r6, f32 *, 0))) + M2C_FIELD(var_r7_2, f32 *, 0));
                        M2C_FIELD(var_r7_2, f32 *, 4) = (f32) ((M2C_FIELD(var_r8, M2C_UNK *, 0) * (M2C_FIELD(var_r4_2, f32 *, 4) - M2C_FIELD(var_r6, f32 *, 4))) + M2C_FIELD(var_r7_2, f32 *, 4));
                        M2C_FIELD(var_r7_2, f32 *, 8) = (f32) ((M2C_FIELD(var_r8, M2C_UNK *, 0) * (M2C_FIELD(var_r4_2, f32 *, 8) - M2C_FIELD(var_r6, f32 *, 8))) + M2C_FIELD(var_r7_2, f32 *, 8));
                        temp_f1 = M2C_FIELD(var_r4_2, f32 *, 0xC);
                        var_r4_2 += 0x10;
                        temp_f0 = M2C_FIELD(var_r6, f32 *, 0xC);
                        var_r6 += 0x10;
                        M2C_FIELD(var_r7_2, f32 *, 0xC) = (f32) ((M2C_FIELD(var_r8, M2C_UNK *, 0) * (temp_f1 - temp_f0)) + M2C_FIELD(var_r7_2, f32 *, 0xC));
                        var_r7_2 += 0x10;
                        var_ctr_5 -= 1;
                    } while (var_ctr_5 != 0);
                    var_r3_3 &= 3;
                    if (var_r3_3 != 0) {
                        goto block_24;
                    }
                } else {
block_24:
                    var_ctr_6 = var_r3_3;
                    do {
                        temp_f1_2 = *var_r4_2;
                        var_r4_2 += 4;
                        temp_f0_2 = *var_r6;
                        var_r6 += 4;
                        M2C_FIELD(var_r7_2, M2C_UNK *, 0) = (f32) ((M2C_FIELD(var_r8, M2C_UNK *, 0) * (temp_f1_2 - temp_f0_2)) + M2C_FIELD(var_r7_2, M2C_UNK *, 0));
                        var_r7_2 += 4;
                        var_ctr_6 -= 1;
                    } while (var_ctr_6 != 0);
                }
            }
            var_r5_2 -= 1;
            var_r9 += 4;
            var_r8 += 4;
            goto loop_27;
        }
        if (arg6 != 0) {
            var_r6_2 = arg6;
            var_r4_3 = M2C_FIELD(arg0, f32 **, 0x60);
            temp_r0_8 = M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67);
            var_r5_2 = (u32) M2C_FIELD(arg4, M2C_UNK *, 0);
            var_r3_4 = temp_r0_8;
            if (temp_r0_8 != 0) {
                temp_r0_9 = temp_r0_8 >> 3U;
                var_ctr_7 = temp_r0_9;
                if (temp_r0_9) {
                    do {
                        M2C_FIELD(var_r6_2, f32 *, 0) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0) - M2C_FIELD(var_r4_3, f32 *, 0));
                        M2C_FIELD(var_r6_2, f32 *, 4) = (f32) (M2C_FIELD(var_r5_2, f32 *, 4) - M2C_FIELD(var_r4_3, f32 *, 4));
                        M2C_FIELD(var_r6_2, f32 *, 8) = (f32) (M2C_FIELD(var_r5_2, f32 *, 8) - M2C_FIELD(var_r4_3, f32 *, 8));
                        M2C_FIELD(var_r6_2, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0xC) - M2C_FIELD(var_r4_3, f32 *, 0xC));
                        M2C_FIELD(var_r6_2, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x10) - M2C_FIELD(var_r4_3, f32 *, 0x10));
                        M2C_FIELD(var_r6_2, f32 *, 0x14) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x14) - M2C_FIELD(var_r4_3, f32 *, 0x14));
                        M2C_FIELD(var_r6_2, f32 *, 0x18) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x18) - M2C_FIELD(var_r4_3, f32 *, 0x18));
                        temp_f1_3 = M2C_FIELD(var_r5_2, f32 *, 0x1C);
                        var_r5_2 += 0x20;
                        temp_f0_3 = M2C_FIELD(var_r4_3, f32 *, 0x1C);
                        var_r4_3 += 0x20;
                        M2C_FIELD(var_r6_2, f32 *, 0x1C) = (f32) (temp_f1_3 - temp_f0_3);
                        var_r6_2 += 0x20;
                        var_ctr_7 -= 1;
                    } while (var_ctr_7 != 0);
                    var_r3_4 &= 7;
                    if (var_r3_4 != 0) {
                        goto block_33;
                    }
                } else {
block_33:
                    var_ctr_8 = var_r3_4;
                    do {
                        temp_f1_4 = M2C_FIELD(var_r5_2, M2C_UNK *, 0);
                        var_r5_2 += 4;
                        temp_f0_4 = *var_r4_3;
                        var_r4_3 += 4;
                        M2C_FIELD(var_r6_2, M2C_UNK *, 0) = (f32) (temp_f1_4 - temp_f0_4);
                        var_r6_2 += 4;
                        var_ctr_8 -= 1;
                    } while (var_ctr_8 != 0);
                }
            }
        }
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
        M2C_FIELD(arg5, M2C_UNK *, 0) = fn_8017528C();
        fn_80175298(M2C_FIELD(arg5, M2C_UNK *, 0) + (M2C_FIELD(arg0, u8 *, 0x6F) * (var_r31 * M2C_FIELD(arg0, u16 *, 0x6C))));
        fn_801818A4();
        var_r5_3 = M2C_FIELD(arg0, f32 **, 0x68);
        var_r4_4 = M2C_FIELD(arg5, M2C_UNK *, 0);
        temp_r0_10 = (u32) ((var_r31 * (M2C_FIELD(arg0, u16 *, 0x6C) * 3)) + 3) >> 2U;
        var_r3_5 = temp_r0_10;
        if (temp_r0_10) {
            temp_r0_11 = temp_r0_10 >> 3U;
            var_ctr_9 = temp_r0_11;
            if (temp_r0_11) {
                do {
                    M2C_FIELD(var_r4_4, s32 *, 0) = (s32) M2C_FIELD(var_r5_3, f32 *, 0);
                    M2C_FIELD(var_r4_4, s32 *, 4) = (s32) M2C_FIELD(var_r5_3, s32 *, 4);
                    M2C_FIELD(var_r4_4, s32 *, 8) = (s32) M2C_FIELD(var_r5_3, s32 *, 8);
                    M2C_FIELD(var_r4_4, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_3, s32 *, 0xC);
                    M2C_FIELD(var_r4_4, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x10);
                    M2C_FIELD(var_r4_4, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x14);
                    M2C_FIELD(var_r4_4, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x18);
                    temp_r0_12 = M2C_FIELD(var_r5_3, s32 *, 0x1C);
                    var_r5_3 += 0x20;
                    M2C_FIELD(var_r4_4, s32 *, 0x1C) = temp_r0_12;
                    var_r4_4 += 0x20;
                    var_ctr_9 -= 1;
                } while (var_ctr_9 != 0);
                var_r3_5 &= 7;
                if (var_r3_5 != 0) {
                    goto block_40;
                }
            } else {
block_40:
                var_ctr_10 = var_r3_5;
                do {
                    temp_r0_13 = *var_r5_3;
                    var_r5_3 += 4;
                    M2C_FIELD(var_r4_4, M2C_UNK *, 0) = temp_r0_13;
                    var_r4_4 += 4;
                    var_ctr_10 -= 1;
                } while (var_ctr_10 != 0);
            }
        }
        if (var_r31 == 2) {
            var_r5_2 = arg1;
loop_51:
            if ((s32) var_r5_2 != 0) {
                temp_r0_14 = M2C_FIELD(arg0, u16 *, 0x6C) * M2C_FIELD(arg0, u8 *, 0x6F);
                var_r7_3 = M2C_FIELD(arg5, M2C_UNK *, 0);
                var_r3_6 = temp_r0_14;
                if (temp_r0_14 != 0) {
                    temp_r0_15 = temp_r0_14 >> 2U;
                    var_ctr_11 = temp_r0_15;
                    if (temp_r0_15 != 0) {
                        do {
                            M2C_FIELD(var_r7_3, s16 *, 0) = sp8;
                            M2C_FIELD(var_r7_3, s16 *, 2) = sp8;
                            M2C_FIELD(var_r7_3, s16 *, 4) = sp8;
                            M2C_FIELD(var_r7_3, s16 *, 6) = sp8;
                            var_r7_3 += 8;
                            var_ctr_11 -= 1;
                        } while (var_ctr_11 != 0);
                        var_r3_6 &= 3;
                        if (var_r3_6 != 0) {
                            goto block_48;
                        }
                    } else {
block_48:
                        var_ctr_12 = var_r3_6;
                        do {
                            M2C_FIELD(var_r7_3, M2C_UNK *, 0) = sp8;
                            var_r7_3 += 2;
                            var_ctr_12 -= 1;
                        } while (var_ctr_12 != 0);
                    }
                }
                var_r5_2 -= 1;
                goto loop_51;
            }
        } else {
            var_r8_2 = arg3;
            var_r9_2 = arg2;
            var_r5_2 = arg1;
loop_61:
            if ((s32) var_r5_2 != 0) {
                temp_r0_16 = M2C_FIELD(arg0, u16 *, 0x6C) * M2C_FIELD(arg0, u8 *, 0x6F);
                var_r6_3 = M2C_FIELD(arg0, f32 **, 0x68);
                var_r4_5 = M2C_FIELD(M2C_FIELD(var_r9_2, M2C_UNK *, 0), f32 **, 0x68);
                var_r7_4 = M2C_FIELD(arg5, M2C_UNK *, 0);
                var_r3_7 = temp_r0_16;
                if (temp_r0_16 != 0) {
                    temp_r0_17 = temp_r0_16 >> 2U;
                    var_ctr_13 = temp_r0_17;
                    if (temp_r0_17 != 0) {
                        do {
                            M2C_FIELD(var_r7_4, f32 *, 0) = (f32) ((M2C_FIELD(var_r8_2, M2C_UNK *, 0) * (M2C_FIELD(var_r4_5, f32 *, 0) - M2C_FIELD(var_r6_3, f32 *, 0))) + M2C_FIELD(var_r7_4, f32 *, 0));
                            M2C_FIELD(var_r7_4, f32 *, 4) = (f32) ((M2C_FIELD(var_r8_2, M2C_UNK *, 0) * (M2C_FIELD(var_r4_5, f32 *, 4) - M2C_FIELD(var_r6_3, f32 *, 4))) + M2C_FIELD(var_r7_4, f32 *, 4));
                            M2C_FIELD(var_r7_4, f32 *, 8) = (f32) ((M2C_FIELD(var_r8_2, M2C_UNK *, 0) * (M2C_FIELD(var_r4_5, f32 *, 8) - M2C_FIELD(var_r6_3, f32 *, 8))) + M2C_FIELD(var_r7_4, f32 *, 8));
                            temp_f1_5 = M2C_FIELD(var_r4_5, f32 *, 0xC);
                            var_r4_5 += 0x10;
                            temp_f0_5 = M2C_FIELD(var_r6_3, f32 *, 0xC);
                            var_r6_3 += 0x10;
                            M2C_FIELD(var_r7_4, f32 *, 0xC) = (f32) ((M2C_FIELD(var_r8_2, M2C_UNK *, 0) * (temp_f1_5 - temp_f0_5)) + M2C_FIELD(var_r7_4, f32 *, 0xC));
                            var_r7_4 += 0x10;
                            var_ctr_13 -= 1;
                        } while (var_ctr_13 != 0);
                        var_r3_7 &= 3;
                        if (var_r3_7 != 0) {
                            goto block_58;
                        }
                    } else {
block_58:
                        var_ctr_14 = var_r3_7;
                        do {
                            temp_f1_6 = *var_r4_5;
                            var_r4_5 += 4;
                            temp_f0_6 = *var_r6_3;
                            var_r6_3 += 4;
                            M2C_FIELD(var_r7_4, M2C_UNK *, 0) = (f32) ((M2C_FIELD(var_r8_2, M2C_UNK *, 0) * (temp_f1_6 - temp_f0_6)) + M2C_FIELD(var_r7_4, M2C_UNK *, 0));
                            var_r7_4 += 4;
                            var_ctr_14 -= 1;
                        } while (var_ctr_14 != 0);
                    }
                }
                var_r5_2 -= 1;
                var_r9_2 += 4;
                var_r8_2 += 4;
                goto loop_61;
            }
            if (arg7 != 0) {
                var_r6_4 = arg7;
                var_r4_6 = M2C_FIELD(arg0, f32 **, 0x68);
                temp_r0_18 = M2C_FIELD(arg0, u16 *, 0x6C) * M2C_FIELD(arg0, u8 *, 0x6F);
                var_r5_2 = (u32) M2C_FIELD(arg5, M2C_UNK *, 0);
                var_r3_8 = temp_r0_18;
                if (temp_r0_18 != 0) {
                    temp_r0_19 = temp_r0_18 >> 3U;
                    var_ctr_15 = temp_r0_19;
                    if (temp_r0_19 != 0) {
                        do {
                            M2C_FIELD(var_r6_4, f32 *, 0) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0) - M2C_FIELD(var_r4_6, f32 *, 0));
                            M2C_FIELD(var_r6_4, f32 *, 4) = (f32) (M2C_FIELD(var_r5_2, f32 *, 4) - M2C_FIELD(var_r4_6, f32 *, 4));
                            M2C_FIELD(var_r6_4, f32 *, 8) = (f32) (M2C_FIELD(var_r5_2, f32 *, 8) - M2C_FIELD(var_r4_6, f32 *, 8));
                            M2C_FIELD(var_r6_4, f32 *, 0xC) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0xC) - M2C_FIELD(var_r4_6, f32 *, 0xC));
                            M2C_FIELD(var_r6_4, f32 *, 0x10) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x10) - M2C_FIELD(var_r4_6, f32 *, 0x10));
                            M2C_FIELD(var_r6_4, f32 *, 0x14) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x14) - M2C_FIELD(var_r4_6, f32 *, 0x14));
                            M2C_FIELD(var_r6_4, f32 *, 0x18) = (f32) (M2C_FIELD(var_r5_2, f32 *, 0x18) - M2C_FIELD(var_r4_6, f32 *, 0x18));
                            temp_f1_7 = M2C_FIELD(var_r5_2, f32 *, 0x1C);
                            var_r5_2 += 0x20;
                            temp_f0_7 = M2C_FIELD(var_r4_6, f32 *, 0x1C);
                            var_r4_6 += 0x20;
                            M2C_FIELD(var_r6_4, f32 *, 0x1C) = (f32) (temp_f1_7 - temp_f0_7);
                            var_r6_4 += 0x20;
                            var_ctr_15 -= 1;
                        } while (var_ctr_15 != 0);
                        var_r3_8 &= 7;
                        if (var_r3_8 != 0) {
                            goto block_67;
                        }
                    } else {
block_67:
                        var_ctr_16 = var_r3_8;
                        do {
                            temp_f1_8 = M2C_FIELD(var_r5_2, M2C_UNK *, 0);
                            var_r5_2 += 4;
                            temp_f0_8 = *var_r4_6;
                            var_r4_6 += 4;
                            M2C_FIELD(var_r6_4, M2C_UNK *, 0) = (f32) (temp_f1_8 - temp_f0_8);
                            var_r6_4 += 4;
                            var_ctr_16 -= 1;
                        } while (var_ctr_16 != 0);
                    }
                }
            }
        }
    }
    DCFlushRange((u32) M2C_FIELD(arg4, M2C_UNK *, 0), var_r31 * (M2C_FIELD(arg0, u16 *, 0x64) * 3), var_r5_2);
    return DCFlushRange((u32) M2C_FIELD(arg5, M2C_UNK *, 0), var_r31 * (M2C_FIELD(arg0, u16 *, 0x6C) * 3), M2C_ERROR(/* Read from unset register $r5 */));
}
