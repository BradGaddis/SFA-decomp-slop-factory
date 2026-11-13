#include "types.h"

M2C_UNK fn_11_33D20(s8, s8);                        /* extern */
s32 fn_11_33E64(u8, f32 *, s32, s32, f32);          /* extern */
void *fn_11_34440(u8, s16);                         /* extern */
M2C_UNK fn_11_34C88(void *, f32 *, s32);            /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1538;
__declspec(section ".data") extern f32 lbl_11_rodata_153C;
__declspec(section ".data") extern f32 lbl_11_rodata_1540;
__declspec(section ".data") extern f32 lbl_11_rodata_1544;
__declspec(section ".data") extern f32 lbl_11_rodata_1548;
__declspec(section ".data") extern f32 lbl_11_rodata_154C;
__declspec(section ".data") extern f32 lbl_11_rodata_1550;
__declspec(section ".data") extern f32 lbl_11_rodata_1554;
__declspec(section ".data") extern f32 lbl_11_rodata_1558;
__declspec(section ".data") extern f32 lbl_11_rodata_155C;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern f32 lbl_80385B08;
extern u8 *lbl_80386450;

void fn_11_39544(void *arg0) {
    s32 sp20;
    s32 sp18;
    s32 sp10;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    s16 temp_r7;
    s32 *var_r26;
    s32 *var_r27;
    s32 *var_r28;
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r16;
    s32 var_r18;
    s32 var_r18_2;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r22_2;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25;
    u16 temp_r3_3;
    u16 temp_r3_4;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_3;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;
    u8 *var_r19_3;
    u8 *var_r22;
    u8 *var_r23;
    u8 *var_r3;
    u8 *var_r3_2;

    u8 *spC;
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + lbl_80385B08);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x140);
    if ((temp_f0 > temp_f1) != 0) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (temp_f0 - temp_f1);
    }
    var_r25 = 0;
    var_r24 = 0;
    var_r23 = arg0;
    M2C_FIELD(arg0, s16 *, 0x44) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC);
    var_r22 = arg0;
    var_r29 = &sp18;
    var_r28 = &sp20;
    var_r27 = &sp10;
    var_r26 = &sp8;
    M2C_FIELD(arg0, s16 *, 0x46) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA);
    var_r20 = 0;
    do {
        var_r18 = 0;
        *var_r29 = 0;
        *var_r28 = 0;
        *var_r27 = 0;
        *var_r26 = 0;
        if ((s16) *(lbl_80386450 + (var_r25 + 0x128)) != 0) {
            var_r19 = 0;
loop_6:
            if (var_r19 < (s16) *(var_r25 + (lbl_80386450 + 0x128))) {
                temp_r4 = (void *) (*(var_r24 + (lbl_80386450 + var_r18 + 0x12C)));
                temp_r3 = fn_11_34440(M2C_FIELD(temp_r4, u8 *, 0xE), M2C_FIELD(temp_r4, s16 *, 0xA));
                var_r18 += 4;
                M2C_FIELD(temp_r3, s16 *, 2) = (s16) (M2C_FIELD(temp_r3, s16 *, 2) + (s8) M2C_FIELD(temp_r3, u8 *, 9));
                var_r19 += 1;
                M2C_FIELD(temp_r3, s16 *, 0) = (s16) (M2C_FIELD(temp_r3, s16 *, 0) - (s8) M2C_FIELD(temp_r3, u8 *, 9));
                M2C_FIELD(temp_r3, u8 *, 9) = 0U;
                temp_r5 = M2C_FIELD(temp_r3, u8 *, 0xB);
                temp_r7 = M2C_FIELD(temp_r3, s16 *, 2);
                *var_r29 += (s8) M2C_FIELD(temp_r3, u8 *, 0xB);
                *var_r28 += temp_r7;
                *var_r26 += (s8) temp_r5;
                *var_r27 += (s8) temp_r5 - temp_r7;
                goto loop_6;
            }
            if (var_r20 == 1) {
                var_r19_2 = 0;
                var_r18_2 = 0;
                var_r3 = fn_11_34440((M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) * 0x10) | 1, 0);
                var_ctr = 0x80;
                do {
                    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 4);
                    if (temp_r5_2 & ~0xFFFFFFEF) {
                        if (temp_r5_2 & 8) {
                            var_r19_2 += M2C_FIELD(var_r3, s16 *, 0) - (s8) M2C_FIELD(var_r3, u8 *, 8);
                        } else {
                            var_r18_2 += M2C_FIELD(var_r3, s16 *, 0) - (s8) M2C_FIELD(var_r3, u8 *, 8);
                        }
                    }
                    temp_r5_3 = M2C_FIELD(var_r3, u8 *, 0x10);
                    if (temp_r5_3 & 0x10) {
                        if (temp_r5_3 & 8) {
                            var_r19_2 += M2C_FIELD(var_r3, s16 *, 0xC) - (s8) M2C_FIELD(var_r3, u8 *, 0x14);
                        } else {
                            var_r18_2 += M2C_FIELD(var_r3, s16 *, 0xC) - (s8) M2C_FIELD(var_r3, u8 *, 0x14);
                        }
                    }
                    var_r3 += 0x18;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                if (var_r19_2 < 0) {
                    var_r19_2 = 0;
                }
                if (var_r18_2 < 0) {
                    var_r18_2 = 0;
                }
                *var_r27 = var_r18_2 + var_r19_2;
                M2C_FIELD(var_r23, u16 *, 0x44) = (u16) ((var_r18_2 * M2C_FIELD(arg0, s32 *, 0x168)) + (var_r19_2 * M2C_FIELD(arg0, s32 *, 0x16C)));
            } else {
                M2C_FIELD(var_r23, u16 *, 0x44) = (u16) (M2C_FIELD(var_r22, s32 *, 0x168) * *var_r27);
            }
            if ((u16) M2C_FIELD(var_r23, u16 *, 0x44) > 0x2710U) {
                M2C_FIELD(var_r23, u16 *, 0x44) = 0x2710U;
            }
            temp_r0 = *var_r28;
            if ((s32) M2C_FIELD(var_r22, s32 *, 0x3C) != temp_r0) {
                M2C_FIELD(var_r22, f32 *, 0x128) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
                M2C_FIELD(var_r22, s32 *, 0x3C) = temp_r0;
            }
            M2C_FIELD(var_r22, s32 *, 0xF0) = (s32) *var_r28;
            M2C_FIELD(var_r22, s32 *, 0x100) = (s32) *var_r27;
            M2C_FIELD(var_r22, s32 *, 0xF8) = (s32) *var_r29;
        }
        var_r20 += 1;
        var_r28 += 4;
        var_r27 += 4;
        var_r26 += 4;
        var_r25 += 2;
        var_r24 += 0x50;
        var_r23 += 2;
        var_r22 += 4;
        var_r29 += 4;
    } while (var_r20 < 2);
    var_r23_2 = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0x124) = (s16) sp8;
    var_r19_3 = arg0;
    var_r20_2 = 0;
    var_r22_2 = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0x126) = (s16) spC;
    M2C_FIELD(lbl_80386450, u16 *, 0x120) = (u16) ((M2C_FIELD(lbl_80386450, s16 *, 0x124) * M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC)) / 10000);
    M2C_FIELD(lbl_80386450, u16 *, 0x122) = (u16) ((M2C_FIELD(lbl_80386450, s16 *, 0x126) * M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA)) / 10000);
    do {
        temp_f1_2 = M2C_FIELD(var_r19_3, f32 *, 0x148);
        if (temp_f1_2 > M2C_FIELD(var_r19_3, f32 *, 0x158)) {
            if ((s16) *(lbl_80386450 + (var_r20_2 + 0x128)) != 0) {
                var_r24_2 = 0;
                var_r16 = 0;
loop_38:
                if (var_r24_2 < (s16) *(var_r20_2 + (lbl_80386450 + 0x128))) {
                    if ((s32) ((fn_80015AB8(0) % 100) + 1) <= (s32) M2C_FIELD(var_r19_3, s32 *, 0x130)) {
                        temp_r4_2 = (void *) (*(var_r22_2 + (lbl_80386450 + var_r16 + 0x12C)));
                        temp_r3_2 = fn_11_34440(M2C_FIELD(temp_r4_2, u8 *, 0xE), M2C_FIELD(temp_r4_2, s16 *, 0xA));
                        if (!(M2C_FIELD(temp_r3_2, u8 *, 4) & 4)) {
                            M2C_FIELD(temp_r3_2, u8 *, 0xB) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB) + 1);
                            M2C_FIELD(var_r19_3, f32 *, 0x128) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
                        }
                    }
                    var_r16 += 4;
                    var_r24_2 += 1;
                    goto loop_38;
                }
            }
            M2C_FIELD(var_r19_3, f32 *, 0x148) = (f32) (M2C_FIELD(var_r19_3, f32 *, 0x158) - M2C_FIELD(var_r19_3, f32 *, 0x150));
        } else {
            M2C_FIELD(var_r19_3, f32 *, 0x148) = (f32) (temp_f1_2 + lbl_80385B08);
        }
        var_r23_2 += 1;
        var_r20_2 += 2;
        var_r22_2 += 0x50;
        var_r19_3 += 4;
    } while (var_r23_2 < 2);
    temp_r3_3 = (u16) M2C_FIELD(arg0, s16 *, 0x46);
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = (s16) temp_r3_3;
    if ((s16) temp_r3_3 > 0x2710) {
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = 0x2710;
    } else if ((s16) temp_r3_3 < 0) {
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = 0;
    }
    temp_r3_4 = (u16) M2C_FIELD(arg0, s16 *, 0x44);
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = (s16) temp_r3_4;
    if ((s16) temp_r3_4 > 0x2710) {
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = 0x2710;
    } else if ((s16) temp_r3_4 < 0) {
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = 0;
    }
    var_r3_2 = arg0;
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((f32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) / lbl_11_rodata_1540);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((f32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) / lbl_11_rodata_1540);
    var_ctr_2 = 2;
    do {
        temp_f1_3 = M2C_FIELD(var_r3_2, f32 *, 0x128);
        if (lbl_11_rodata_1544 != temp_f1_3) {
            M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x120) + temp_f1_3);
            temp_f1_4 = M2C_FIELD(var_r3_2, f32 *, 0x120);
            if (temp_f1_4 > lbl_11_rodata_1548) {
                M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) lbl_11_rodata_1548;
                M2C_FIELD(var_r3_2, f32 *, 0x128) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x128) * lbl_11_rodata_1538);
            } else if (temp_f1_4 < lbl_11_rodata_154C) {
                M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) lbl_11_rodata_154C;
                M2C_FIELD(var_r3_2, f32 *, 0x128) = (f32) lbl_11_rodata_1544;
            }
        }
        temp_f1_5 = M2C_FIELD(var_r3_2, f32 *, 0x118);
        if (lbl_11_rodata_1544 != temp_f1_5) {
            M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x110) + temp_f1_5);
            temp_f1_6 = M2C_FIELD(var_r3_2, f32 *, 0x110);
            if (temp_f1_6 > lbl_11_rodata_1548) {
                M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_1548;
                M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x118) * lbl_11_rodata_1538);
            } else if (temp_f1_6 < lbl_11_rodata_154C) {
                M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_154C;
                M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) lbl_11_rodata_1544;
            }
        } else if (M2C_FIELD(var_r3_2, f32 *, 0x108) > lbl_11_rodata_1550) {
            M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
        } else {
            M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_154C;
            M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) lbl_11_rodata_1544;
        }
        var_r3_2 += 4;
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) + lbl_80385B08);
    M2C_FIELD(lbl_80386450, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x10C);
    fn_800FCC60((s32) lbl_80386450);
    fn_80126DCC(M2C_FIELD(arg0, s32 *, 0x100));
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) > 0) {
        if (!sp10) {
            temp_r6 = M2C_FIELD(arg0, s32 *, 0x38);
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r6 + 1);
            temp_r5_4 = M2C_FIELD(arg0, s32 *, 0x38);
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r5_4 + 1);
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_154C;
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_154C;
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_1544;
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_1544;
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_11_rodata_154C;
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_11_rodata_154C;
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_1544;
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_11_rodata_1544;
            if (fn_11_33E64(M2C_FIELD(lbl_80386450, u8 *, 0xC4), &lbl_11_rodata_1544, temp_r5_4, temp_r6, lbl_11_rodata_154C) == 0) {
                fn_8001D1FC();
                return;
            }
            fn_11_33D20((s8) M2C_FIELD(lbl_80386450, u8 *, 0xD5), (s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC));
            M2C_FIELD(lbl_80386450, s32 *, 0x11C) = 0;
            return;
        }
        if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) >= 0x2710) {
            M2C_FIELD(arg0, f32 *, 0x160) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) + lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x160) == lbl_11_rodata_1554) {
                temp_r5_5 = M2C_FIELD(arg0, s32 *, 0x38);
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r5_5 + 1);
                M2C_FIELD(lbl_80386450, f32 *, 0x1D4) = (f32) lbl_11_rodata_1558;
                fn_11_34C88(lbl_80386450, &lbl_11_rodata_1558, temp_r5_5);
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_155C;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_1544;
        }
    }
}
