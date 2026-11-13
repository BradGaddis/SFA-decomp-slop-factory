#include "types.h"

extern const f32 lbl_8038AE28;
extern const f32 lbl_8038AE2C;
extern const f32 lbl_8038AE40;
extern f32 lbl_8038AE44;
extern const f32 lbl_8038AE48;
extern f32 lbl_8038AE4C;

void fn_80178E98(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f11_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f12_6;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f7_6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r8;
    s16 var_r8_3;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_5;
    s32 temp_r3;
    s32 temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r5_7;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_7;
    s32 temp_r7;
    s32 temp_r8_10;
    s32 temp_r8_3;
    s32 temp_r8_5;
    s32 temp_r8_8;
    s32 temp_r9;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_7;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r11;
    s32 var_r11_3;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7;
    s32 var_r7_5;
    s32 var_r8_2;
    s32 var_r8_4;
    s32 var_r9;
    s32 var_r9_2;
    u16 temp_r10_4;
    u16 temp_r10_7;
    u16 temp_r11;
    u16 temp_r11_2;
    u16 temp_r6_3;
    u16 temp_r6_4;
    u16 temp_r6_5;
    u16 temp_r6_6;
    u16 temp_r6_8;
    u8 temp_r0;
    void *temp_r10_3;
    void *temp_r10_6;
    u8 *temp_r12;
    u8 *temp_r12_2;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    u8 *temp_r5;
    void *temp_r5_2;
    void *temp_r5_4;
    void *temp_r5_6;
    void *temp_r5_8;
    void *temp_r5_9;
    u8 *temp_r8;
    u8 *temp_r8_11;
    void *temp_r8_2;
    void *temp_r8_4;
    u8 *temp_r8_6;
    void *temp_r8_7;
    void *temp_r8_9;
    void *temp_r9_2;
    void *temp_r9_4;
    u8 *var_r11_2;
    u8 *var_r11_4;
    u8 *var_r12;
    u8 *var_r12_2;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u8 *var_r7_4;

    temp_r7 = arg2 * 3;
    M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_8038AE2C;
    temp_r10 = arg2 * 0xC;
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_8038AE2C;
    M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_8038AE2C;
    M2C_FIELD(arg1, f32 *, 0x14) = (f32) lbl_8038AE28;
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) lbl_8038AE28;
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_8038AE28;
    M2C_FIELD(arg1, s16 *, 0x1C) = 0;
    M2C_FIELD(arg1, s16 *, 0x1A) = 0;
    M2C_FIELD(arg1, s16 *, 0x18) = 0;
    temp_r5 = M2C_FIELD(arg0, void **, 0);
    temp_r0 = (unsigned char) (*(M2C_FIELD(arg0, u8 ***, 8) + ((arg2 * 0x10) + 4)));
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1C);
    temp_r3 = temp_r6 + (M2C_FIELD(temp_r5, u16 *, 2) * 0xC);
    temp_r8 = temp_r5 + M2C_FIELD(temp_r6 + temp_r10, M2C_UNK *, 0);
    switch ((s32) temp_r0) {                        /* irregular */
    case 7:
        temp_r10_2 = M2C_FIELD(temp_r3 + temp_r10, M2C_UNK *, 0);
        var_r12 = temp_r8 + 0xC;
        var_r11 = 1;
        var_ctr = temp_r10_2 - 1;
        if (temp_r10_2 > 1) {
loop_9:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r12, u16 *, 8) == temp_f0) {
                var_r9 = var_r11 - 1;
            } else {
                var_r12 += 0xC;
                var_r11 += 1;
                var_ctr -= 1;
                if (var_ctr == 0) {
                    goto block_12;
                }
                goto loop_9;
            }
        } else {
block_12:
            var_r9 = var_r11 - 1;
        }
        if (var_r9 == -1) {
            var_r8 = 0;
        } else {
            temp_r10_3 = temp_r8 + (var_r9 * 0xC);
            temp_r11 = M2C_FIELD(temp_r10_3, u16 *, 8);
            temp_r8_2 = temp_r8 + ((var_r9 + 1) * 0xC);
            temp_f12 = (temp_f0 - (f32) temp_r11) / (f32) (M2C_FIELD(temp_r8_2, u16 *, 8) - temp_r11);
            temp_f8 = lbl_8038AE40 * temp_f12;
            temp_f4 = lbl_8038AE28 - temp_f12;
            temp_f13 = temp_f4 * temp_f4;
            var_r8 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r8_2, f32 *, 4) * ((temp_f12 - lbl_8038AE28) * (temp_f12 * temp_f12))) + ((M2C_FIELD(temp_r10_3, f32 *, 4) * (temp_f12 * temp_f13)) + ((M2C_FIELD(temp_r10_3, f32 *, 0) * ((lbl_8038AE28 + temp_f8) * temp_f13)) + (M2C_FIELD(temp_r8_2, f32 *, 0) * (temp_f12 * ((lbl_8038AE44 - temp_f8) * temp_f12))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x18) = var_r8;
        temp_r8_3 = (temp_r7 + 1) * 4;
        var_r10 = 1;
        temp_r9 = M2C_FIELD(temp_r3 + temp_r8_3, M2C_UNK *, 0);
        temp_r12 = temp_r5 + M2C_FIELD(temp_r6 + temp_r8_3, M2C_UNK *, 0);
        var_r11_2 = temp_r12 + 0xC;
        var_ctr_2 = temp_r9 - 1;
        if ((temp_r9 > 1) != 0) {
loop_17:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r11_2, u16 *, 8) == temp_f0) {
                var_r8_2 = var_r10 - 1;
            } else {
                var_r11_2 += 0xC;
                var_r10 += 1;
                var_ctr_2 -= 1;
                if (var_ctr_2 == 0) {
                    goto block_20;
                }
                goto loop_17;
            }
        } else {
block_20:
            var_r8_2 = var_r10 - 1;
        }
        if (var_r8_2 == -1) {
            var_r8_3 = 0;
        } else {
            temp_r9_2 = temp_r12 + (var_r8_2 * 0xC);
            temp_r10_4 = M2C_FIELD(temp_r9_2, u16 *, 8);
            temp_r8_4 = temp_r12 + ((var_r8_2 + 1) * 0xC);
            temp_f12_2 = (temp_f0 - (f32) temp_r10_4) / (f32) (M2C_FIELD(temp_r8_4, u16 *, 8) - temp_r10_4);
            temp_f8_2 = lbl_8038AE40 * temp_f12_2;
            temp_f4_2 = lbl_8038AE28 - temp_f12_2;
            temp_f13_2 = temp_f4_2 * temp_f4_2;
            var_r8_3 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r8_4, f32 *, 4) * ((temp_f12_2 - lbl_8038AE28) * (temp_f12_2 * temp_f12_2))) + ((M2C_FIELD(temp_r9_2, f32 *, 4) * (temp_f12_2 * temp_f13_2)) + ((M2C_FIELD(temp_r9_2, f32 *, 0) * ((lbl_8038AE28 + temp_f8_2) * temp_f13_2)) + (M2C_FIELD(temp_r8_4, f32 *, 0) * (temp_f12_2 * ((lbl_8038AE44 - temp_f8_2) * temp_f12_2))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x1A) = var_r8_3;
        temp_r8_5 = (temp_r7 + 2) * 4;
        var_r7 = 1;
        temp_r6_2 = M2C_FIELD(temp_r3 + temp_r8_5, M2C_UNK *, 0);
        temp_r8_6 = temp_r5 + M2C_FIELD(temp_r6 + temp_r8_5, M2C_UNK *, 0);
        var_r5 = temp_r8_6 + 0xC;
        var_ctr_3 = temp_r6_2 - 1;
        if (temp_r6_2 > 1) {
loop_25:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r5, u16 *, 8) == temp_f0) {
                var_r3 = var_r7 - 1;
            } else {
                var_r5 += 0xC;
                var_r7 += 1;
                var_ctr_3 -= 1;
                if (var_ctr_3 == 0) {
                    goto block_28;
                }
                goto loop_25;
            }
        } else {
block_28:
            var_r3 = var_r7 - 1;
        }
        if (var_r3 == -1) {
            var_r0 = 0;
        } else {
            temp_r5_2 = temp_r8_6 + (var_r3 * 0xC);
            temp_r6_3 = M2C_FIELD(temp_r5_2, u16 *, 8);
            temp_r3_2 = temp_r8_6 + ((var_r3 + 1) * 0xC);
            temp_f11 = (temp_f0 - (f32) temp_r6_3) / (f32) (M2C_FIELD(temp_r3_2, u16 *, 8) - temp_r6_3);
            temp_f7 = lbl_8038AE40 * temp_f11;
            temp_f3 = lbl_8038AE28 - temp_f11;
            temp_f12_3 = temp_f3 * temp_f3;
            var_r0 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r3_2, f32 *, 4) * ((temp_f11 - lbl_8038AE28) * (temp_f11 * temp_f11))) + ((M2C_FIELD(temp_r5_2, f32 *, 4) * (temp_f11 * temp_f12_3)) + ((M2C_FIELD(temp_r5_2, f32 *, 0) * ((lbl_8038AE28 + temp_f7) * temp_f12_3)) + (M2C_FIELD(temp_r3_2, f32 *, 0) * (temp_f11 * ((lbl_8038AE44 - temp_f7) * temp_f11))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x1C) = var_r0;
        return;
    case 4:
        temp_r5_3 = M2C_FIELD(temp_r3 + temp_r10, M2C_UNK *, 0);
        var_r7_2 = temp_r8 + 0xC;
        var_r6 = 1;
        var_ctr_4 = temp_r5_3 - 1;
        if (temp_r5_3 > 1) {
loop_34:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r7_2, u16 *, 8) == temp_f0) {
                var_r3_2 = var_r6 - 1;
            } else {
                var_r7_2 += 0xC;
                var_r6 += 1;
                var_ctr_4 -= 1;
                if (var_ctr_4 == 0) {
                    goto block_37;
                }
                goto loop_34;
            }
        } else {
block_37:
            var_r3_2 = var_r6 - 1;
        }
        if (var_r3_2 == -1) {
            var_r0_2 = 0;
        } else {
            temp_r5_4 = temp_r8 + (var_r3_2 * 0xC);
            temp_r6_4 = M2C_FIELD(temp_r5_4, u16 *, 8);
            temp_r3_3 = temp_r8 + ((var_r3_2 + 1) * 0xC);
            temp_f11_2 = (temp_f0 - (f32) temp_r6_4) / (f32) (M2C_FIELD(temp_r3_3, u16 *, 8) - temp_r6_4);
            temp_f7_2 = lbl_8038AE40 * temp_f11_2;
            temp_f3_2 = lbl_8038AE28 - temp_f11_2;
            temp_f12_4 = temp_f3_2 * temp_f3_2;
            var_r0_2 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r3_3, f32 *, 4) * ((temp_f11_2 - lbl_8038AE28) * (temp_f11_2 * temp_f11_2))) + ((M2C_FIELD(temp_r5_4, f32 *, 4) * (temp_f11_2 * temp_f12_4)) + ((M2C_FIELD(temp_r5_4, f32 *, 0) * ((lbl_8038AE28 + temp_f7_2) * temp_f12_4)) + (M2C_FIELD(temp_r3_3, f32 *, 0) * (temp_f11_2 * ((lbl_8038AE44 - temp_f7_2) * temp_f11_2))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x18) = var_r0_2;
        return;
    case 5:
        temp_r5_5 = M2C_FIELD(temp_r3 + temp_r10, M2C_UNK *, 0);
        var_r7_3 = temp_r8 + 0xC;
        var_r6_2 = 1;
        var_ctr_5 = temp_r5_5 - 1;
        if (temp_r5_5 > 1) {
loop_43:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r7_3, u16 *, 8) == temp_f0) {
                var_r3_3 = var_r6_2 - 1;
            } else {
                var_r7_3 += 0xC;
                var_r6_2 += 1;
                var_ctr_5 -= 1;
                if (var_ctr_5 == 0) {
                    goto block_46;
                }
                goto loop_43;
            }
        } else {
block_46:
            var_r3_3 = var_r6_2 - 1;
        }
        if (var_r3_3 == -1) {
            var_r0_3 = 0;
        } else {
            temp_r5_6 = temp_r8 + (var_r3_3 * 0xC);
            temp_r6_5 = M2C_FIELD(temp_r5_6, u16 *, 8);
            temp_r3_4 = temp_r8 + ((var_r3_3 + 1) * 0xC);
            temp_f11_3 = (temp_f0 - (f32) temp_r6_5) / (f32) (M2C_FIELD(temp_r3_4, u16 *, 8) - temp_r6_5);
            temp_f7_3 = lbl_8038AE40 * temp_f11_3;
            temp_f3_3 = lbl_8038AE28 - temp_f11_3;
            temp_f12_5 = temp_f3_3 * temp_f3_3;
            var_r0_3 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r3_4, f32 *, 4) * ((temp_f11_3 - lbl_8038AE28) * (temp_f11_3 * temp_f11_3))) + ((M2C_FIELD(temp_r5_6, f32 *, 4) * (temp_f11_3 * temp_f12_5)) + ((M2C_FIELD(temp_r5_6, f32 *, 0) * ((lbl_8038AE28 + temp_f7_3) * temp_f12_5)) + (M2C_FIELD(temp_r3_4, f32 *, 0) * (temp_f11_3 * ((lbl_8038AE44 - temp_f7_3) * temp_f11_3))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x1A) = var_r0_3;
        return;
    case 6:
        temp_r5_7 = M2C_FIELD(temp_r3 + temp_r10, M2C_UNK *, 0);
        var_r7_4 = temp_r8 + 0xC;
        var_r6_3 = 1;
        var_ctr_6 = temp_r5_7 - 1;
        if (temp_r5_7 > 1) {
loop_52:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r7_4, u16 *, 8) == temp_f0) {
                var_r3_4 = var_r6_3 - 1;
            } else {
                var_r7_4 += 0xC;
                var_r6_3 += 1;
                var_ctr_6 -= 1;
                if (var_ctr_6 == 0) {
                    goto block_55;
                }
                goto loop_52;
            }
        } else {
block_55:
            var_r3_4 = var_r6_3 - 1;
        }
        if (var_r3_4 == -1) {
            var_r0_4 = 0;
        } else {
            temp_r5_8 = temp_r8 + (var_r3_4 * 0xC);
            temp_r6_6 = M2C_FIELD(temp_r5_8, u16 *, 8);
            temp_r3_5 = temp_r8 + ((var_r3_4 + 1) * 0xC);
            temp_f11_4 = (temp_f0 - (f32) temp_r6_6) / (f32) (M2C_FIELD(temp_r3_5, u16 *, 8) - temp_r6_6);
            temp_f7_4 = lbl_8038AE40 * temp_f11_4;
            temp_f3_4 = lbl_8038AE28 - temp_f11_4;
            temp_f12_6 = temp_f3_4 * temp_f3_4;
            var_r0_4 = (s16) ((lbl_8038AE48 * ((M2C_FIELD(temp_r3_5, f32 *, 4) * ((temp_f11_4 - lbl_8038AE28) * (temp_f11_4 * temp_f11_4))) + ((M2C_FIELD(temp_r5_8, f32 *, 4) * (temp_f11_4 * temp_f12_6)) + ((M2C_FIELD(temp_r5_8, f32 *, 0) * ((lbl_8038AE28 + temp_f7_4) * temp_f12_6)) + (M2C_FIELD(temp_r3_5, f32 *, 0) * (temp_f11_4 * ((lbl_8038AE44 - temp_f7_4) * temp_f11_4))))))) / lbl_8038AE4C);
        }
        M2C_FIELD(arg1, s16 *, 0x1C) = var_r0_4;
        return;
    case 11:
        temp_r10_5 = M2C_FIELD(temp_r3 + temp_r10, M2C_UNK *, 0);
        var_r12_2 = temp_r8 + 0xC;
        var_r11_3 = 1;
        var_ctr_7 = temp_r10_5 - 1;
        if (temp_r10_5 > 1) {
loop_61:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r12_2, u16 *, 8) == temp_f0) {
                var_r9_2 = var_r11_3 - 1;
            } else {
                var_r12_2 += 0xC;
                var_r11_3 += 1;
                var_ctr_7 -= 1;
                if (var_ctr_7 == 0) {
                    goto block_64;
                }
                goto loop_61;
            }
        } else {
block_64:
            var_r9_2 = var_r11_3 - 1;
        }
        if (var_r9_2 == -1) {
            var_f1 = lbl_8038AE2C;
        } else {
            temp_r10_6 = temp_r8 + (var_r9_2 * 0xC);
            temp_r11_2 = M2C_FIELD(temp_r10_6, u16 *, 8);
            temp_r8_7 = temp_r8 + ((var_r9_2 + 1) * 0xC);
            temp_f10 = (temp_f0 - (f32) temp_r11_2) / (f32) (M2C_FIELD(temp_r8_7, u16 *, 8) - temp_r11_2);
            temp_f7_5 = lbl_8038AE40 * temp_f10;
            temp_f3_5 = lbl_8038AE28 - temp_f10;
            temp_f11_5 = temp_f3_5 * temp_f3_5;
            var_f1 = (M2C_FIELD(temp_r8_7, f32 *, 4) * ((temp_f10 - lbl_8038AE28) * (temp_f10 * temp_f10))) + ((M2C_FIELD(temp_r10_6, f32 *, 4) * (temp_f10 * temp_f11_5)) + ((M2C_FIELD(temp_r10_6, f32 *, 0) * ((lbl_8038AE28 + temp_f7_5) * temp_f11_5)) + (M2C_FIELD(temp_r8_7, f32 *, 0) * (temp_f10 * ((lbl_8038AE44 - temp_f7_5) * temp_f10)))));
        }
        M2C_FIELD(arg1, f32 *, 0) = var_f1;
        temp_r8_8 = (temp_r7 + 1) * 4;
        var_r10_2 = 1;
        temp_r9_3 = M2C_FIELD(temp_r3 + temp_r8_8, M2C_UNK *, 0);
        temp_r12_2 = temp_r5 + M2C_FIELD(temp_r6 + temp_r8_8, M2C_UNK *, 0);
        var_r11_4 = temp_r12_2 + 0xC;
        var_ctr_8 = temp_r9_3 - 1;
        if (temp_r9_3 > 1) {
loop_69:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r11_4, u16 *, 8) == temp_f0) {
                var_r8_4 = var_r10_2 - 1;
            } else {
                var_r11_4 += 0xC;
                var_r10_2 += 1;
                var_ctr_8 -= 1;
                if (var_ctr_8 == 0) {
                    goto block_72;
                }
                goto loop_69;
            }
        } else {
block_72:
            var_r8_4 = var_r10_2 - 1;
        }
        if (var_r8_4 == -1) {
            var_f1_2 = lbl_8038AE2C;
        } else {
            temp_r9_4 = temp_r12_2 + (var_r8_4 * 0xC);
            temp_r10_7 = M2C_FIELD(temp_r9_4, u16 *, 8);
            temp_r8_9 = temp_r12_2 + ((var_r8_4 + 1) * 0xC);
            temp_f10_2 = (temp_f0 - (f32) temp_r10_7) / (f32) (M2C_FIELD(temp_r8_9, u16 *, 8) - temp_r10_7);
            temp_f7_6 = lbl_8038AE40 * temp_f10_2;
            temp_f3_6 = lbl_8038AE28 - temp_f10_2;
            temp_f11_6 = temp_f3_6 * temp_f3_6;
            var_f1_2 = (M2C_FIELD(temp_r8_9, f32 *, 4) * ((temp_f10_2 - lbl_8038AE28) * (temp_f10_2 * temp_f10_2))) + ((M2C_FIELD(temp_r9_4, f32 *, 4) * (temp_f10_2 * temp_f11_6)) + ((M2C_FIELD(temp_r9_4, f32 *, 0) * ((lbl_8038AE28 + temp_f7_6) * temp_f11_6)) + (M2C_FIELD(temp_r8_9, f32 *, 0) * (temp_f10_2 * ((lbl_8038AE44 - temp_f7_6) * temp_f10_2)))));
        }
        M2C_FIELD(arg1, f32 *, 4) = var_f1_2;
        temp_r8_10 = (temp_r7 + 2) * 4;
        var_r7_5 = 1;
        temp_r6_7 = M2C_FIELD(temp_r3 + temp_r8_10, M2C_UNK *, 0);
        temp_r8_11 = temp_r5 + M2C_FIELD(temp_r6 + temp_r8_10, M2C_UNK *, 0);
        var_r5_2 = temp_r8_11 + 0xC;
        var_ctr_9 = temp_r6_7 - 1;
        if (temp_r6_7 > 1) {
loop_77:
            ((s32)0);
            if ((f32) M2C_FIELD(var_r5_2, u16 *, 8) == temp_f0) {
                var_r3_5 = var_r7_5 - 1;
            } else {
                var_r5_2 += 0xC;
                var_r7_5 += 1;
                var_ctr_9 -= 1;
                if (var_ctr_9 == 0) {
                    goto block_80;
                }
                goto loop_77;
            }
        } else {
block_80:
            var_r3_5 = var_r7_5 - 1;
        }
        if (var_r3_5 == -1) {
            var_f0 = lbl_8038AE2C;
        } else {
            temp_r5_9 = temp_r8_11 + (var_r3_5 * 0xC);
            temp_r6_8 = M2C_FIELD(temp_r5_9, u16 *, 8);
            temp_r3_6 = temp_r8_11 + ((var_r3_5 + 1) * 0xC);
            temp_f9 = (temp_f0 - (f32) temp_r6_8) / (f32) (M2C_FIELD(temp_r3_6, u16 *, 8) - temp_r6_8);
            temp_f10_3 = lbl_8038AE40 * temp_f9;
            temp_f4_3 = lbl_8038AE28 - temp_f9;
            temp_f4_4 = temp_f4_3 * temp_f4_3;
            var_f0 = (M2C_FIELD(temp_r3_6, f32 *, 4) * ((temp_f9 - lbl_8038AE28) * (temp_f9 * temp_f9))) + ((M2C_FIELD(temp_r5_9, f32 *, 4) * (temp_f9 * temp_f4_4)) + ((M2C_FIELD(temp_r5_9, f32 *, 0) * ((lbl_8038AE28 + temp_f10_3) * temp_f4_4)) + (M2C_FIELD(temp_r3_6, f32 *, 0) * (temp_f9 * ((lbl_8038AE44 - temp_f10_3) * temp_f9)))));
        }
        M2C_FIELD(arg1, f32 *, 8) = var_f0;
        return;
    }
}
