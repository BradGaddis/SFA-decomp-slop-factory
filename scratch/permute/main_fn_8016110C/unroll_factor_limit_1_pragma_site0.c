#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memcpy();                    /* extern */
extern const f32 lbl_8038AC48;
extern f32 lbl_8038AC4C;

void fn_8016110C(u32 arg0) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f64 sp74;
    f64 sp70;
    f64 sp6C;
    f64 sp68;
    f64 sp64;
    f64 sp60;
    f64 sp5C;
    f64 sp58;
    f64 sp54;
    f64 sp50;
    f64 sp4C;
    f64 sp48;
    f64 sp44;
    f64 sp40;
    f64 sp3C;
    f64 sp38;
    f64 sp34;
    f64 sp30;
    f64 sp2C;
    f64 sp28;
    f64 sp24;
    f64 sp20;
    f64 sp1C;
    f64 sp18;
    f64 sp14;
    f64 sp10;
    f64 spC;
    f64 sp8;
    f32 *var_r10_4;
    f32 *var_r24_4;
    f32 *var_r24_6;
    f32 *var_r27;
    f32 *var_r27_2;
    f32 *var_r3;
    f32 *var_r3_3;
    f32 *var_r5_2;
    f32 *var_r8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11_3;
    s32 temp_r11_4;
    s32 temp_r25;
    s32 temp_r27_2;
    s32 temp_r29;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_ctr_11;
    s32 var_ctr_16;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_9;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r23_4;
    s32 var_r23_6;
    s32 var_r30;
    s32 var_r3_2;
    s8 var_ctr_10;
    s8 var_ctr_13;
    s8 var_ctr_15;
    s8 var_ctr_18;
    s8 var_ctr_20;
    s8 var_ctr_8;
    s8 var_r11_3;
    s8 var_r11_4;
    s8 var_r11_5;
    s8 var_r11_6;
    s8 var_r12_2;
    s8 var_r12_3;
    s8 var_r7_2;
    s8 var_r7_3;
    s8 var_r7_4;
    u16 *var_r24;
    u16 *var_r9;
    u16 temp_r11;
    u16 temp_r11_2;
    u16 temp_r12;
    u16 temp_r12_2;
    u16 temp_r25_2;
    u16 temp_r25_3;
    u16 temp_r26;
    u16 temp_r26_2;
    u16 temp_r27;
    u16 temp_r7_2;
    u16 var_r6;
    u16 var_r7;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r3_2;
    u32 var_ctr_12;
    u32 var_ctr_14;
    u32 var_ctr_17;
    u32 var_ctr_19;
    u32 var_ctr_7;
    u32 var_r9_3;
    void *temp_r3;
    void *temp_r4;
    u8 *var_r10;
    u8 *var_r10_2;
    u8 *var_r10_3;
    u8 *var_r11;
    u8 *var_r11_2;
    u8 *var_r12;
    u8 *var_r23;
    u8 *var_r23_2;
    u8 *var_r23_3;
    u8 *var_r23_5;
    u8 *var_r24_2;
    u8 *var_r24_3;
    u8 *var_r24_5;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r9_2;

    u8 *unksp78;
    temp_r3 = M2C_FIELD(arg0, void **, 0x24);
    if (temp_r3 != NULL) {
        var_r4 = M2C_FIELD(temp_r3, void **, 0x210);
        temp_r0 = M2C_FIELD(arg0, u16 *, 0x64) * 3;
        var_r5 = M2C_FIELD(temp_r3, void **, 0x218);
        var_r3 = M2C_FIELD(arg0, f32 **, 0x60);
        var_f1 = lbl_8038AC48;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                temp_f0 = fabs(*var_r3);
                if (var_f1 < temp_f0) {
                    var_f1 = (f32) temp_f0;
                }
                var_r3 += 4;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        ((s32)0);
        if (var_f1 != lbl_8038AC4C) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 1;
            var_r30 = 0;
            M2C_FIELD(arg0, s8 *, 0x18) = 0;
            var_r7 = M2C_FIELD(arg0, u16 *, 0x64);
loop_50:
            if ((s32) var_r7 != 0) {
                if (lbl_8038AC48 == M2C_FIELD(var_r4, f32 *, 4)) {
                    temp_r6 = var_r7 - 1;
                    var_r9 = (unsigned short *) (var_r5 + 8);
                    var_r10 = var_r4 + 0x10;
                    var_r3_2 = 1;
                    var_ctr_2 = temp_r6;
                    if (temp_r6 != 0) {
loop_9:
                        if ((var_r3_2 < 0xFF) && (lbl_8038AC48 == M2C_FIELD(var_r10, f32 *, 4)) && ((s32) *var_r9 == (s32) M2C_FIELD(var_r5, u16 *, 0))) {
                            var_r3_2 += 1;
                            var_r9 += 8;
                            var_r10 += 0x10;
                            var_ctr_2 -= 1;
                            if (var_ctr_2 != 0) {
                                goto loop_9;
                            }
                        }
                    }
                    var_r30 += 3;
                } else if (lbl_8038AC48 == M2C_FIELD(var_r4, f32 *, 8)) {
                    temp_r8 = var_r7 - 1;
                    var_r9_2 = var_r5 + 8;
                    var_r10_2 = var_r4 + 0x10;
                    var_r3_2 = 1;
                    var_ctr_3 = temp_r8;
                    if (temp_r8 != 0) {
loop_16:
                        if ((var_r3_2 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r10_2, f32 *, 4)) && (lbl_8038AC48 == M2C_FIELD(var_r10_2, f32 *, 8)) && ((s32) M2C_FIELD(var_r9_2, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) && ((s32) M2C_FIELD(var_r9_2, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2))) {
                            var_r3_2 += 1;
                            var_r9_2 += 8;
                            var_r10_2 += 0x10;
                            var_ctr_3 -= 1;
                            if (var_ctr_3 != 0) {
                                goto loop_16;
                            }
                        }
                    }
                    var_r30 = (var_r3_2 * 2) + var_r30 + 4;
                } else if (lbl_8038AC48 == M2C_FIELD(var_r4, f32 *, 0xC)) {
                    temp_r9 = var_r7 - 1;
                    var_r10_3 = var_r5 + 8;
                    var_r11 = var_r4 + 0x10;
                    var_r3_2 = 1;
                    var_ctr_4 = temp_r9;
                    if (temp_r9 != 0) {
loop_25:
                        if ((var_r3_2 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r11, f32 *, 4)) && (lbl_8038AC48 != M2C_FIELD(var_r11, f32 *, 8)) && (lbl_8038AC48 == M2C_FIELD(var_r11, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r10_3, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) && ((s32) M2C_FIELD(var_r10_3, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2)) && ((s32) M2C_FIELD(var_r10_3, u16 *, 4) == (s32) M2C_FIELD(var_r5, u16 *, 4))) {
                            var_r3_2 += 1;
                            var_r10_3 += 8;
                            var_r11 += 0x10;
                            var_ctr_4 -= 1;
                            if (var_ctr_4 != 0) {
                                goto loop_25;
                            }
                        }
                    }
                    var_r0 = 2;
                    if (var_r3_2 != 1) {
                        var_r0 = var_r3_2;
                    }
                    var_r30 = (var_r0 * 3) + var_r30 + 5;
                } else {
                    temp_r10 = var_r7 - 1;
                    var_r11_2 = var_r5 + 8;
                    var_r12 = var_r4 + 0x10;
                    var_r3_2 = 1;
                    var_ctr_5 = temp_r10;
                    if (temp_r10 != 0) {
loop_37:
                        if ((var_r3_2 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 4)) && (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 8)) && (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r11_2, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) && ((s32) M2C_FIELD(var_r11_2, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2)) && ((s32) M2C_FIELD(var_r11_2, u16 *, 4) == (s32) M2C_FIELD(var_r5, u16 *, 4)) && ((s32) M2C_FIELD(var_r11_2, u16 *, 6) == (s32) M2C_FIELD(var_r5, u16 *, 6))) {
                            var_r3_2 += 1;
                            var_r11_2 += 8;
                            var_r12 += 0x10;
                            var_ctr_5 -= 1;
                            if (var_ctr_5 != 0) {
                                goto loop_37;
                            }
                        }
                    }
                    var_r0_2 = 2;
                    if (var_r3_2 != 1) {
                        var_r0_2 = var_r3_2;
                    }
                    var_r30 = (var_r0_2 * 4) + var_r30 + 6;
                }
                var_r7 -= var_r3_2;
                var_r5 += var_r3_2 * 8;
                var_r4 += var_r3_2 * 0x10;
                goto loop_50;
            }
            ((s32)0);
            ((s32)0);
            temp_r29 = M2C_FIELD(arg0, u16 *, 0x64) * 6 * 2;
            temp_r3_2 = fn_8015FFD4(var_r30 + 1);
            var_r5_2 = M2C_FIELD(arg0, f32 **, 0x60);
            var_r9_3 = temp_r3_2;
            var_r10_4 = var_r5_2;
            if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
                var_r8 = M2C_FIELD(arg0, f32 **, 0x68);
            } else {
                var_r8 = var_r5_2;
            }
            temp_r4 = M2C_FIELD(arg0, void **, 0x24);
            var_r6 = M2C_FIELD(arg0, u16 *, 0x64);
            var_r3_3 = M2C_FIELD(temp_r4, f32 **, 0x210);
            var_r4_2 = M2C_FIELD(temp_r4, void **, 0x218);
loop_133:
            if ((s32) var_r6 != 0) {
                if (lbl_8038AC48 == M2C_FIELD(var_r3_3, f32 *, 4)) {
                    temp_r7 = var_r6 - 1;
                    var_r24 = (unsigned short *) (var_r4_2 + 8);
                    var_r23 = (unsigned char *) (var_r3_3 + 0x10);
                    temp_r11 = M2C_FIELD(var_r4_2, u16 *, 0);
                    var_r12_2 = 1;
                    var_ctr_6 = temp_r7;
                    if (temp_r7 != 0) {
loop_57:
                        if ((var_r12_2 < 0xFF) && (lbl_8038AC48 == M2C_FIELD(var_r23, f32 *, 4)) && ((s32) *var_r24 == (s32) temp_r11)) {
                            var_r12_2 += 1;
                            var_r24 += 8;
                            var_r23 += 0x10;
                            var_ctr_6 -= 1;
                            if (var_ctr_6 != 0) {
                                goto loop_57;
                            }
                        }
                    }
                    M2C_FIELD(var_r9_3, s8 *, 0) = 1;
                    var_r7_2 = var_r12_2;
                    M2C_FIELD(var_r9_3, s8 *, 1) = var_r12_2;
                    M2C_FIELD(var_r9_3, s8 *, 2) = (s8) temp_r11;
                    var_r9_3 += 3;
                    if (var_r12_2 > 0) {
                        temp_r0_2 = (u32) var_r12_2 >> 1U;
                        var_ctr_7 = temp_r0_2;
                        if (temp_r0_2 != 0) {
                            do {
                                temp_f1 = M2C_FIELD(var_r5_2, f32 *, 0);
                                sp9C = temp_f1;
                                sp74 = (f64) (f32) temp_f1;
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp74));
                                temp_f1_2 = M2C_FIELD(var_r5_2, f32 *, 4);
                                sp98 = temp_f1_2;
                                sp70 = (f64) (f32) temp_f1_2;
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp70));
                                sp6C = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp6C));
                                sp68 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp68));
                                sp64 = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp64));
                                sp60 = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(sp60));
                                temp_f1_3 = M2C_FIELD(var_r5_2, f32 *, 0xC);
                                sp9C = temp_f1_3;
                                sp74 = (f64) (f32) temp_f1_3;
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (*( s16 *)(void *)&(sp74));
                                temp_f1_4 = M2C_FIELD(var_r5_2, f32 *, 0x10);
                                sp98 = temp_f1_4;
                                sp70 = (f64) (f32) temp_f1_4;
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (*( s16 *)(void *)&(sp70));
                                sp6C = (f64) M2C_FIELD(var_r5_2, f32 *, 0x14);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (*( s16 *)(void *)&(sp6C));
                                sp68 = (f64) M2C_FIELD(var_r8, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (*( s16 *)(void *)&(sp68));
                                sp64 = (f64) M2C_FIELD(var_r8, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (*( s16 *)(void *)&(sp64));
                                sp60 = (f64) M2C_FIELD(var_r8, f32 *, 0x14);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (*( s16 *)(void *)&(sp60));
                                var_r10_4 += 0x18;
                                var_ctr_7 -= 1;
                            } while (var_ctr_7 != 0);
                            var_r7_2 &= 1;
                            if (var_r7_2 != 0) {
                                goto block_65;
                            }
                        } else {
block_65:
                            var_ctr_8 = var_r7_2;
                            do {
                                temp_f1_5 = M2C_FIELD(var_r5_2, f32 *, 0);
                                sp9C = temp_f1_5;
                                sp74 = (f64) (f32) temp_f1_5;
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp74));
                                temp_f1_6 = M2C_FIELD(var_r5_2, f32 *, 4);
                                sp98 = temp_f1_6;
                                sp70 = (f64) (f32) temp_f1_6;
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp70));
                                sp6C = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp6C));
                                sp68 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp68));
                                sp64 = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp64));
                                sp60 = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(sp60));
                                var_r10_4 += 0xC;
                                var_ctr_8 -= 1;
                            } while (var_ctr_8 != 0);
                        }
                    }
                    var_r4_2 += var_r12_2 * 8;
                    var_r3_3 += var_r12_2 * 0x10;
                } else if (lbl_8038AC48 == M2C_FIELD(var_r3_3, f32 *, 8)) {
                    temp_r25 = var_r6 - 1;
                    var_r24_2 = var_r4_2 + 8;
                    var_r23_2 = (unsigned char *) (var_r3_3 + 0x10);
                    temp_r11_2 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r7_2 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r12_3 = 1;
                    var_ctr_9 = temp_r25;
                    if (temp_r25 != 0) {
loop_70:
                        if ((var_r12_3 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r23_2, f32 *, 4)) && (lbl_8038AC48 == M2C_FIELD(var_r23_2, f32 *, 8)) && ((s32) M2C_FIELD(var_r24_2, u16 *, 0) == (s32) temp_r11_2) && ((s32) M2C_FIELD(var_r24_2, u16 *, 2) == (s32) temp_r7_2)) {
                            var_r12_3 += 1;
                            var_r24_2 += 8;
                            var_r23_2 += 0x10;
                            var_ctr_9 -= 1;
                            if (var_ctr_9 != 0) {
                                goto loop_70;
                            }
                        }
                    }
                    M2C_FIELD(var_r9_3, s8 *, 0) = 2;
                    M2C_FIELD(var_r9_3, s8 *, 1) = var_r12_3;
                    M2C_FIELD(var_r9_3, s8 *, 2) = (s8) temp_r11_2;
                    M2C_FIELD(var_r9_3, s8 *, 3) = (s8) temp_r7_2;
                    var_ctr_10 = var_r12_3;
                    var_r9_3 += 4;
                    if (var_r12_3 > 0) {
                        do {
                            temp_f1_7 = M2C_FIELD(var_r5_2, f32 *, 0);
                            sp94 = temp_f1_7;
                            sp5C = (f64) (f32) temp_f1_7;
                            M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp5C));
                            temp_f1_8 = M2C_FIELD(var_r5_2, f32 *, 4);
                            sp90 = temp_f1_8;
                            sp58 = (f64) (f32) temp_f1_8;
                            M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp58));
                            temp_f1_9 = M2C_FIELD(var_r5_2, f32 *, 8);
                            sp8C = temp_f1_9;
                            sp54 = (f64) (f32) temp_f1_9;
                            M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp54));
                            temp_f1_10 = M2C_FIELD(var_r8, f32 *, 0);
                            sp88 = temp_f1_10;
                            sp50 = (f64) (f32) temp_f1_10;
                            M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp50));
                            temp_f1_11 = M2C_FIELD(var_r8, f32 *, 4);
                            sp84 = temp_f1_11;
                            sp4C = (f64) (f32) temp_f1_11;
                            M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp4C));
                            temp_f1_12 = M2C_FIELD(var_r8, f32 *, 8);
                            sp80 = temp_f1_12;
                            sp48 = (f64) (f32) temp_f1_12;
                            M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(sp48));
                            temp_f1_13 = M2C_FIELD(var_r3_3, f32 *, 0);
                            sp7C = temp_f1_13;
                            sp44 = (f64) (f32) temp_f1_13;
                            M2C_FIELD(var_r9_3, u8 *, 0) = (*( u8 *)(void *)&(sp44));
                            temp_f1_14 = M2C_FIELD(var_r3_3, f32 *, 4);
                            unksp78 = (unsigned char *)(u32) (temp_f1_14);
                            sp40 = (f64) (f32) temp_f1_14;
                            var_r6 -= 1;
                            var_r3_3 += 0x10;
                            var_r5_2 += 0xC;
                            var_r10_4 += 0xC;
                            var_r8 += 0xC;
                            M2C_FIELD(var_r9_3, u8 *, 1) = (*( u8 *)(void *)&(sp40));
                            var_r9_3 += 2;
                            var_ctr_10 -= 1;
                        } while (var_ctr_10 != 0);
                    }
                    var_r4_2 += var_r12_3 * 8;
                } else if (lbl_8038AC48 == M2C_FIELD(var_r3_3, f32 *, 0xC)) {
                    temp_r11_3 = var_r6 - 1;
                    var_r24_3 = var_r4_2 + 8;
                    var_r23_3 = (unsigned char *) (var_r3_3 + 0x10);
                    temp_r25_2 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r26 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r7_3 = 1;
                    temp_r12 = M2C_FIELD(var_r4_2, u16 *, 4);
                    var_ctr_11 = temp_r11_3;
                    if (temp_r11_3 != 0) {
loop_81:
                        if ((var_r7_3 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r23_3, f32 *, 4)) && (lbl_8038AC48 != M2C_FIELD(var_r23_3, f32 *, 8)) && (lbl_8038AC48 == M2C_FIELD(var_r23_3, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r24_3, u16 *, 0) == (s32) temp_r25_2) && ((s32) M2C_FIELD(var_r24_3, u16 *, 2) == (s32) temp_r26) && ((s32) M2C_FIELD(var_r24_3, u16 *, 4) == (s32) temp_r12)) {
                            var_r7_3 += 1;
                            var_r24_3 += 8;
                            var_r23_3 += 0x10;
                            var_ctr_11 -= 1;
                            if (var_ctr_11 != 0) {
                                goto loop_81;
                            }
                        }
                    }
                    M2C_FIELD(var_r9_3, s8 *, 0) = 3;
                    var_r11_3 = var_r7_3;
                    M2C_FIELD(var_r9_3, s8 *, 1) = var_r7_3;
                    M2C_FIELD(var_r9_3, s8 *, 2) = (s8) temp_r25_2;
                    M2C_FIELD(var_r9_3, s8 *, 3) = (s8) temp_r26;
                    M2C_FIELD(var_r9_3, s8 *, 4) = (s8) temp_r12;
                    var_r9_3 += 5;
                    if (var_r7_3 > 0) {
                        temp_r0_3 = (u32) var_r7_3 >> 1U;
                        var_ctr_12 = temp_r0_3;
                        if (temp_r0_3 != 0) {
                            do {
                                sp3C = (f64) M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp3C));
                                sp38 = (f64) M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp38));
                                sp34 = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp34));
                                sp30 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp30));
                                sp2C = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp2C));
                                sp28 = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(sp28));
                                sp3C = (f64) M2C_FIELD(var_r5_2, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (*( s16 *)(void *)&(sp3C));
                                sp38 = (f64) M2C_FIELD(var_r5_2, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (*( s16 *)(void *)&(sp38));
                                sp34 = (f64) M2C_FIELD(var_r5_2, f32 *, 0x14);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (*( s16 *)(void *)&(sp34));
                                sp30 = (f64) M2C_FIELD(var_r8, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (*( s16 *)(void *)&(sp30));
                                sp2C = (f64) M2C_FIELD(var_r8, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (*( s16 *)(void *)&(sp2C));
                                sp28 = (f64) M2C_FIELD(var_r8, f32 *, 0x14);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (*( s16 *)(void *)&(sp28));
                                var_r10_4 += 0x18;
                                var_ctr_12 -= 1;
                            } while (var_ctr_12 != 0);
                            var_r11_3 &= 1;
                            if (var_r11_3 != 0) {
                                goto block_93;
                            }
                        } else {
block_93:
                            var_ctr_13 = var_r11_3;
                            do {
                                sp3C = (f64) M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp3C));
                                sp38 = (f64) M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp38));
                                sp34 = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp34));
                                sp30 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp30));
                                sp2C = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp2C));
                                sp28 = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(sp28));
                                var_r10_4 += 0xC;
                                var_ctr_13 -= 1;
                            } while (var_ctr_13 != 0);
                        }
                    }
                    var_r27 = var_r3_3;
                    var_r23_4 = 0;
                    do {
                        var_r24_4 = var_r27;
                        var_r11_4 = var_r7_3;
                        if (var_r7_3 > 0) {
                            temp_r0_4 = (u32) var_r7_3 >> 3U;
                            var_ctr_14 = temp_r0_4;
                            if (temp_r0_4 != 0) {
                                do {
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0);
                                    M2C_FIELD(var_r9_3, u8 *, 0) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x10);
                                    M2C_FIELD(var_r9_3, u8 *, 1) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x20);
                                    M2C_FIELD(var_r9_3, u8 *, 2) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x30);
                                    M2C_FIELD(var_r9_3, u8 *, 3) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x40);
                                    M2C_FIELD(var_r9_3, u8 *, 4) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x50);
                                    M2C_FIELD(var_r9_3, u8 *, 5) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x60);
                                    M2C_FIELD(var_r9_3, u8 *, 6) = (*( u8 *)(void *)&(sp24));
                                    sp24 = (f64) M2C_FIELD(var_r24_4, f32 *, 0x70);
                                    var_r24_4 += 0x80;
                                    M2C_FIELD(var_r9_3, u8 *, 7) = (*( u8 *)(void *)&(sp24));
                                    var_r9_3 += 8;
                                    var_ctr_14 -= 1;
                                } while (var_ctr_14 != 0);
                                var_r11_4 &= 7;
                                if (var_r11_4 != 0) {
                                    goto block_100;
                                }
                            } else {
block_100:
                                var_ctr_15 = var_r11_4;
                                do {
                                    sp24 = (f64) *var_r24_4;
                                    var_r24_4 += 0x10;
                                    M2C_FIELD(var_r9_3, M2C_UNK *, 0) = (*( u8 *)(void *)&(sp24));
                                    var_r9_3 += 1;
                                    var_ctr_15 -= 1;
                                } while (var_ctr_15 != 0);
                            }
                        }
                        if (var_r7_3 == 1) {
                            M2C_FIELD(var_r9_3, M2C_UNK *, 0) = 0;
                            var_r9_3 += 1;
                        }
                        var_r23_4 += 1;
                        var_r27 += 4;
                    } while (var_r23_4 < 3);
                    var_r4_2 += var_r7_3 * 8;
                    var_r3_3 += var_r7_3 * 0x10;
                } else {
                    temp_r11_4 = var_r6 - 1;
                    var_r24_5 = var_r4_2 + 8;
                    var_r23_5 = (unsigned char *) (var_r3_3 + 0x10);
                    temp_r25_3 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r26_2 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r7_4 = 1;
                    temp_r27 = M2C_FIELD(var_r4_2, u16 *, 4);
                    temp_r12_2 = M2C_FIELD(var_r4_2, u16 *, 6);
                    var_ctr_16 = temp_r11_4;
                    if (temp_r11_4 != 0) {
loop_107:
                        if ((var_r7_4 < 0xFF) && (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 4)) && (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 8)) && (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r24_5, u16 *, 0) == (s32) temp_r25_3) && ((s32) M2C_FIELD(var_r24_5, u16 *, 2) == (s32) temp_r26_2) && ((s32) M2C_FIELD(var_r24_5, u16 *, 4) == (s32) temp_r27) && ((s32) M2C_FIELD(var_r24_5, u16 *, 6) == (s32) temp_r12_2)) {
                            var_r7_4 += 1;
                            var_r24_5 += 8;
                            var_r23_5 += 0x10;
                            var_ctr_16 -= 1;
                            if (var_ctr_16 != 0) {
                                goto loop_107;
                            }
                        }
                    }
                    M2C_FIELD(var_r9_3, s8 *, 0) = 4;
                    var_r11_5 = var_r7_4;
                    M2C_FIELD(var_r9_3, s8 *, 1) = var_r7_4;
                    M2C_FIELD(var_r9_3, s8 *, 2) = (s8) temp_r25_3;
                    M2C_FIELD(var_r9_3, s8 *, 3) = (s8) temp_r26_2;
                    M2C_FIELD(var_r9_3, s8 *, 4) = (s8) temp_r27;
                    M2C_FIELD(var_r9_3, s8 *, 5) = (s8) temp_r12_2;
                    var_r9_3 += 6;
                    if (var_r7_4 > 0) {
                        temp_r0_5 = (u32) var_r7_4 >> 1U;
                        var_ctr_17 = temp_r0_5;
                        if (temp_r0_5 != 0) {
                            do {
                                sp20 = (f64) M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp20));
                                sp1C = (f64) M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp1C));
                                sp18 = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp18));
                                sp14 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp14));
                                sp10 = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp10));
                                spC = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(spC));
                                sp20 = (f64) M2C_FIELD(var_r5_2, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (*( s16 *)(void *)&(sp20));
                                sp1C = (f64) M2C_FIELD(var_r5_2, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (*( s16 *)(void *)&(sp1C));
                                sp18 = (f64) M2C_FIELD(var_r5_2, f32 *, 0x14);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (*( s16 *)(void *)&(sp18));
                                sp14 = (f64) M2C_FIELD(var_r8, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (*( s16 *)(void *)&(sp14));
                                sp10 = (f64) M2C_FIELD(var_r8, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (*( s16 *)(void *)&(sp10));
                                spC = (f64) M2C_FIELD(var_r8, f32 *, 0x14);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (*( s16 *)(void *)&(spC));
                                var_r10_4 += 0x18;
                                var_ctr_17 -= 1;
                            } while (var_ctr_17 != 0);
                            var_r11_5 &= 1;
                            if (var_r11_5 != 0) {
                                goto block_120;
                            }
                        } else {
block_120:
                            var_ctr_18 = var_r11_5;
                            do {
                                sp20 = (f64) M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (*( s16 *)(void *)&(sp20));
                                sp1C = (f64) M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (*( s16 *)(void *)&(sp1C));
                                sp18 = (f64) M2C_FIELD(var_r5_2, f32 *, 8);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (*( s16 *)(void *)&(sp18));
                                sp14 = (f64) M2C_FIELD(var_r8, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (*( s16 *)(void *)&(sp14));
                                sp10 = (f64) M2C_FIELD(var_r8, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (*( s16 *)(void *)&(sp10));
                                spC = (f64) M2C_FIELD(var_r8, f32 *, 8);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (*( s16 *)(void *)&(spC));
                                var_r10_4 += 0xC;
                                var_ctr_18 -= 1;
                            } while (var_ctr_18 != 0);
                        }
                    }
                    var_r23_6 = 0;
                    var_r27_2 = var_r3_3;
                    do {
                        var_r24_6 = var_r27_2;
                        var_r11_6 = var_r7_4;
                        if (var_r7_4 > 0) {
                            temp_r0_6 = (u32) var_r7_4 >> 3U;
                            var_ctr_19 = temp_r0_6;
                            if (temp_r0_6 != 0) {
                                do {
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0);
                                    M2C_FIELD(var_r9_3, u8 *, 0) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x10);
                                    M2C_FIELD(var_r9_3, u8 *, 1) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x20);
                                    M2C_FIELD(var_r9_3, u8 *, 2) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x30);
                                    M2C_FIELD(var_r9_3, u8 *, 3) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x40);
                                    M2C_FIELD(var_r9_3, u8 *, 4) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x50);
                                    M2C_FIELD(var_r9_3, u8 *, 5) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x60);
                                    M2C_FIELD(var_r9_3, u8 *, 6) = (*( u8 *)(void *)&(sp8));
                                    sp8 = (f64) M2C_FIELD(var_r24_6, f32 *, 0x70);
                                    var_r24_6 += 0x80;
                                    M2C_FIELD(var_r9_3, u8 *, 7) = (*( u8 *)(void *)&(sp8));
                                    var_r9_3 += 8;
                                    var_ctr_19 -= 1;
                                } while (var_ctr_19 != 0);
                                var_r11_6 &= 7;
                                if (var_r11_6 != 0) {
                                    goto block_127;
                                }
                            } else {
block_127:
                                var_ctr_20 = var_r11_6;
                                do {
                                    sp8 = (f64) *var_r24_6;
                                    var_r24_6 += 0x10;
                                    M2C_FIELD(var_r9_3, M2C_UNK *, 0) = (*( u8 *)(void *)&(sp8));
                                    var_r9_3 += 1;
                                    var_ctr_20 -= 1;
                                } while (var_ctr_20 != 0);
                            }
                        }
                        if (var_r7_4 == 1) {
                            M2C_FIELD(var_r9_3, M2C_UNK *, 0) = 0;
                            var_r9_3 += 1;
                        }
                        var_r23_6 += 1;
                        var_r27_2 += 4;
                    } while (var_r23_6 < 4);
                    var_r4_2 += var_r7_4 * 8;
                    var_r3_3 += var_r7_4 * 0x10;
                }
                goto loop_133;
            }
            M2C_FIELD(var_r9_3, s8 *, 0) = 0;
            ((s32)0);
            ((s32)0);
            DCFlushRange(M2C_FIELD(arg0, f32 **, 0x60), temp_r29);
            temp_r27_2 = var_r30 + 1;
            memcpy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), f32 **, 0x210), temp_r3_2, temp_r27_2);
            fn_80160030((s32) temp_r3_2);
            DCFlushRange(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), f32 **, 0x210), temp_r27_2);
            M2C_FIELD(arg0, s8 *, 0x66) = 0xA3;
            M2C_FIELD(arg0, s8 *, 0x6E) = 0xA3;
        }
    }
}
