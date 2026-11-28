#include "types.h"

extern s32 lbl_8021CD98[4];
extern f64 lbl_8021CDA8[];
extern const f64 lbl_8038B538;
extern const f64 lbl_8038B540;
extern const f64 lbl_8038B548;
extern const f64 lbl_8038B550;
extern const f64 lbl_8038B558;

extern f64 fn_801FF870(s32, f64);
extern f64 fn_801FF69C(f64);
extern const f64 lbl_8038B560;
extern const f64 lbl_8038B568;

 u32 fn_801FE13C(f64 *arg0, f64 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    f64 w[20];
    f64 u[20];
    f64 t[20];
    f64 temp_f1_7;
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
    f64 *var_r4_2;
    f64 *var_r4_6;

    s32 A[20];
    s32 var_q;
    temp_r28 = *(u16 *)((u8 *)lbl_8021CD98 + arg4 * 2);
    var_r29 = (arg2 - 3) / 24;
    if (var_r29 < 0) {
        var_r29 = 0;
    }
    temp_r7 = (arg3 - 1) + temp_r28;
    var_r6 = var_r29 - (arg3 - 1);
    var_r26 = arg2 - ((var_r29 + 1) * 0x18);
    for (var_q = 0; var_q <= (arg3 - 1) + temp_r28; var_q++) {
        if (var_r6 + var_q < 0) {
            var_f0 = lbl_8038B538;
        } else {
            var_f0 = (f64) arg5[var_r6 + var_q];
        }
        w[var_q] = var_f0;
    }
    for (var_r7 = 0; var_r7 <= temp_r28; var_r7++) {
        var_f4 = lbl_8038B538;
        for (var_r6_2 = 0; var_r6_2 <= arg3 - 1; var_r6_2++) {
            var_f4 += arg0[var_r6_2] * w[((arg3 - 1) + var_r7) - var_r6_2];
        }
        t[var_r7] = var_f4;
    }
    temp_r18 = 0x18 - var_r26;
    var_r31 = temp_r28;
loop_17:
    var_r5_3 = &t[var_r31];
    var_f1 = *var_r5_3;
    var_r4_4 = (int *) (&A[0]);
    for (var_q = var_r31; var_q > 0; var_q--) {
        temp_f3 = (f64) (s32) (lbl_8038B540 * var_f1);
        --var_r5_3;
        temp_f0_2 = *var_r5_3;
        *var_r4_4 = (s32) -((lbl_8038B548 * temp_f3) - var_f1);
        var_f1 = temp_f3 + temp_f0_2;
        var_r4_4++;
    }
    temp_f1_4 = fn_801FF870(var_r26, var_f1);
    temp_f25 = temp_f1_4 - (lbl_8038B550 * fn_801FF69C(lbl_8038B558 * temp_f1_4));
    var_r25 = 0;
    var_r27 = (s32) temp_f25;
    var_f25 = temp_f25 - (f64) var_r27;
    if ((s32) var_r26 > 0) {
        temp_r3 = M2C_FIELD(&(&A[0])[var_r31], s32 *, -4);
        temp_r6 = temp_r3 >> temp_r18;
        var_r27 += temp_r6;
        M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) = (s32) (temp_r3 - (temp_r6 << temp_r18));
        var_r25 = (s32) M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) >> (0x17 - var_r26);
    } else if ((s32) var_r26 == 0) {
        var_r25 = (s32) M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) >> 0x17;
    } else if ((var_f25 >= lbl_8038B560) != 0) {
        var_r25 = 2;
    }
    if (var_r25 > 0) {
        var_r0 = 0;
        var_r27 += 1;
        for (var_q = 0; var_q < var_r31; var_q++) {
            if (var_r0 == 0) {
                if (A[var_q] != 0) {
                    var_r0 = 1;
                    A[var_q] = 0x01000000 - A[var_q];
                }
            } else {
                A[var_q] = 0xFFFFFF - A[var_q];
            }
        }
        switch ((s32) var_r26) {                    /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) = (s32) (M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) & 0x7FFFFF);
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) = (s32) (M2C_FIELD(&(&A[0])[var_r31], s32 *, -4) & 0x3FFFFF);
            break;
        }
        if (var_r25 == 2) {
            var_f25 = lbl_8038B568 - var_f25;
            if (var_r0 != 0) {
                var_f25 -= fn_801FF870(var_r26, lbl_8038B568);
            }
        }
    }
    if (lbl_8038B538 == var_f25) {
        var_r5_4 = 0;
        for (var_q = var_r31 - 1; var_q >= temp_r28; var_q--) {
            var_r5_4 |= A[var_q];
        }
        if (var_r5_4 == 0) {
            var_r10 = 1;
loop_56:
            if ((s32) (&A[0])[temp_r28 - var_r10] == 0) {
                var_r10 += 1;
                goto loop_56;
            }
            var_r9 = var_r31 + 1;
            var_r5_5 = &t[var_r9];
loop_65:
            if (var_r9 <= (s32) (var_r31 + var_r10)) {
                temp_r7_2 = (arg3 - 1) + var_r9;
                var_f4_2 = lbl_8038B538;
                var_r8 = 0;
                w[temp_r7_2] = (f64) arg5[var_r29 + var_r9];
                var_f4_2 = lbl_8038B538;
                for (var_r8 = 0; var_r8 < arg3; var_r8++) {
                    var_f4_2 += arg0[var_r8] * w[temp_r7_2 - var_r8];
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
    if (lbl_8038B538 == var_f25) {
        var_r31 -= 1;
        var_r26 -= 0x18;
        var_r3_3 = (int *) (&(&A[0])[var_r31]);
loop_70:
        if ((s32) *var_r3_3 == 0) {
            var_r3_3 -= 4;
            var_r31 -= 1;
            var_r26 -= 0x18;
            goto loop_70;
        }
    } else {
        temp_f1_7 = fn_801FF870(-var_r26, var_f25);
        if (temp_f1_7 >= lbl_8038B548) {
            temp_r5_2 = var_r31 * 4;
            var_r31 += 1;
            var_r26 += 0x18;
            temp_f0_6 = (f64) (s32) (lbl_8038B540 * (f64) temp_f1_7);
            *(&A[0] + temp_r5_2) = (s32) -((lbl_8038B548 * temp_f0_6) - (f64) temp_f1_7);
            (&A[0])[var_r31] = (s32) temp_f0_6;
        } else {
            (&A[0])[var_r31] = (s32) temp_f1_7;
        }
    }
    var_f1_2 = fn_801FF870(var_r26, lbl_8038B568);
    for (var_q = var_r31; var_q >= 0; var_q--) {
        t[var_q] = var_f1_2 * (f64) A[var_q];
        var_f1_2 *= lbl_8038B540;
    }
    for (var_r9_2 = var_r31; var_r9_2 >= 0; var_r9_2--) {
        var_f2 = *(volatile const f64 *)&lbl_8038B538;
        temp_r7_3 = var_r31 - var_r9_2;
        for (var_r10_2 = 0; var_r10_2 <= temp_r28 && var_r10_2 <= temp_r7_3; var_r10_2++) {
            var_f2 += lbl_8021CDA8[var_r10_2] * t[var_r9_2 + var_r10_2];
        }
        u[temp_r7_3] = var_f2;
    }
    switch ((s32) arg4) {                           /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        var_f1_3 = *(volatile const f64 *)&lbl_8038B538;
        for (var_q = var_r31; var_q >= 0; var_q--) {
            var_f1_3 += u[var_q];
        }
        if (var_r25 == 0) {

        } else {
            var_f1_3 = -var_f1_3;
        }
        M2C_FIELD(arg1, f64 *, 0) = var_f1_3;
        break;
    default:                                        /* switch 2 */
        var_f2_2 = lbl_8038B538;
        for (var_q = var_r31; var_q >= 0; var_q--) {
            var_f2_2 += u[var_q];
        }
        if (var_r25 == 0) {
            var_f1_4 = var_f2_2;
        } else {
            var_f1_4 = -var_f2_2;
        }
        M2C_FIELD(arg1, f64 *, 0) = var_f1_4;
        var_f6 = u[0] - var_f2_2;
        for (var_q = 1; var_q <= var_r31; var_q++) {
            var_f6 += u[var_q];
        }
        if (var_r25 == 0) {

        } else {
            var_f6 = -var_f6;
        }
        M2C_FIELD(arg1, f64 *, 8) = var_f6;
        break;
    case 3:                                         /* switch 2 */
        var_r5_7 = &(&u[0])[var_r31];
        for (var_q = var_r31; var_q > 0; var_q--) {
            temp_f0_14 = u[var_q - 1];
            temp_f1_14 = u[var_q];
            temp_f2_7 = temp_f0_14 + temp_f1_14;
            u[var_q] = temp_f1_14 + (temp_f0_14 - temp_f2_7);
            u[var_q - 1] = temp_f2_7;
        }
        for (var_q = var_r31 - 1; var_q > 0; var_q--) {
            temp_f0_19 = u[var_q - 1];
            temp_f1_19 = u[var_q];
            temp_f2_12 = temp_f0_19 + temp_f1_19;
            u[var_q] = temp_f1_19 + (temp_f0_19 - temp_f2_12);
            u[var_q - 1] = temp_f2_12;
        }
        var_f3 = lbl_8038B538;
        for (var_q = var_r31; var_q >= 2; var_q--) {
            var_f3 += u[var_q];
        }
        if (var_r25 == 0) {
            M2C_FIELD(arg1, f64 *, 0) = u[0];
            M2C_FIELD(arg1, f64 *, 8) = u[1];
            M2C_FIELD(arg1, f64 *, 0x10) = var_f3;
        } else {
            M2C_FIELD(arg1, f64 *, 0) = (f64) -u[0];
            M2C_FIELD(arg1, f64 *, 8) = (f64) -u[1];
            M2C_FIELD(arg1, f64 *, 0x10) = (f64) -var_f3;
        }
        break;
    }
    return var_r27 & 7;
}