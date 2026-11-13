#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK (*lbl_8034C560)(u32, s16, s16 *, s32);

u32 fn_8019BCD8(u32 arg0) {
    s16 *temp_r5;
    s16 *var_r28;
    s16 *var_r4_2;
    s16 *var_r4_3;
    s16 *var_r4_4;
    s16 *var_r5;
    s16 *var_r5_2;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r29_3;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_ctr_6;
    s32 var_r23;
    s32 var_r24;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r4;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r0_7;
    u32 temp_r27;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_5;
    u32 var_r3;

    var_r3 = arg0;
    temp_r27 = var_r3;
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r27, void **, 8));
        if ((s32) var_r3 == 0) {
            var_r3 = fn_8019C048(temp_r27, (u32) M2C_FIELD(temp_r27, u64 (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r27, s32 *, 0x7C), temp_r27 + 0x68, temp_r27 + 0x6C, temp_r27 + 0x70), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(temp_r27, s32 *, 4) = 2;
        }
    }
    if ((s32) M2C_FIELD(temp_r27, s32 *, 4) == 2) {
        fn_801A48D4(M2C_FIELD(temp_r27, s32 *, 8));
        var_r3 = fn_801A4ADC((void *) M2C_FIELD(temp_r27, s32 *, 8));
        if ((s32) var_r3 == 3) {
            if ((u32) M2C_FIELD(temp_r27, u32 *, 0xDC) != 0U) {
                temp_r25 = M2C_FIELD(temp_r27, s32 *, 8);
                fn_8019DBD0();
                var_r23 = 0;
                var_r24 = 0;
loop_8:
                if (var_r23 < (s32) (M2C_FIELD(temp_r25, s32 *, 0x10) << 5)) {
                    temp_r5 = (short *) (M2C_FIELD(temp_r25, s32 *, 0x20) + var_r24);
                    lbl_8034C560(temp_r27, *temp_r5, temp_r5, M2C_FIELD(temp_r25, s32 *, 0x24) + var_r24);
                    var_r24 += 2;
                    var_r23 += 1;
                    goto loop_8;
                }
                fn_8019DBB0();
            }
            temp_r24 = M2C_FIELD(temp_r27, s32 *, 0x58);
            temp_r3 = M2C_FIELD(temp_r27, s32 *, 0x70);
            temp_r23 = temp_r24 - 1;
            temp_r25_2 = M2C_FIELD(temp_r27, s32 *, 0x54);
            temp_r29 = M2C_FIELD(temp_r27, s32 *, 0x68);
            temp_r23_2 = temp_r3 + temp_r23;
            var_r28 = M2C_FIELD(temp_r27, s16 **, 0x5C);
            temp_r30 = M2C_FIELD(temp_r27, s32 *, 0x40);
            temp_r31 = M2C_FIELD(temp_r27, s32 *, 0x44);
            temp_r26 = temp_r23 - ((temp_r3 + temp_r23) % temp_r24);
            temp_r3_2 = fn_801A49CC((void *) M2C_FIELD(temp_r27, s32 *, 8));
            temp_r5_2 = M2C_FIELD(temp_r27, s32 *, 0x50);
            var_r4 = (s32) (temp_r3_2 * temp_r24) / temp_r5_2;
            if ((s32) ((temp_r23_2 / temp_r24) * temp_r5_2) <= temp_r3_2) {
                var_r4 -= temp_r26;
            }
            M2C_FIELD(temp_r27, s32 *, 0x90) = var_r4;
            temp_r29_2 = temp_r29 + var_r4;
            M2C_FIELD(temp_r27, s32 *, 0x94) = (s32) (temp_r3_2 * temp_r25_2);
            if (temp_r29_2 >= temp_r30) {
                temp_r29_3 = temp_r29_2 - temp_r30;
                if (((s32) M2C_FIELD(temp_r27, s32 *, 0x50) == 2) || ((u32) M2C_FIELD(temp_r27, u32 *, 0xDC) != 0U)) {
                    var_r4_2 = var_r28;
                    var_r3_2 = temp_r29_3;
                    var_r5 = var_r28 + (temp_r30 * 2);
                    if (temp_r29_3 > 0) {
                        temp_r0 = (u32) temp_r29_3 >> 3U;
                        var_ctr = temp_r0;
                        if (temp_r0 != 0) {
                            do {
                                M2C_FIELD(var_r4_2, s16 *, 0) = M2C_FIELD(var_r5, s16 *, 0);
                                M2C_FIELD(var_r4_2, s16 *, 2) = (s16) M2C_FIELD(var_r5, s16 *, 2);
                                M2C_FIELD(var_r4_2, s16 *, 4) = (s16) M2C_FIELD(var_r5, s16 *, 4);
                                M2C_FIELD(var_r4_2, s16 *, 6) = (s16) M2C_FIELD(var_r5, s16 *, 6);
                                M2C_FIELD(var_r4_2, s16 *, 8) = (s16) M2C_FIELD(var_r5, s16 *, 8);
                                M2C_FIELD(var_r4_2, s16 *, 0xA) = (s16) M2C_FIELD(var_r5, s16 *, 0xA);
                                M2C_FIELD(var_r4_2, s16 *, 0xC) = (s16) M2C_FIELD(var_r5, s16 *, 0xC);
                                temp_r0_2 = M2C_FIELD(var_r5, s16 *, 0xE);
                                var_r5 += 0x10;
                                M2C_FIELD(var_r4_2, s16 *, 0xE) = temp_r0_2;
                                var_r4_2 += 0x10;
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                            var_r3_2 &= 7;
                            if (var_r3_2 != 0) {
                                goto block_19;
                            }
                        } else {
block_19:
                            var_ctr_2 = var_r3_2;
                            do {
                                temp_r0_3 = *var_r5;
                                var_r5 += 2;
                                *var_r4_2 = temp_r0_3;
                                var_r4_2 += 2;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                        }
                    }
                    var_r3_3 = temp_r29_3;
                    var_r5_2 = var_r28 + ((temp_r31 + temp_r30) * 2);
                    var_r4_3 = var_r28 + (temp_r31 * 2);
                    if (temp_r29_3 > 0) {
                        temp_r0_4 = (u32) temp_r29_3 >> 3U;
                        var_ctr_3 = temp_r0_4;
                        if (temp_r0_4 != 0) {
                            do {
                                M2C_FIELD(var_r4_3, s16 *, 0) = M2C_FIELD(var_r5_2, s16 *, 0);
                                M2C_FIELD(var_r4_3, s16 *, 2) = (s16) M2C_FIELD(var_r5_2, s16 *, 2);
                                M2C_FIELD(var_r4_3, s16 *, 4) = (s16) M2C_FIELD(var_r5_2, s16 *, 4);
                                M2C_FIELD(var_r4_3, s16 *, 6) = (s16) M2C_FIELD(var_r5_2, s16 *, 6);
                                M2C_FIELD(var_r4_3, s16 *, 8) = (s16) M2C_FIELD(var_r5_2, s16 *, 8);
                                M2C_FIELD(var_r4_3, s16 *, 0xA) = (s16) M2C_FIELD(var_r5_2, s16 *, 0xA);
                                M2C_FIELD(var_r4_3, s16 *, 0xC) = (s16) M2C_FIELD(var_r5_2, s16 *, 0xC);
                                temp_r0_5 = M2C_FIELD(var_r5_2, s16 *, 0xE);
                                var_r5_2 += 0x10;
                                M2C_FIELD(var_r4_3, s16 *, 0xE) = temp_r0_5;
                                var_r4_3 += 0x10;
                                var_ctr_3 -= 1;
                            } while (var_ctr_3 != 0);
                            var_r3_3 &= 7;
                            if (var_r3_3 != 0) {
                                goto block_25;
                            }
                        } else {
block_25:
                            var_ctr_4 = var_r3_3;
                            do {
                                temp_r0_6 = *var_r5_2;
                                var_r5_2 += 2;
                                *var_r4_3 = temp_r0_6;
                                var_r4_3 += 2;
                                var_ctr_4 -= 1;
                            } while (var_ctr_4 != 0);
                        }
                    }
                } else {
                    var_r3_4 = temp_r29_3;
                    var_r4_4 = var_r28 + (temp_r30 * 2);
                    if (temp_r29_3 > 0) {
                        temp_r0_7 = (u32) temp_r29_3 >> 3U;
                        var_ctr_5 = temp_r0_7;
                        if (temp_r0_7 != 0) {
                            do {
                                M2C_FIELD(var_r28, s16 *, 0) = M2C_FIELD(var_r4_4, s16 *, 0);
                                M2C_FIELD(var_r28, s16 *, 2) = (s16) M2C_FIELD(var_r4_4, s16 *, 2);
                                M2C_FIELD(var_r28, s16 *, 4) = (s16) M2C_FIELD(var_r4_4, s16 *, 4);
                                M2C_FIELD(var_r28, s16 *, 6) = (s16) M2C_FIELD(var_r4_4, s16 *, 6);
                                M2C_FIELD(var_r28, s16 *, 8) = (s16) M2C_FIELD(var_r4_4, s16 *, 8);
                                M2C_FIELD(var_r28, s16 *, 0xA) = (s16) M2C_FIELD(var_r4_4, s16 *, 0xA);
                                M2C_FIELD(var_r28, s16 *, 0xC) = (s16) M2C_FIELD(var_r4_4, s16 *, 0xC);
                                temp_r0_8 = M2C_FIELD(var_r4_4, s16 *, 0xE);
                                var_r4_4 += 0x10;
                                M2C_FIELD(var_r28, s16 *, 0xE) = temp_r0_8;
                                var_r28 += 0x10;
                                var_ctr_5 -= 1;
                            } while (var_ctr_5 != 0);
                            var_r3_4 &= 7;
                            if (var_r3_4 != 0) {
                                goto block_32;
                            }
                        } else {
block_32:
                            var_ctr_6 = var_r3_4;
                            do {
                                temp_r0_9 = *var_r4_4;
                                var_r4_4 += 2;
                                *var_r28 = temp_r0_9;
                                var_r28 += 2;
                                var_ctr_6 -= 1;
                            } while (var_ctr_6 != 0);
                        }
                    }
                }
            }
            fn_801A49D4((void *) M2C_FIELD(temp_r27, s32 *, 8));
            var_r3 = M2C_FIELD(temp_r27, u32 (**)(s32, s32, s32), 0x80)(M2C_FIELD(temp_r27, s32 *, 0x84), M2C_FIELD(temp_r27, s32 *, 0x94), M2C_FIELD(temp_r27, s32 *, 0x90));
            M2C_FIELD(temp_r27, s32 *, 4) = 3;
        }
    }
    return var_r3;
}
