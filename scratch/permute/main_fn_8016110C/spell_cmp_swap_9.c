#include "types.h"

extern M2C_UNK memcpy();                   /* extern */
extern const f32 lbl_8038AC48;
extern f32 lbl_8038AC4C;

u32 fn_8016110C(u32 arg0) {
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 *temp_r4;
    f32 *var_r10_4;
    f32 *var_r3;
    f32 *var_r5_2;
    f32 *var_r8;
    f32 temp_f0;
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
    u32 temp_r3;
    u32 var_ctr_12;
    u32 var_ctr_14;
    u32 var_ctr_17;
    u32 var_ctr_19;
    u32 var_ctr_7;
    u32 var_r9_3;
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
    u8 *var_r24_4;
    u8 *var_r3_3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r9_2;

    u8 *sp60;
    u8 *sp64;
    u8 *sp68;
    u8 *sp6C;
    u8 *sp70;
    u8 *sp74;
    u8 *sp5C;
    u8 *sp3C;
    u8 *sp40;
    u8 *sp44;
    u8 *sp48;
    u8 *sp4C;
    u8 *sp50;
    u8 *sp54;
    u8 *sp58;
    u8 *sp34;
    u8 *sp38;
    u8 *sp28;
    u8 *sp2C;
    u8 *sp30;
    u8 *sp24;
    u8 *spC;
    u8 *sp10;
    u8 *sp14;
    u8 *sp18;
    u8 *sp1C;
    u8 *sp20;
    u8 *sp8;
    var_r3 = M2C_FIELD(arg0, f32 **, 0x24);
    if (var_r3 != NULL) {
        var_r4 = M2C_FIELD(var_r3, void **, 0x210);
        temp_r0 = M2C_FIELD(arg0, u16 *, 0x64) * 3;
        var_r5 = M2C_FIELD(var_r3, void **, 0x218);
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
            M2C_FIELD(M2C_FIELD(arg0, f32 **, 0x24), s8 *, 0xA) = 1;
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
                        if (var_r3_2 < 0xFF) {
                            if (lbl_8038AC48 == M2C_FIELD(var_r10, f32 *, 4)) {
                                if ((s32) *var_r9 == (s32) M2C_FIELD(var_r5, u16 *, 0)) {
                                    var_r3_2 += 1;
                                    var_r9 += 8;
                                    var_r10 += 0x10;
                                    var_ctr_2 -= 1;
                                    if (var_ctr_2 != 0) {
                                        goto loop_9;
                                    }
                                }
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
                        if (var_r3_2 < 0xFF) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r10_2, f32 *, 4)) {
                                if (lbl_8038AC48 == M2C_FIELD(var_r10_2, f32 *, 8)) {
                                    if ((s32) M2C_FIELD(var_r9_2, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) {
                                        if ((s32) M2C_FIELD(var_r9_2, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2)) {
                                            var_r3_2 += 1;
                                            var_r9_2 += 8;
                                            var_r10_2 += 0x10;
                                            var_ctr_3 -= 1;
                                            if (var_ctr_3 != 0) {
                                                goto loop_16;
                                            }
                                        }
                                    }
                                }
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
                        if (var_r3_2 < 0xFF) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r11, f32 *, 4)) {
                                if (lbl_8038AC48 != M2C_FIELD(var_r11, f32 *, 8)) {
                                    if (lbl_8038AC48 == M2C_FIELD(var_r11, f32 *, 0xC)) {
                                        if ((s32) M2C_FIELD(var_r10_3, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) {
                                            if ((s32) M2C_FIELD(var_r10_3, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2)) {
                                                if ((s32) M2C_FIELD(var_r10_3, u16 *, 4) == (s32) M2C_FIELD(var_r5, u16 *, 4)) {
                                                    var_r3_2 += 1;
                                                    var_r10_3 += 8;
                                                    var_r11 += 0x10;
                                                    var_ctr_4 -= 1;
                                                    if (var_ctr_4 != 0) {
                                                        goto loop_25;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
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
                        if (var_r3_2 < 0xFF) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 4)) {
                                if (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 8)) {
                                    if (lbl_8038AC48 != M2C_FIELD(var_r12, f32 *, 0xC)) {
                                        if ((s32) M2C_FIELD(var_r11_2, u16 *, 0) == (s32) M2C_FIELD(var_r5, u16 *, 0)) {
                                            if ((s32) M2C_FIELD(var_r11_2, u16 *, 2) == (s32) M2C_FIELD(var_r5, u16 *, 2)) {
                                                if ((s32) M2C_FIELD(var_r11_2, u16 *, 4) == (s32) M2C_FIELD(var_r5, u16 *, 4)) {
                                                    if ((s32) M2C_FIELD(var_r11_2, u16 *, 6) == (s32) M2C_FIELD(var_r5, u16 *, 6)) {
                                                        var_r3_2 += 1;
                                                        var_r11_2 += 8;
                                                        var_r12 += 0x10;
                                                        var_ctr_5 -= 1;
                                                        if (var_ctr_5 != 0) {
                                                            goto loop_37;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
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
            temp_r3 = fn_8015FFD4(var_r30 + 1);
            var_r5_2 = M2C_FIELD(arg0, f32 **, 0x60);
            var_r9_3 = temp_r3;
            var_r10_4 = var_r5_2;
            if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) != 0) {
                var_r8 = M2C_FIELD(arg0, f32 **, 0x68);
            } else {
                var_r8 = var_r5_2;
            }
            temp_r4 = M2C_FIELD(arg0, f32 **, 0x24);
            var_r6 = M2C_FIELD(arg0, u16 *, 0x64);
            var_r3_3 = M2C_FIELD(temp_r4, void **, 0x210);
            var_r4_2 = M2C_FIELD(temp_r4, void **, 0x218);
loop_133:
            if ((s32) var_r6 != 0) {
                if (lbl_8038AC48 == M2C_FIELD(var_r3_3, f32 *, 4)) {
                    temp_r7 = var_r6 - 1;
                    var_r24 = (unsigned short *) (var_r4_2 + 8);
                    var_r23 = var_r3_3 + 0x10;
                    temp_r11 = M2C_FIELD(var_r4_2, u16 *, 0);
                    var_r12_2 = 1;
                    var_ctr_6 = temp_r7;
                    if (temp_r7 != 0) {
loop_57:
                        if (var_r12_2 < 0xFF) {
                            if (lbl_8038AC48 == M2C_FIELD(var_r23, f32 *, 4)) {
                                if ((s32) *var_r24 == (s32) temp_r11) {
                                    var_r12_2 += 1;
                                    var_r24 += 8;
                                    var_r23 += 0x10;
                                    var_ctr_6 -= 1;
                                    if (var_ctr_6 != 0) {
                                        goto loop_57;
                                    }
                                }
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
                                sp9C = M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp74);
                                sp98 = M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp70);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp6C);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp68);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp64);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (sp60);
                                sp9C = M2C_FIELD(var_r5_2, f32 *, 0xC);
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (short) (sp74);
                                sp98 = M2C_FIELD(var_r5_2, f32 *, 0x10);
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (short) (sp70);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (short) (sp6C);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (short) (sp68);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (short) (sp64);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (short) (sp60);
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
                                sp9C = M2C_FIELD(var_r5_2, f32 *, 0);
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp74);
                                sp98 = M2C_FIELD(var_r5_2, f32 *, 4);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp70);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp6C);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp68);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp64);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (sp60);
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
                    var_r23_2 = var_r3_3 + 0x10;
                    temp_r11_2 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r7_2 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r12_3 = 1;
                    var_ctr_9 = temp_r25;
                    if (temp_r25 != 0) {
loop_70:
                        if (var_r12_3 < 0xFF) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r23_2, f32 *, 4)) {
                                if (lbl_8038AC48 == M2C_FIELD(var_r23_2, f32 *, 8)) {
                                    if ((s32) M2C_FIELD(var_r24_2, u16 *, 0) == (s32) temp_r11_2) {
                                        if ((s32) M2C_FIELD(var_r24_2, u16 *, 2) == (s32) temp_r7_2) {
                                            var_r12_3 += 1;
                                            var_r24_2 += 8;
                                            var_r23_2 += 0x10;
                                            var_ctr_9 -= 1;
                                            if (var_ctr_9 != 0) {
                                                goto loop_70;
                                            }
                                        }
                                    }
                                }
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
                            sp94 = M2C_FIELD(var_r5_2, f32 *, 0);
                            M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp5C);
                            sp90 = M2C_FIELD(var_r5_2, f32 *, 4);
                            M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp58);
                            sp8C = M2C_FIELD(var_r5_2, f32 *, 8);
                            M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp54);
                            sp88 = M2C_FIELD(var_r8, f32 *, 0);
                            M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp50);
                            sp84 = M2C_FIELD(var_r8, f32 *, 4);
                            M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp4C);
                            sp80 = M2C_FIELD(var_r8, f32 *, 8);
                            M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (sp48);
                            sp7C = M2C_FIELD(var_r3_3, f32 *, 0);
                            M2C_FIELD(var_r9_3, u8 *, 0) = (unsigned char) (sp44);
                            sp78 = M2C_FIELD(var_r3_3, f32 *, 4);
                            var_r6 -= 1;
                            var_r3_3 += 0x10;
                            var_r5_2 += 0xC;
                            var_r10_4 += 0xC;
                            var_r8 += 0xC;
                            M2C_FIELD(var_r9_3, u8 *, 1) = (unsigned char) (sp40);
                            var_r9_3 += 2;
                            var_ctr_10 -= 1;
                        } while (var_ctr_10 != 0);
                    }
                    var_r4_2 += var_r12_3 * 8;
                } else if (lbl_8038AC48 == M2C_FIELD(var_r3_3, f32 *, 0xC)) {
                    temp_r11_3 = var_r6 - 1;
                    var_r24_3 = var_r4_2 + 8;
                    var_r23_3 = var_r3_3 + 0x10;
                    temp_r25_2 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r26 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r7_3 = 1;
                    temp_r12 = M2C_FIELD(var_r4_2, u16 *, 4);
                    var_ctr_11 = temp_r11_3;
                    if (temp_r11_3 != 0) {
loop_81:
                        if (0xFF > var_r7_3) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r23_3, f32 *, 4)) {
                                if (lbl_8038AC48 != M2C_FIELD(var_r23_3, f32 *, 8)) {
                                    if (lbl_8038AC48 == M2C_FIELD(var_r23_3, f32 *, 0xC)) {
                                        if ((s32) M2C_FIELD(var_r24_3, u16 *, 0) == (s32) temp_r25_2) {
                                            if ((s32) M2C_FIELD(var_r24_3, u16 *, 2) == (s32) temp_r26) {
                                                if ((s32) M2C_FIELD(var_r24_3, u16 *, 4) == (s32) temp_r12) {
                                                    var_r7_3 += 1;
                                                    var_r24_3 += 8;
                                                    var_r23_3 += 0x10;
                                                    var_ctr_11 -= 1;
                                                    if (var_ctr_11 != 0) {
                                                        goto loop_81;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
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
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp3C);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp38);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp34);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp30);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp2C);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (sp28);
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (short) (sp3C);
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (short) (sp38);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (short) (sp34);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (short) (sp30);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (short) (sp2C);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (short) (sp28);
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
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp3C);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp38);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp34);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp30);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp2C);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (sp28);
                                var_r10_4 += 0xC;
                                var_ctr_13 -= 1;
                            } while (var_ctr_13 != 0);
                        }
                    }
                    var_r23_4 = 0;
                    do {
                        var_r11_4 = var_r7_3;
                        if (var_r7_3 > 0) {
                            temp_r0_4 = (u32) var_r7_3 >> 3U;
                            var_ctr_14 = temp_r0_4;
                            if (temp_r0_4 != 0) {
                                do {
                                    M2C_FIELD(var_r9_3, u8 *, 0) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 1) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 2) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 3) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 4) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 5) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 6) = (unsigned char) (sp24);
                                    M2C_FIELD(var_r9_3, u8 *, 7) = (unsigned char) (sp24);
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
                                    M2C_FIELD(var_r9_3, M2C_UNK *, 0) = (int) (sp24);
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
                    } while (var_r23_4 < 3);
                    var_r4_2 += var_r7_3 * 8;
                    var_r3_3 += var_r7_3 * 0x10;
                } else {
                    temp_r11_4 = var_r6 - 1;
                    var_r24_4 = var_r4_2 + 8;
                    var_r23_5 = var_r3_3 + 0x10;
                    temp_r25_3 = M2C_FIELD(var_r4_2, u16 *, 0);
                    temp_r26_2 = M2C_FIELD(var_r4_2, u16 *, 2);
                    var_r7_4 = 1;
                    temp_r27 = M2C_FIELD(var_r4_2, u16 *, 4);
                    temp_r12_2 = M2C_FIELD(var_r4_2, u16 *, 6);
                    var_ctr_16 = temp_r11_4;
                    if (temp_r11_4 != 0) {
loop_107:
                        if (var_r7_4 < 0xFF) {
                            if (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 4)) {
                                if (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 8)) {
                                    if (lbl_8038AC48 != M2C_FIELD(var_r23_5, f32 *, 0xC)) {
                                        if ((s32) M2C_FIELD(var_r24_4, u16 *, 0) == (s32) temp_r25_3) {
                                            if ((s32) M2C_FIELD(var_r24_4, u16 *, 2) == (s32) temp_r26_2) {
                                                if ((s32) M2C_FIELD(var_r24_4, u16 *, 4) == (s32) temp_r27) {
                                                    if ((s32) M2C_FIELD(var_r24_4, u16 *, 6) == (s32) temp_r12_2) {
                                                        var_r7_4 += 1;
                                                        var_r24_4 += 8;
                                                        var_r23_5 += 0x10;
                                                        var_ctr_16 -= 1;
                                                        if (var_ctr_16 != 0) {
                                                            goto loop_107;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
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
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp20);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp1C);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp18);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp14);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp10);
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (spC);
                                M2C_FIELD(var_r10_4, s16 *, 0xC) = (short) (sp20);
                                M2C_FIELD(var_r10_4, s16 *, 0xE) = (short) (sp1C);
                                M2C_FIELD(var_r10_4, s16 *, 0x10) = (short) (sp18);
                                M2C_FIELD(var_r10_4, s16 *, 0x12) = (short) (sp14);
                                M2C_FIELD(var_r10_4, s16 *, 0x14) = (short) (sp10);
                                var_r6 -= 2;
                                var_r5_2 += 0x18;
                                var_r8 += 0x18;
                                M2C_FIELD(var_r10_4, s16 *, 0x16) = (short) (spC);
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
                                M2C_FIELD(var_r10_4, s16 *, 0) = (short) (sp20);
                                M2C_FIELD(var_r10_4, s16 *, 2) = (short) (sp1C);
                                M2C_FIELD(var_r10_4, s16 *, 4) = (short) (sp18);
                                M2C_FIELD(var_r10_4, s16 *, 6) = (short) (sp14);
                                M2C_FIELD(var_r10_4, s16 *, 8) = (short) (sp10);
                                var_r6 -= 1;
                                var_r5_2 += 0xC;
                                var_r8 += 0xC;
                                M2C_FIELD(var_r10_4, s16 *, 0xA) = (short) (spC);
                                var_r10_4 += 0xC;
                                var_ctr_18 -= 1;
                            } while (var_ctr_18 != 0);
                        }
                    }
                    var_r23_6 = 0;
                    do {
                        var_r11_6 = var_r7_4;
                        if (var_r7_4 > 0) {
                            temp_r0_6 = (u32) var_r7_4 >> 3U;
                            var_ctr_19 = temp_r0_6;
                            if (temp_r0_6 != 0) {
                                do {
                                    M2C_FIELD(var_r9_3, u8 *, 0) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 1) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 2) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 3) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 4) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 5) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 6) = (unsigned char) (sp8);
                                    M2C_FIELD(var_r9_3, u8 *, 7) = (unsigned char) (sp8);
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
                                    M2C_FIELD(var_r9_3, M2C_UNK *, 0) = (int) (sp8);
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
            memcpy(M2C_FIELD(M2C_FIELD(arg0, f32 **, 0x24), void **, 0x210), temp_r3, temp_r27_2);
            fn_80160030((s32) temp_r3);
            var_r3 = (float *) (DCFlushRange(M2C_FIELD(M2C_FIELD(arg0, f32 **, 0x24), void **, 0x210), temp_r27_2));
            M2C_FIELD(arg0, s8 *, 0x66) = 0xA3;
            M2C_FIELD(arg0, s8 *, 0x6E) = 0xA3;
        }
    }
    return (u32) var_r3;
}
