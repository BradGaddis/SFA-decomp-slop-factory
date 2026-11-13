#include "types.h"


u32 fn_801E87E4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0_10;
    s32 temp_r0_11;
    s32 temp_r0_12;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r10_19;
    s32 temp_r10_20;
    s32 temp_r10_21;
    s32 temp_r10_22;
    s32 temp_r10_23;
    s32 temp_r10_24;
    s32 temp_r10_25;
    s32 temp_r10_26;
    s32 temp_r10_27;
    s32 temp_r10_28;
    s32 temp_r12;
    s32 temp_r5;
    s32 temp_r7_10;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r8_7;
    s32 temp_r8_8;
    s32 temp_r9;
    s32 temp_r9_10;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 temp_r9_5;
    s32 temp_r9_6;
    s32 temp_r9_7;
    s32 temp_r9_8;
    s32 temp_r9_9;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_9;
    s32 var_r10_3;
    s32 var_r8_2;
    s32 var_r9;
    s32 var_r9_2;
    s8 *var_r3_2;
    s8 *var_r4;
    s8 *var_r6_3;
    s8 *var_r6_4;
    s8 *var_r7_2;
    s8 *var_r8;
    s8 temp_r10;
    s8 temp_r10_10;
    s8 temp_r10_11;
    s8 temp_r10_12;
    s8 temp_r10_13;
    s8 temp_r10_14;
    s8 temp_r10_15;
    s8 temp_r10_16;
    s8 temp_r10_17;
    s8 temp_r10_18;
    s8 temp_r10_2;
    s8 temp_r10_3;
    s8 temp_r10_4;
    s8 temp_r10_5;
    s8 temp_r10_6;
    s8 temp_r10_7;
    s8 temp_r10_8;
    s8 temp_r10_9;
    s8 temp_r11;
    s8 temp_r11_2;
    s8 temp_r11_3;
    s8 temp_r9_11;
    s8 temp_r9_12;
    s8 temp_r9_13;
    s8 temp_r9_14;
    s8 temp_r9_15;
    s8 temp_r9_16;
    s8 temp_r9_17;
    s8 temp_r9_18;
    s8 temp_r9_19;
    s8 var_r0;
    s8 var_r10;
    s8 var_r10_2;
    s8 var_r11;
    u32 temp_r0;
    u32 temp_r0_13;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r6;
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_r3;
    u32 var_r3_3;
    u32 var_r6;
    u32 var_r6_2;
    u32 var_r7;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r6_8;
    void *temp_r6_9;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;
    void *temp_r7_4;
    void *temp_r7_5;
    void *temp_r7_6;
    void *temp_r7_7;
    void *temp_r7_8;
    void *temp_r7_9;

    var_r6 = arg0;
    var_r9 = 0;
    var_r10 = 0;
loop_2:
    if (var_r9 < 0x10) {
        M2C_FIELD(var_r6, s8 *, 0) = var_r10;
        temp_r10 = var_r10 + 1;
        var_r9 += 2;
        M2C_FIELD(var_r6, s8 *, 1) = temp_r10;
        var_r10 = temp_r10 + 2;
        var_r6 += 2;
        goto loop_2;
    }
    var_r6_2 = (u32) (0xB1 - var_r9) >> 1U;
    if (var_r9 < 0xB0) {
        temp_r0 = var_r6_2 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                temp_r7 = (void *) (arg0 + var_r9);
                temp_r9 = var_r9 + 2;
                M2C_FIELD(temp_r7, s8 *, 0) = var_r10;
                M2C_FIELD(temp_r7, s8 *, 1) = var_r10;
                temp_r7_2 = (void *) (arg0 + temp_r9);
                temp_r10_2 = var_r10 + 1;
                temp_r9_2 = temp_r9 + 2;
                M2C_FIELD(temp_r7_2, s8 *, 0) = temp_r10_2;
                M2C_FIELD(temp_r7_2, s8 *, 1) = temp_r10_2;
                temp_r7_3 = (void *) (arg0 + temp_r9_2);
                temp_r10_3 = temp_r10_2 + 1;
                temp_r9_3 = temp_r9_2 + 2;
                M2C_FIELD(temp_r7_3, s8 *, 0) = temp_r10_3;
                M2C_FIELD(temp_r7_3, s8 *, 1) = temp_r10_3;
                temp_r7_4 = (void *) (arg0 + temp_r9_3);
                temp_r10_4 = temp_r10_3 + 1;
                temp_r9_4 = temp_r9_3 + 2;
                M2C_FIELD(temp_r7_4, s8 *, 0) = temp_r10_4;
                M2C_FIELD(temp_r7_4, s8 *, 1) = temp_r10_4;
                temp_r7_5 = (void *) (arg0 + temp_r9_4);
                temp_r10_5 = temp_r10_4 + 1;
                temp_r9_5 = temp_r9_4 + 2;
                M2C_FIELD(temp_r7_5, s8 *, 0) = temp_r10_5;
                M2C_FIELD(temp_r7_5, s8 *, 1) = temp_r10_5;
                temp_r7_6 = (void *) (arg0 + temp_r9_5);
                temp_r10_6 = temp_r10_5 + 1;
                temp_r9_6 = temp_r9_5 + 2;
                M2C_FIELD(temp_r7_6, s8 *, 0) = temp_r10_6;
                M2C_FIELD(temp_r7_6, s8 *, 1) = temp_r10_6;
                temp_r7_7 = (void *) (arg0 + temp_r9_6);
                temp_r10_7 = temp_r10_6 + 1;
                temp_r9_7 = temp_r9_6 + 2;
                M2C_FIELD(temp_r7_7, s8 *, 0) = temp_r10_7;
                M2C_FIELD(temp_r7_7, s8 *, 1) = temp_r10_7;
                temp_r7_8 = (void *) (arg0 + temp_r9_7);
                temp_r10_8 = temp_r10_7 + 1;
                var_r9 = temp_r9_7 + 2;
                M2C_FIELD(temp_r7_8, s8 *, 0) = temp_r10_8;
                M2C_FIELD(temp_r7_8, s8 *, 1) = temp_r10_8;
                var_r10 = temp_r10_8 + 1;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r6_2 &= 7;
            if (var_r6_2 != 0) {
                goto block_7;
            }
        } else {
block_7:
            var_ctr_2 = var_r6_2;
            do {
                temp_r7_9 = (void *) (arg0 + var_r9);
                var_r9 += 2;
                M2C_FIELD(temp_r7_9, s8 *, 0) = var_r10;
                M2C_FIELD(temp_r7_9, s8 *, 1) = var_r10;
                var_r10 += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    var_r8 = (signed char *) (arg0 + var_r9);
    var_r7 = 0xC0 - var_r9;
    if (var_r9 < 0xC0) {
        temp_r6 = var_r7 >> 3U;
        temp_r0_2 = var_r7;
        var_ctr_3 = temp_r6;
        if (temp_r6 != 0) {
            do {
                M2C_FIELD(var_r8, s8 *, 0) = var_r10;
                temp_r10_9 = var_r10 + 1;
                M2C_FIELD(var_r8, s8 *, 1) = temp_r10_9;
                temp_r10_10 = temp_r10_9 + 1;
                M2C_FIELD(var_r8, s8 *, 2) = temp_r10_10;
                temp_r10_11 = temp_r10_10 + 1;
                M2C_FIELD(var_r8, s8 *, 3) = temp_r10_11;
                temp_r10_12 = temp_r10_11 + 1;
                M2C_FIELD(var_r8, s8 *, 4) = temp_r10_12;
                temp_r10_13 = temp_r10_12 + 1;
                M2C_FIELD(var_r8, s8 *, 5) = temp_r10_13;
                temp_r10_14 = temp_r10_13 + 1;
                M2C_FIELD(var_r8, s8 *, 6) = temp_r10_14;
                temp_r10_15 = temp_r10_14 + 1;
                M2C_FIELD(var_r8, s8 *, 7) = temp_r10_15;
                var_r10 = temp_r10_15 + 1;
                var_r8 += 8;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
            var_r7 &= 7;
            if (var_r7 != 0) {
                goto block_13;
            }
        } else {
block_13:
            var_ctr_4 = var_r7;
            do {
                *var_r8 = var_r10;
                var_r10 += 1;
                var_r8 += 1;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
        }
        var_r9 += temp_r0_2;
    }
    var_r3_2 = (signed char *) (arg0 + var_r9);
    var_ctr_5 = 0x100 - var_r9;
    if (var_r9 < 0x100) {
        do {
            var_r0 = -1;
            if (var_r10 < 0xFF) {
                var_r0 = var_r10;
            }
            *var_r3_2 = var_r0;
            var_r10 += 2;
            var_r3_2 += 1;
            var_ctr_5 -= 1;
        } while (var_ctr_5 != 0);
    }
    var_r9_2 = 0x80;
    var_r10_2 = 0x80;
    var_ctr_6 = 2;
    do {
        temp_r3 = (void *) (arg1 + var_r9_2);
        temp_r6_2 = (void *) (arg2 + var_r9_2);
        M2C_FIELD(temp_r3, s8 *, 0) = var_r10_2;
        temp_r9_8 = var_r9_2 - 3;
        M2C_FIELD(temp_r6_2, s8 *, 0) = var_r10_2;
        M2C_FIELD(temp_r3, s8 *, -1) = var_r10_2;
        M2C_FIELD(temp_r6_2, s8 *, -1) = var_r10_2;
        M2C_FIELD(temp_r3, s8 *, -2) = var_r10_2;
        temp_r3_2 = (void *) (arg1 + temp_r9_8);
        M2C_FIELD(temp_r6_2, s8 *, -2) = var_r10_2;
        temp_r10_16 = var_r10_2 - 1;
        temp_r6_3 = (void *) (arg2 + temp_r9_8);
        temp_r9_9 = temp_r9_8 - 3;
        M2C_FIELD(temp_r3_2, s8 *, 0) = temp_r10_16;
        M2C_FIELD(temp_r6_3, s8 *, 0) = temp_r10_16;
        M2C_FIELD(temp_r3_2, s8 *, -1) = temp_r10_16;
        M2C_FIELD(temp_r6_3, s8 *, -1) = temp_r10_16;
        M2C_FIELD(temp_r3_2, s8 *, -2) = temp_r10_16;
        temp_r3_3 = (void *) (arg1 + temp_r9_9);
        M2C_FIELD(temp_r6_3, s8 *, -2) = temp_r10_16;
        temp_r10_17 = temp_r10_16 - 1;
        temp_r6_4 = (void *) (arg2 + temp_r9_9);
        temp_r9_10 = temp_r9_9 - 3;
        M2C_FIELD(temp_r3_3, s8 *, 0) = temp_r10_17;
        M2C_FIELD(temp_r6_4, s8 *, 0) = temp_r10_17;
        M2C_FIELD(temp_r3_3, s8 *, -1) = temp_r10_17;
        M2C_FIELD(temp_r6_4, s8 *, -1) = temp_r10_17;
        M2C_FIELD(temp_r3_3, s8 *, -2) = temp_r10_17;
        temp_r3_4 = (void *) (arg1 + temp_r9_10);
        M2C_FIELD(temp_r6_4, s8 *, -2) = temp_r10_17;
        temp_r10_18 = temp_r10_17 - 1;
        temp_r6_5 = (void *) (arg2 + temp_r9_10);
        var_r9_2 = temp_r9_10 - 3;
        M2C_FIELD(temp_r3_4, s8 *, 0) = temp_r10_18;
        M2C_FIELD(temp_r6_5, s8 *, 0) = temp_r10_18;
        M2C_FIELD(temp_r3_4, s8 *, -1) = temp_r10_18;
        M2C_FIELD(temp_r6_5, s8 *, -1) = temp_r10_18;
        M2C_FIELD(temp_r3_4, s8 *, -2) = temp_r10_18;
        M2C_FIELD(temp_r6_5, s8 *, -2) = temp_r10_18;
        var_r10_2 = temp_r10_18 - 1;
        var_ctr_6 -= 1;
    } while (var_ctr_6 != 0);
    var_r8_2 = var_r9_2 * var_r10_2;
    var_r7_2 = (signed char *) (arg1 + var_r9_2);
    var_r6_3 = (signed char *) (arg2 + var_r9_2);
    var_r3_3 = var_r9_2 + 1;
    if (var_r9_2 >= 0) {
        temp_r0_3 = var_r3_3 >> 3U;
        var_ctr_7 = temp_r0_3;
        if (temp_r0_3 != 0) {
            do {
                temp_r0_4 = var_r8_2 / var_r9_2;
                temp_r8 = var_r8_2 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, 0) = (s8) temp_r0_4;
                M2C_FIELD(var_r6_3, s8 *, 0) = (s8) temp_r0_4;
                temp_r0_5 = temp_r8 / var_r9_2;
                temp_r8_2 = temp_r8 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -1) = (s8) temp_r0_5;
                M2C_FIELD(var_r6_3, s8 *, -1) = (s8) temp_r0_5;
                temp_r0_6 = temp_r8_2 / var_r9_2;
                temp_r8_3 = temp_r8_2 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -2) = (s8) temp_r0_6;
                M2C_FIELD(var_r6_3, s8 *, -2) = (s8) temp_r0_6;
                temp_r0_7 = temp_r8_3 / var_r9_2;
                temp_r8_4 = temp_r8_3 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -3) = (s8) temp_r0_7;
                M2C_FIELD(var_r6_3, s8 *, -3) = (s8) temp_r0_7;
                temp_r0_8 = temp_r8_4 / var_r9_2;
                temp_r8_5 = temp_r8_4 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -4) = (s8) temp_r0_8;
                M2C_FIELD(var_r6_3, s8 *, -4) = (s8) temp_r0_8;
                temp_r0_9 = temp_r8_5 / var_r9_2;
                temp_r8_6 = temp_r8_5 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -5) = (s8) temp_r0_9;
                M2C_FIELD(var_r6_3, s8 *, -5) = (s8) temp_r0_9;
                temp_r0_10 = temp_r8_6 / var_r9_2;
                temp_r8_7 = temp_r8_6 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -6) = (s8) temp_r0_10;
                M2C_FIELD(var_r6_3, s8 *, -6) = (s8) temp_r0_10;
                temp_r0_11 = temp_r8_7 / var_r9_2;
                var_r8_2 = temp_r8_7 - var_r10_2;
                M2C_FIELD(var_r7_2, s8 *, -7) = (s8) temp_r0_11;
                var_r7_2 -= 8;
                M2C_FIELD(var_r6_3, s8 *, -7) = (s8) temp_r0_11;
                var_r6_3 -= 8;
                var_ctr_7 -= 1;
            } while (var_ctr_7 != 0);
            var_r3_3 &= 7;
            if (var_r3_3 != 0) {
                goto block_26;
            }
        } else {
block_26:
            var_ctr_8 = var_r3_3;
            do {
                temp_r0_12 = var_r8_2 / var_r9_2;
                var_r8_2 -= var_r10_2;
                *var_r7_2 = (s8) temp_r0_12;
                var_r7_2 -= 1;
                *var_r6_3 = (s8) temp_r0_12;
                var_r6_3 -= 1;
                var_ctr_8 -= 1;
            } while (var_ctr_8 != 0);
        }
    }
    var_r10_3 = 0x80;
    var_r11 = 0x80;
    var_ctr_9 = 2;
    do {
        temp_r3_5 = (void *) (arg1 + var_r10_3);
        temp_r6_6 = (void *) (arg2 + var_r10_3);
        M2C_FIELD(temp_r3_5, s8 *, 0) = var_r11;
        temp_r10_19 = var_r10_3 + 3;
        M2C_FIELD(temp_r6_6, s8 *, 0) = var_r11;
        M2C_FIELD(temp_r3_5, s8 *, 1) = var_r11;
        M2C_FIELD(temp_r6_6, s8 *, 1) = var_r11;
        M2C_FIELD(temp_r3_5, s8 *, 2) = var_r11;
        temp_r3_6 = (void *) (arg1 + temp_r10_19);
        M2C_FIELD(temp_r6_6, s8 *, 2) = var_r11;
        temp_r11 = var_r11 + 1;
        temp_r6_7 = (void *) (arg2 + temp_r10_19);
        temp_r10_20 = temp_r10_19 + 3;
        M2C_FIELD(temp_r3_6, s8 *, 0) = temp_r11;
        M2C_FIELD(temp_r6_7, s8 *, 0) = temp_r11;
        M2C_FIELD(temp_r3_6, s8 *, 1) = temp_r11;
        M2C_FIELD(temp_r6_7, s8 *, 1) = temp_r11;
        M2C_FIELD(temp_r3_6, s8 *, 2) = temp_r11;
        temp_r3_7 = (void *) (arg1 + temp_r10_20);
        M2C_FIELD(temp_r6_7, s8 *, 2) = temp_r11;
        temp_r11_2 = temp_r11 + 1;
        temp_r6_8 = (void *) (arg2 + temp_r10_20);
        temp_r10_21 = temp_r10_20 + 3;
        M2C_FIELD(temp_r3_7, s8 *, 0) = temp_r11_2;
        M2C_FIELD(temp_r6_8, s8 *, 0) = temp_r11_2;
        M2C_FIELD(temp_r3_7, s8 *, 1) = temp_r11_2;
        M2C_FIELD(temp_r6_8, s8 *, 1) = temp_r11_2;
        M2C_FIELD(temp_r3_7, s8 *, 2) = temp_r11_2;
        temp_r3_8 = (void *) (arg1 + temp_r10_21);
        M2C_FIELD(temp_r6_8, s8 *, 2) = temp_r11_2;
        temp_r11_3 = temp_r11_2 + 1;
        temp_r6_9 = (void *) (arg2 + temp_r10_21);
        var_r10_3 = temp_r10_21 + 3;
        M2C_FIELD(temp_r3_8, s8 *, 0) = temp_r11_3;
        M2C_FIELD(temp_r6_9, s8 *, 0) = temp_r11_3;
        M2C_FIELD(temp_r3_8, s8 *, 1) = temp_r11_3;
        M2C_FIELD(temp_r6_9, s8 *, 1) = temp_r11_3;
        M2C_FIELD(temp_r3_8, s8 *, 2) = temp_r11_3;
        M2C_FIELD(temp_r6_9, s8 *, 2) = temp_r11_3;
        var_r11 = temp_r11_3 + 1;
        var_ctr_9 -= 1;
    } while (var_ctr_9 != 0);
    temp_r7_10 = 0xFF - var_r11;
    temp_r8_8 = 0xFF - var_r10_3;
    temp_r12 = var_r10_3;
    var_r6_4 = (signed char *) (arg1 + var_r10_3);
    var_r4 = (signed char *) (arg2 + var_r10_3);
    var_r3 = 0x100 - var_r10_3;
    if (var_r10_3 <= 0xFF) {
        temp_r0_13 = var_r3 >> 3U;
        var_ctr_10 = temp_r0_13;
        if (temp_r0_13 != 0) {
            do {
                temp_r10_22 = var_r10_3 + 1;
                temp_r10_23 = temp_r10_22 + 1;
                temp_r9_11 = var_r11 + ((s32) (temp_r7_10 * (var_r10_3 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 0) = temp_r9_11;
                M2C_FIELD(var_r4, s8 *, 0) = temp_r9_11;
                temp_r10_24 = temp_r10_23 + 1;
                temp_r9_12 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_22 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 1) = temp_r9_12;
                M2C_FIELD(var_r4, s8 *, 1) = temp_r9_12;
                temp_r10_25 = temp_r10_24 + 1;
                temp_r9_13 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_23 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 2) = temp_r9_13;
                M2C_FIELD(var_r4, s8 *, 2) = temp_r9_13;
                temp_r10_26 = temp_r10_25 + 1;
                temp_r9_14 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_24 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 3) = temp_r9_14;
                M2C_FIELD(var_r4, s8 *, 3) = temp_r9_14;
                temp_r10_27 = temp_r10_26 + 1;
                temp_r9_15 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_25 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 4) = temp_r9_15;
                M2C_FIELD(var_r4, s8 *, 4) = temp_r9_15;
                temp_r10_28 = temp_r10_27 + 1;
                temp_r9_16 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_26 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 5) = temp_r9_16;
                M2C_FIELD(var_r4, s8 *, 5) = temp_r9_16;
                var_r10_3 = temp_r10_28 + 1;
                temp_r9_17 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_27 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 6) = temp_r9_17;
                M2C_FIELD(var_r4, s8 *, 6) = temp_r9_17;
                temp_r9_18 = var_r11 + ((s32) (temp_r7_10 * (temp_r10_28 - temp_r12)) / temp_r8_8);
                M2C_FIELD(var_r6_4, s8 *, 7) = temp_r9_18;
                var_r6_4 += 8;
                M2C_FIELD(var_r4, s8 *, 7) = temp_r9_18;
                var_r4 += 8;
                var_ctr_10 -= 1;
            } while (var_ctr_10 != 0);
            var_r3 &= 7;
            if (var_r3 != 0) {
                goto block_34;
            }
            /* Duplicate return node #38. Try simplifying control flow for better match */
            return var_r3;
        }
block_34:
        var_ctr_11 = var_r3;
        do {
            temp_r5 = var_r10_3 - temp_r12;
            var_r10_3 += 1;
            temp_r9_19 = var_r11 + ((s32) (temp_r7_10 * temp_r5) / temp_r8_8);
            *var_r6_4 = temp_r9_19;
            var_r6_4 += 1;
            *var_r4 = temp_r9_19;
            var_r4 += 1;
            var_ctr_11 -= 1;
        } while (var_ctr_11 != 0);
        return var_r3;
    }
    return var_r3;
}
