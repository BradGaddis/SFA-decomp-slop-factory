#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CD98;
__declspec(section ".data") extern f64 lbl_8021CDA8;
extern const f64 lbl_8038B538;
extern const f64 lbl_8038B540;
extern const f64 lbl_8038B548;
extern f64 lbl_8038B550;
extern f64 lbl_8038B558;
extern const f64 lbl_8038B560;
extern const f64 lbl_8038B568;

u32 fn_801FE13C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, M2C_UNK arg_sp0) {
    f64 sp198;
    f64 sp100;
    f64 spF8;
    f64 sp58;
    f32 temp_f1_7;
    f64 *var_r4_10;
    f64 *var_r4_11;
    f64 *var_r4_12;
    f64 *var_r4_13;
    f64 *var_r4_3;
    f64 *var_r4_7;
    f64 *var_r4_8;
    f64 *var_r4_9;
    f64 *var_r5;
    f64 *var_r5_2;
    f64 *var_r5_3;
    f64 *var_r5_5;
    f64 *var_r5_7;
    f64 *var_r6_5;
    f64 *var_r7_2;
    f64 temp_f0;
    f64 temp_f0_10;
    f64 temp_f0_11;
    f64 temp_f0_12;
    f64 temp_f0_13;
    f64 temp_f0_14;
    f64 temp_f0_15;
    f64 temp_f0_16;
    f64 temp_f0_17;
    f64 temp_f0_18;
    f64 temp_f0_19;
    f64 temp_f0_20;
    f64 temp_f0_21;
    f64 temp_f0_22;
    f64 temp_f0_23;
    f64 temp_f0_24;
    f64 temp_f0_25;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f0_4;
    f64 temp_f0_5;
    f64 temp_f0_6;
    f64 temp_f0_7;
    f64 temp_f0_8;
    f64 temp_f0_9;
    f64 temp_f1;
    f64 temp_f1_10;
    f64 temp_f1_11;
    f64 temp_f1_12;
    f64 temp_f1_13;
    f64 temp_f1_14;
    f64 temp_f1_15;
    f64 temp_f1_16;
    f64 temp_f1_17;
    f64 temp_f1_18;
    f64 temp_f1_19;
    f64 temp_f1_20;
    f64 temp_f1_21;
    f64 temp_f1_22;
    f64 temp_f1_23;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_8;
    f64 temp_f1_9;
    f64 temp_f25;
    f64 temp_f26;
    f64 temp_f28;
    f64 temp_f29;
    f64 temp_f2;
    f64 temp_f2_10;
    f64 temp_f2_11;
    f64 temp_f2_12;
    f64 temp_f2_13;
    f64 temp_f2_14;
    f64 temp_f2_15;
    f64 temp_f2_16;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    f64 temp_f2_5;
    f64 temp_f2_6;
    f64 temp_f2_7;
    f64 temp_f2_8;
    f64 temp_f2_9;
    f64 temp_f30;
    f64 temp_f31;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    f64 temp_f3_4;
    f64 temp_f3_5;
    f64 temp_f3_6;
    f64 temp_f3_7;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 temp_f5;
    f64 temp_f6;
    f64 var_f0;
    f64 var_f1;
    f64 var_f1_2;
    f64 var_f1_3;
    f64 var_f1_4;
    f64 var_f25;
    f64 var_f2;
    f64 var_f2_2;
    f64 var_f3;
    f64 var_f4;
    f64 var_f4_2;
    f64 var_f6;
    s32 *var_r3_3;
    s32 *var_r4;
    s32 *var_r4_4;
    s32 *var_r4_5;
    s32 *var_r6_3;
    s32 *var_r6_4;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r11;
    s32 temp_r18;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_ctr_10;
    s32 var_ctr_13;
    s32 var_ctr_19;
    s32 var_ctr_21;
    s32 var_ctr_3;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_r0;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r25;
    s32 var_r27;
    s32 var_r31;
    s32 var_r3;
    s32 var_r3_7;
    s32 var_r5_4;
    s32 var_r5_6;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_ret;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_14;
    u32 var_ctr_15;
    u32 var_ctr_16;
    u32 var_ctr_17;
    u32 var_ctr_18;
    u32 var_ctr_20;
    u32 var_ctr_22;
    u32 var_ctr_23;
    u32 var_ctr_24;
    u32 var_ctr_25;
    u32 var_ctr_2;
    u32 var_ctr_4;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u32 var_r26;
    u32 var_r29;
    u32 var_r3_2;
    u32 var_r3_4;
    u32 var_r3_5;
    u32 var_r3_6;
    u32 var_r3_8;
    u32 var_r3_9;
    u32 var_r4_2;
    u32 var_r4_6;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u8 *sp8;
    temp_r28 = *((u8 *)&lbl_8021CD98 + (arg4 * 4));
    temp_r30 = arg3 - 1;
    var_r29 = (arg2 - 3) / 24;
    if (var_r29 < 0) {
        var_r29 = 0;
    }
    temp_r7 = temp_r30 + temp_r28;
    var_r6 = var_r29 - temp_r30;
    var_r26 = arg2 - ((var_r29 + 1) * 0x18);
    var_r4 = (int *) (arg5 + (var_r6 * 4));
    var_r5 = &sp198;
    var_ctr = temp_r7 + 1;
    if (temp_r7 >= 0) {
        do {
            if (var_r6 < 0) {
                var_f0 = lbl_8038B538;
            } else {
                var_f0 = (f64) *var_r4;
            }
            *var_r5 = var_f0;
            var_r5 += 8;
            var_r4 += 4;
            var_r6 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    var_r5_2 = &sp58;
    var_r7 = 0;
loop_15:
    if (var_r7 <= temp_r28) {
        var_f4 = lbl_8038B538;
        var_r6_2 = 0;
        if (temp_r30 >= 0) {
            temp_r9 = temp_r30 - 8;
            if ((s32) (temp_r30 + 1) > 8) {
                var_r4_2 = arg0;
                temp_r0 = temp_r30 + var_r7;
                var_ctr_2 = (u32) (temp_r9 + 8) >> 3U;
                if (temp_r9 >= 0) {
                    do {
                        temp_f4 = (M2C_FIELD(var_r4_2, f64 *, 0x28) * (&sp198)[temp_r0 - (var_r6_2 + 5)]) + ((M2C_FIELD(var_r4_2, f64 *, 0x20) * (&sp198)[temp_r0 - (var_r6_2 + 4)]) + ((M2C_FIELD(var_r4_2, f64 *, 0x18) * (&sp198)[temp_r0 - (var_r6_2 + 3)]) + ((M2C_FIELD(var_r4_2, f64 *, 0x10) * (&sp198)[temp_r0 - (var_r6_2 + 2)]) + ((M2C_FIELD(var_r4_2, f64 *, 8) * (&sp198)[temp_r0 - (var_r6_2 + 1)]) + ((M2C_FIELD(var_r4_2, f64 *, 0) * (&sp198)[temp_r0 - var_r6_2]) + var_f4)))));
                        temp_r8 = (temp_r0 - (var_r6_2 + 7)) * 8;
                        temp_f2 = (&sp198)[temp_r0 - (var_r6_2 + 6)];
                        var_r6_2 += 8;
                        temp_f1 = M2C_FIELD(var_r4_2, f64 *, 0x38);
                        temp_f4_2 = (M2C_FIELD(var_r4_2, f64 *, 0x30) * temp_f2) + temp_f4;
                        var_r4_2 += 0x40;
                        var_f4 = (temp_f1 * *(&sp198 + temp_r8)) + temp_f4_2;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            var_r4_3 = (double *) (arg0 + (var_r6_2 * 8));
            var_ctr_3 = (temp_r30 + 1) - var_r6_2;
            if (var_r6_2 <= temp_r30) {
                do {
                    temp_f1_2 = *var_r4_3;
                    var_r4_3 += 8;
                    temp_f0 = (&sp198)[(temp_r30 + var_r7) - var_r6_2];
                    var_r6_2 += 1;
                    var_f4 += temp_f1_2 * temp_f0;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
            }
        }
        *var_r5_2 = var_f4;
        var_r5_2 += 8;
        var_r7 += 1;
        goto loop_15;
    }
    temp_r18 = 0x18 - var_r26;
    temp_f26 = lbl_8038B540;
    temp_f28 = lbl_8038B548;
    var_r31 = temp_r28;
    temp_f29 = lbl_8038B558;
    temp_f30 = lbl_8038B550;
    temp_f31 = lbl_8038B538;
loop_17:
    var_r5_3 = &(&sp58)[var_r31];
    var_f1 = *var_r5_3;
    var_r4_4 = (int *) (&sp8[0]);
    var_r3 = var_r31;
    if (var_r31 > 0) {
        temp_r0_2 = (u32) var_r31 >> 1U;
        var_ctr_4 = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                temp_f3 = (f64) (s32) (temp_f26 * var_f1);
                temp_f1_3 = temp_f3 + M2C_FIELD(var_r5_3, f64 *, -8);
                temp_f0_2 = M2C_FIELD(var_r5_3, f64 *, -0x10);
                var_r5_3 -= 0x10;
                M2C_FIELD(var_r4_4, s32 *, 0) = (s32) -((temp_f28 * temp_f3) - var_f1);
                temp_f3_2 = (f64) (s32) (temp_f26 * temp_f1_3);
                var_f1 = temp_f3_2 + temp_f0_2;
                M2C_FIELD(var_r4_4, s32 *, 4) = (s32) -((temp_f28 * temp_f3_2) - temp_f1_3);
                var_r4_4 += 8;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
            var_r3 &= 1;
            if (var_r3 != 0) {
                goto block_21;
            }
        } else {
block_21:
            var_ctr_5 = var_r3;
            do {
                temp_f0_3 = M2C_FIELD(var_r5_3, f64 *, -8);
                var_r5_3 -= 8;
                temp_f3_3 = (f64) (s32) (temp_f26 * var_f1);
                temp_f2_2 = -((temp_f28 * temp_f3_3) - var_f1);
                var_f1 = temp_f3_3 + temp_f0_3;
                *var_r4_4 = (s32) temp_f2_2;
                var_r4_4 += 4;
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
        }
    }
    temp_ret = fn_801FF870(var_r26, (f32) var_f1);
    temp_f1_4 = (*( f64 *)(void *)&(temp_ret));
    __m2c_bw1 = (fn_801FF69C(temp_ret, (u32) (u64) temp_ret, (f32) (temp_f29 * temp_f1_4)));
    temp_f25 = -((temp_f30 * (*( f64 *)(void *)&__m2c_bw1)) - temp_f1_4);
    var_r25 = 0;
    var_r27 = (s32) temp_f25;
    var_f25 = temp_f25 - (f64) var_r27;
    if ((s32) var_r26 > 0) {
        temp_r3 = M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4);
        temp_r6 = temp_r3 >> temp_r18;
        var_r27 += temp_r6;
        M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) = (s32) (temp_r3 - (temp_r6 << temp_r18));
        var_r25 = (s32) M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) >> (0x17 - var_r26);
    } else if ((s32) var_r26 == 0) {
        var_r25 = (s32) M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) >> 0x17;
    } else if ((f32) var_f25 >= (f32) lbl_8038B560) {
        var_r25 = 2;
    }
    if (var_r25 > 0) {
        var_r6_3 = (int *) (&sp8[0]);
        var_r0 = 0;
        var_ctr_6 = var_r31;
        var_r27 += 1;
        if (var_r31 > 0) {
            do {
                temp_r3_2 = *var_r6_3;
                if (var_r0 == 0) {
                    if (temp_r3_2 != 0) {
                        var_r0 = 1;
                        *var_r6_3 = 0x01000000 - temp_r3_2;
                    }
                } else {
                    *var_r6_3 = 0xFFFFFF - temp_r3_2;
                }
                var_r6_3 += 4;
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
        switch ((s32) var_r26) {                    /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) = (s32) (M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) & 0x7FFFFF);
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) = (s32) (M2C_FIELD(&(&sp8[0])[var_r31], s32 *, -4) & 0x3FFFFF);
            break;
        }
        if (var_r25 == 2) {
            var_f25 = lbl_8038B568 - var_f25;
            if (var_r0 != 0) {
                __m2c_bw2 = (fn_801FF870(var_r26, (f32) lbl_8038B568));
                var_f25 -= (*( f64 *)(void *)&__m2c_bw2);
            }
        }
    }
    if ((f32) temp_f31 == (f32) var_f25) {
        temp_r3_3 = var_r31 - 1;
        var_r5_4 = 0;
        var_r4_5 = (int *) (&(&sp8[0])[temp_r3_3]);
        var_r3_2 = (temp_r3_3 + 1) - temp_r28;
        if (temp_r3_3 >= temp_r28) {
            temp_r0_3 = var_r3_2 >> 3U;
            var_ctr_7 = temp_r0_3;
            if (temp_r0_3 != 0) {
                do {
                    temp_r5 = var_r5_4 | M2C_FIELD(var_r4_5, s32 *, 0) | M2C_FIELD(var_r4_5, s32 *, -4) | M2C_FIELD(var_r4_5, s32 *, -8) | M2C_FIELD(var_r4_5, s32 *, -0xC) | M2C_FIELD(var_r4_5, s32 *, -0x10) | M2C_FIELD(var_r4_5, s32 *, -0x14) | M2C_FIELD(var_r4_5, s32 *, -0x18);
                    temp_r0_4 = M2C_FIELD(var_r4_5, s32 *, -0x1C);
                    var_r4_5 -= 0x20;
                    var_r5_4 = temp_r5 | temp_r0_4;
                    var_ctr_7 -= 1;
                } while (var_ctr_7 != 0);
                var_r3_2 &= 7;
                if (var_r3_2 != 0) {
                    goto block_51;
                }
            } else {
block_51:
                var_ctr_8 = var_r3_2;
                do {
                    temp_r0_5 = *var_r4_5;
                    var_r4_5 -= 4;
                    var_r5_4 |= temp_r0_5;
                    var_ctr_8 -= 1;
                } while (var_ctr_8 != 0);
            }
        }
        if (var_r5_4 == 0) {
            var_r10 = 1;
loop_56:
            if ((s32) (&sp8[0])[temp_r28 - var_r10] == 0) {
                var_r10 += 1;
                goto loop_56;
            }
            var_r9 = var_r31 + 1;
            var_r5_5 = &(&sp58)[var_r9];
loop_65:
            if (var_r9 <= (s32) (var_r31 + var_r10)) {
                temp_r7_2 = temp_r30 + var_r9;
                var_f4_2 = lbl_8038B538;
                var_r8 = 0;
                (&sp198)[temp_r7_2] = (f64) M2C_FIELD(arg5 + ((var_r29 + var_r9) * 4), M2C_UNK *, 0);
                if (temp_r30 >= 0) {
                    temp_r11 = temp_r30 - 8;
                    if ((s32) (temp_r30 + 1) > 8) {
                        var_r4_6 = arg0;
                        var_ctr_9 = (u32) (temp_r11 + 8) >> 3U;
                        if (temp_r11 >= 0) {
                            do {
                                temp_f3_4 = M2C_FIELD(var_r4_6, f64 *, 0x30);
                                temp_f2_3 = (&sp198)[temp_r7_2 - (var_r8 + 6)];
                                temp_f4_3 = (M2C_FIELD(var_r4_6, f64 *, 0x28) * (&sp198)[temp_r7_2 - (var_r8 + 5)]) + ((M2C_FIELD(var_r4_6, f64 *, 0x20) * (&sp198)[temp_r7_2 - (var_r8 + 4)]) + ((M2C_FIELD(var_r4_6, f64 *, 0x18) * (&sp198)[temp_r7_2 - (var_r8 + 3)]) + ((M2C_FIELD(var_r4_6, f64 *, 0x10) * (&sp198)[temp_r7_2 - (var_r8 + 2)]) + ((M2C_FIELD(var_r4_6, f64 *, 8) * (&sp198)[temp_r7_2 - (var_r8 + 1)]) + ((M2C_FIELD(var_r4_6, f64 *, 0) * (&sp198)[temp_r7_2 - var_r8]) + var_f4_2)))));
                                temp_f1_5 = M2C_FIELD(var_r4_6, f64 *, 0x38);
                                temp_f0_4 = (&sp198)[temp_r7_2 - (var_r8 + 7)];
                                var_r4_6 += 0x40;
                                var_r8 += 8;
                                var_f4_2 = (temp_f1_5 * temp_f0_4) + ((temp_f3_4 * temp_f2_3) + temp_f4_3);
                                var_ctr_9 -= 1;
                            } while (var_ctr_9 != 0);
                        }
                    }
                    var_r4_7 = (double *) (arg0 + (var_r8 * 8));
                    var_ctr_10 = (temp_r30 + 1) - var_r8;
                    if (var_r8 <= temp_r30) {
                        do {
                            temp_f1_6 = *var_r4_7;
                            var_r4_7 += 8;
                            temp_f0_5 = (&sp198)[temp_r7_2 - var_r8];
                            var_r8 += 1;
                            var_f4_2 += temp_f1_6 * temp_f0_5;
                            var_ctr_10 -= 1;
                        } while (var_ctr_10 != 0);
                    }
                }
                *var_r5_5 = var_f4_2;
                var_r5_5 += 8;
                var_r9 += 1;
                goto loop_65;
            }
            var_r31 += var_r10;
            goto loop_17;
        }
    }
    if ((f32) lbl_8038B538 == (f32) var_f25) {
        var_r31 -= 1;
        var_r26 -= 0x18;
        var_r3_3 = (int *) (&(&sp8[0])[var_r31]);
loop_70:
        if ((s32) *var_r3_3 == 0) {
            var_r3_3 -= 4;
            var_r31 -= 1;
            var_r26 -= 0x18;
            goto loop_70;
        }
    } else {
        __m2c_bw3 = (fn_801FF870((u32) -(s32) var_r26, (f32) var_f25));
        temp_f1_7 = (*( f32 *)(void *)&__m2c_bw3);
        if (temp_f1_7 >= (f32) lbl_8038B548) {
            temp_r5_2 = var_r31 * 4;
            var_r31 += 1;
            var_r26 += 0x18;
            temp_f0_6 = (f64) (s32) (lbl_8038B540 * (f64) temp_f1_7);
            *(&sp8[0] + temp_r5_2) = (s32) -((lbl_8038B548 * temp_f0_6) - (f64) temp_f1_7);
            (&sp8[0])[var_r31] = (s32) temp_f0_6;
        } else {
            (&sp8[0])[var_r31] = (s32) temp_f1_7;
        }
    }
    __m2c_bw4 = (fn_801FF870(var_r26, (f32) lbl_8038B568));
    var_f1_2 = (*( f64 *)(void *)&__m2c_bw4);
    var_r6_4 = (int *) (&(&sp8[0])[var_r31]);
    var_r7_2 = &(&sp58)[var_r31];
    var_r3_4 = var_r31 + 1;
    if (var_r31 >= 0) {
        temp_r0_6 = var_r3_4 >> 2U;
        var_ctr_11 = temp_r0_6;
        if (temp_r0_6 != 0) {
            do {
                temp_r5_3 = M2C_FIELD(var_r6_4, s32 *, -4);
                temp_r5_4 = M2C_FIELD(var_r6_4, s32 *, -8);
                temp_f3_5 = (f64) M2C_FIELD(var_r6_4, s32 *, 0);
                temp_r5_5 = M2C_FIELD(var_r6_4, s32 *, -0xC);
                var_r6_4 -= 0x10;
                temp_f1_8 = var_f1_2 * lbl_8038B540;
                M2C_FIELD(var_r7_2, f64 *, 0) = var_f1_2 * temp_f3_5;
                temp_f1_9 = temp_f1_8 * lbl_8038B540;
                M2C_FIELD(var_r7_2, f64 *, -8) = (f64) (temp_f1_8 * (f64) temp_r5_3);
                temp_f1_10 = temp_f1_9 * lbl_8038B540;
                M2C_FIELD(var_r7_2, f64 *, -0x10) = (f64) (temp_f1_9 * (f64) temp_r5_4);
                var_f1_2 = temp_f1_10 * lbl_8038B540;
                M2C_FIELD(var_r7_2, f64 *, -0x18) = (f64) (temp_f1_10 * (f64) temp_r5_5);
                var_r7_2 -= 0x20;
                var_ctr_11 -= 1;
            } while (var_ctr_11 != 0);
            var_r3_4 &= 3;
            if (var_r3_4 != 0) {
                goto block_79;
            }
        } else {
block_79:
            var_ctr_12 = var_r3_4;
            do {
                temp_r5_6 = *var_r6_4;
                var_r6_4 -= 4;
                temp_f2_4 = var_f1_2 * (f64) temp_r5_6;
                var_f1_2 *= lbl_8038B540;
                *var_r7_2 = temp_f2_4;
                var_r7_2 -= 8;
                var_ctr_12 -= 1;
            } while (var_ctr_12 != 0);
        }
    }
    var_r9_2 = var_r31;
    var_ctr_13 = var_r31 + 1;
    if (var_r31 >= 0) {
        do {
            var_f2 = lbl_8038B538;
            var_r6_5 = &lbl_8021CDA8;
            temp_r7_3 = var_r31 - var_r9_2;
            var_r10_2 = 0;
loop_84:
            if ((var_r10_2 <= temp_r28) && (var_r10_2 <= temp_r7_3)) {
                temp_f1_11 = *var_r6_5;
                var_r6_5 += 8;
                temp_f0_7 = (&sp58)[var_r9_2 + var_r10_2];
                var_r10_2 += 1;
                var_f2 += temp_f1_11 * temp_f0_7;
                goto loop_84;
            }
            var_r9_2 -= 1;
            (&spF8)[temp_r7_3] = var_f2;
            var_ctr_13 -= 1;
        } while (var_ctr_13 != 0);
    }
    switch ((s32) arg4) {                           /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        var_f1_3 = lbl_8038B538;
        var_r4_8 = &(&spF8)[var_r31];
        var_r3_5 = var_r31 + 1;
        if (var_r31 >= 0) {
            temp_r0_7 = var_r3_5 >> 3U;
            var_ctr_14 = temp_r0_7;
            if (temp_r0_7 != 0) {
                do {
                    temp_f1_12 = var_f1_3 + M2C_FIELD(var_r4_8, f64 *, 0) + M2C_FIELD(var_r4_8, f64 *, -8) + M2C_FIELD(var_r4_8, f64 *, -0x10) + M2C_FIELD(var_r4_8, f64 *, -0x18) + M2C_FIELD(var_r4_8, f64 *, -0x20) + M2C_FIELD(var_r4_8, f64 *, -0x28) + M2C_FIELD(var_r4_8, f64 *, -0x30);
                    temp_f0_8 = M2C_FIELD(var_r4_8, f64 *, -0x38);
                    var_r4_8 -= 0x40;
                    var_f1_3 = temp_f1_12 + temp_f0_8;
                    var_ctr_14 -= 1;
                } while (var_ctr_14 != 0);
                var_r3_5 &= 7;
                if (var_r3_5 != 0) {
                    goto block_96;
                }
            } else {
block_96:
                var_ctr_15 = var_r3_5;
                do {
                    temp_f0_9 = *var_r4_8;
                    var_r4_8 -= 8;
                    var_f1_3 += temp_f0_9;
                    var_ctr_15 -= 1;
                } while (var_ctr_15 != 0);
            }
        }
        if (var_r25 == 0) {

        } else {
            var_f1_3 = -var_f1_3;
        }
        M2C_FIELD(arg1, f64 *, 0) = var_f1_3;
        break;
    default:                                        /* switch 2 */
        var_f2_2 = lbl_8038B538;
        var_r4_9 = &(&spF8)[var_r31];
        var_r3_6 = var_r31 + 1;
        if (var_r31 >= 0) {
            temp_r0_8 = var_r3_6 >> 3U;
            var_ctr_16 = temp_r0_8;
            if (temp_r0_8 != 0) {
                do {
                    temp_f2_5 = var_f2_2 + M2C_FIELD(var_r4_9, f64 *, 0) + M2C_FIELD(var_r4_9, f64 *, -8) + M2C_FIELD(var_r4_9, f64 *, -0x10) + M2C_FIELD(var_r4_9, f64 *, -0x18) + M2C_FIELD(var_r4_9, f64 *, -0x20) + M2C_FIELD(var_r4_9, f64 *, -0x28) + M2C_FIELD(var_r4_9, f64 *, -0x30);
                    temp_f0_10 = M2C_FIELD(var_r4_9, f64 *, -0x38);
                    var_r4_9 -= 0x40;
                    var_f2_2 = temp_f2_5 + temp_f0_10;
                    var_ctr_16 -= 1;
                } while (var_ctr_16 != 0);
                var_r3_6 &= 7;
                if (var_r3_6 != 0) {
                    goto block_106;
                }
            } else {
block_106:
                var_ctr_17 = var_r3_6;
                do {
                    temp_f0_11 = *var_r4_9;
                    var_r4_9 -= 8;
                    var_f2_2 += temp_f0_11;
                    var_ctr_17 -= 1;
                } while (var_ctr_17 != 0);
            }
        }
        if (var_r25 == 0) {
            var_f1_4 = var_f2_2;
        } else {
            var_f1_4 = -var_f2_2;
        }
        M2C_FIELD(arg1, f64 *, 0) = var_f1_4;
        var_r5_6 = 1;
        var_f6 = spF8 - var_f2_2;
        if (var_r31 >= 1) {
            temp_r3_4 = var_r31 - 8;
            if (var_r31 > 8) {
                var_r4_10 = &sp100;
                var_ctr_18 = (u32) (temp_r3_4 + 7) >> 3U;
                if (temp_r3_4 >= 1) {
                    do {
                        var_r5_6 += 8;
                        temp_f5 = M2C_FIELD(var_r4_10, f64 *, 0x10);
                        temp_f4_4 = M2C_FIELD(var_r4_10, f64 *, 0x18);
                        temp_f3_6 = M2C_FIELD(var_r4_10, f64 *, 0x20);
                        temp_f6 = var_f6 + M2C_FIELD(var_r4_10, f64 *, 0) + M2C_FIELD(var_r4_10, f64 *, 8);
                        temp_f2_6 = M2C_FIELD(var_r4_10, f64 *, 0x28);
                        temp_f1_13 = M2C_FIELD(var_r4_10, f64 *, 0x30);
                        temp_f0_12 = M2C_FIELD(var_r4_10, f64 *, 0x38);
                        var_r4_10 += 0x40;
                        var_f6 = temp_f6 + temp_f5 + temp_f4_4 + temp_f3_6 + temp_f2_6 + temp_f1_13 + temp_f0_12;
                        var_ctr_18 -= 1;
                    } while (var_ctr_18 != 0);
                }
            }
            var_r4_11 = &(&spF8)[var_r5_6];
            var_ctr_19 = (var_r31 + 1) - var_r5_6;
            if (var_r5_6 <= var_r31) {
                do {
                    temp_f0_13 = *var_r4_11;
                    var_r4_11 += 8;
                    var_f6 += temp_f0_13;
                    var_ctr_19 -= 1;
                } while (var_ctr_19 != 0);
            }
        }
        if (var_r25 == 0) {

        } else {
            var_f6 = -var_f6;
        }
        M2C_FIELD(arg1, f64 *, 8) = var_f6;
        break;
    case 3:                                         /* switch 2 */
        var_r5_7 = &(&spF8)[var_r31];
        var_r3_7 = var_r31;
        var_r4_12 = var_r5_7;
        if (var_r31 > 0) {
            temp_r0_9 = (u32) var_r31 >> 2U;
            var_ctr_20 = temp_r0_9;
            if (temp_r0_9 != 0) {
                do {
                    temp_f0_14 = M2C_FIELD(var_r4_12, f64 *, -8);
                    temp_f1_14 = M2C_FIELD(var_r4_12, f64 *, 0);
                    temp_f2_7 = temp_f0_14 + temp_f1_14;
                    M2C_FIELD(var_r4_12, f64 *, 0) = temp_f1_14 + (temp_f0_14 - temp_f2_7);
                    M2C_FIELD(var_r4_12, f64 *, -8) = temp_f2_7;
                    temp_f0_15 = M2C_FIELD(var_r4_12, f64 *, -0x10);
                    temp_f1_15 = M2C_FIELD(var_r4_12, f64 *, -8);
                    temp_f2_8 = temp_f0_15 + temp_f1_15;
                    M2C_FIELD(var_r4_12, f64 *, -8) = (f64) (temp_f1_15 + (temp_f0_15 - temp_f2_8));
                    M2C_FIELD(var_r4_12, f64 *, -0x10) = temp_f2_8;
                    temp_f0_16 = M2C_FIELD(var_r4_12, f64 *, -0x18);
                    temp_f1_16 = M2C_FIELD(var_r4_12, f64 *, -0x10);
                    temp_f2_9 = temp_f0_16 + temp_f1_16;
                    M2C_FIELD(var_r4_12, f64 *, -0x10) = (f64) (temp_f1_16 + (temp_f0_16 - temp_f2_9));
                    M2C_FIELD(var_r4_12, f64 *, -0x18) = temp_f2_9;
                    temp_f0_17 = M2C_FIELD(var_r4_12, f64 *, -0x20);
                    temp_f1_17 = M2C_FIELD(var_r4_12, f64 *, -0x18);
                    temp_f2_10 = temp_f0_17 + temp_f1_17;
                    M2C_FIELD(var_r4_12, f64 *, -0x18) = (f64) (temp_f1_17 + (temp_f0_17 - temp_f2_10));
                    var_r4_12 -= 0x20;
                    M2C_FIELD(var_r4_12, f64 *, -0x20) = temp_f2_10;
                    var_ctr_20 -= 1;
                } while (var_ctr_20 != 0);
                var_r3_7 &= 3;
                if (var_r3_7 != 0) {
                    goto block_125;
                }
            } else {
block_125:
                var_ctr_21 = var_r3_7;
                do {
                    temp_f0_18 = M2C_FIELD(var_r4_12, f64 *, -8);
                    temp_f1_18 = M2C_FIELD(var_r4_12, f64 *, 0);
                    temp_f2_11 = temp_f0_18 + temp_f1_18;
                    M2C_FIELD(var_r4_12, f64 *, 0) = temp_f1_18 + (temp_f0_18 - temp_f2_11);
                    var_r4_12 -= 8;
                    M2C_FIELD(var_r4_12, f64 *, -8) = temp_f2_11;
                    var_ctr_21 -= 1;
                } while (var_ctr_21 != 0);
            }
        }
        var_r4_13 = var_r5_7;
        var_r3_8 = var_r31 - 1;
        if (var_r31 > 1) {
            temp_r0_10 = var_r3_8 >> 2U;
            var_ctr_22 = temp_r0_10;
            if (temp_r0_10 != 0) {
                do {
                    temp_f0_19 = M2C_FIELD(var_r4_13, f64 *, -8);
                    temp_f1_19 = M2C_FIELD(var_r4_13, f64 *, 0);
                    temp_f2_12 = temp_f0_19 + temp_f1_19;
                    M2C_FIELD(var_r4_13, f64 *, 0) = temp_f1_19 + (temp_f0_19 - temp_f2_12);
                    M2C_FIELD(var_r4_13, f64 *, -8) = temp_f2_12;
                    temp_f0_20 = M2C_FIELD(var_r4_13, f64 *, -0x10);
                    temp_f1_20 = M2C_FIELD(var_r4_13, f64 *, -8);
                    temp_f2_13 = temp_f0_20 + temp_f1_20;
                    M2C_FIELD(var_r4_13, f64 *, -8) = (f64) (temp_f1_20 + (temp_f0_20 - temp_f2_13));
                    M2C_FIELD(var_r4_13, f64 *, -0x10) = temp_f2_13;
                    temp_f0_21 = M2C_FIELD(var_r4_13, f64 *, -0x18);
                    temp_f1_21 = M2C_FIELD(var_r4_13, f64 *, -0x10);
                    temp_f2_14 = temp_f0_21 + temp_f1_21;
                    M2C_FIELD(var_r4_13, f64 *, -0x10) = (f64) (temp_f1_21 + (temp_f0_21 - temp_f2_14));
                    M2C_FIELD(var_r4_13, f64 *, -0x18) = temp_f2_14;
                    temp_f0_22 = M2C_FIELD(var_r4_13, f64 *, -0x20);
                    temp_f1_22 = M2C_FIELD(var_r4_13, f64 *, -0x18);
                    temp_f2_15 = temp_f0_22 + temp_f1_22;
                    M2C_FIELD(var_r4_13, f64 *, -0x18) = (f64) (temp_f1_22 + (temp_f0_22 - temp_f2_15));
                    var_r4_13 -= 0x20;
                    M2C_FIELD(var_r4_13, f64 *, -0x20) = temp_f2_15;
                    var_ctr_22 -= 1;
                } while (var_ctr_22 != 0);
                var_r3_8 &= 3;
                if (var_r3_8 != 0) {
                    goto block_131;
                }
            } else {
block_131:
                var_ctr_23 = var_r3_8;
                do {
                    temp_f0_23 = M2C_FIELD(var_r4_13, f64 *, -8);
                    temp_f1_23 = M2C_FIELD(var_r4_13, f64 *, 0);
                    temp_f2_16 = temp_f0_23 + temp_f1_23;
                    M2C_FIELD(var_r4_13, f64 *, 0) = temp_f1_23 + (temp_f0_23 - temp_f2_16);
                    var_r4_13 -= 8;
                    M2C_FIELD(var_r4_13, f64 *, -8) = temp_f2_16;
                    var_ctr_23 -= 1;
                } while (var_ctr_23 != 0);
            }
        }
        var_f3 = lbl_8038B538;
        var_r3_9 = var_r31 - 1;
        if (var_r31 >= 2) {
            temp_r0_11 = var_r3_9 >> 3U;
            var_ctr_24 = temp_r0_11;
            if (temp_r0_11 != 0) {
                do {
                    temp_f3_7 = var_f3 + M2C_FIELD(var_r5_7, f64 *, 0) + M2C_FIELD(var_r5_7, f64 *, -8) + M2C_FIELD(var_r5_7, f64 *, -0x10) + M2C_FIELD(var_r5_7, f64 *, -0x18) + M2C_FIELD(var_r5_7, f64 *, -0x20) + M2C_FIELD(var_r5_7, f64 *, -0x28) + M2C_FIELD(var_r5_7, f64 *, -0x30);
                    temp_f0_24 = M2C_FIELD(var_r5_7, f64 *, -0x38);
                    var_r5_7 -= 0x40;
                    var_f3 = temp_f3_7 + temp_f0_24;
                    var_ctr_24 -= 1;
                } while (var_ctr_24 != 0);
                var_r3_9 &= 7;
                if (var_r3_9 != 0) {
                    goto block_137;
                }
            } else {
block_137:
                var_ctr_25 = var_r3_9;
                do {
                    temp_f0_25 = *var_r5_7;
                    var_r5_7 -= 8;
                    var_f3 += temp_f0_25;
                    var_ctr_25 -= 1;
                } while (var_ctr_25 != 0);
            }
        }
        if (var_r25 == 0) {
            M2C_FIELD(arg1, f64 *, 0) = spF8;
            M2C_FIELD(arg1, f64 *, 8) = sp100;
            M2C_FIELD(arg1, f64 *, 0x10) = var_f3;
        } else {
            M2C_FIELD(arg1, f64 *, 0) = (f64) -spF8;
            M2C_FIELD(arg1, f64 *, 8) = (f64) -sp100;
            M2C_FIELD(arg1, f64 *, 0x10) = (f64) -var_f3;
        }
        break;
    }
    return var_r27 & 7;
}
