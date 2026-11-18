#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_33D20();                        /* extern */
extern s32 fn_11_33E64();          /* extern */
void *fn_11_34440(u8, s16);                         /* extern */
extern M2C_UNK fn_11_34C88();            /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_1538;
__declspec(section ".data") extern const f32 lbl_11_rodata_153C;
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
    s32 sp10;
    s32 sp18;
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
    if (!(temp_f0 > temp_f1)) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (temp_f0 - temp_f1);
block_2:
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
loop_3:
    var_r18 = 0;
    *var_r29 = 0;
    *var_r28 = 0;
    *var_r27 = 0;
    *var_r26 = 0;
    if ((s16) *(lbl_80386450 + (var_r25 + 0x128)) == 0) {
        goto block_29;
    }
    var_r19 = 0;
    goto loop_6;
block_5:
    temp_r4 = (void *) (*(var_r24 + (lbl_80386450 + var_r18 + 0x12C)));
    temp_r3 = fn_11_34440(M2C_FIELD(temp_r4, u8 *, 0xE), M2C_FIELD(temp_r4, s16 *, 0xA));
    var_r18 += 4;
    M2C_FIELD(temp_r3, s16 *, 2) = (s16) (M2C_FIELD(temp_r3, s16 *, 2) + (s8) M2C_FIELD(temp_r3, u8 *, 9));
    var_r19 += 1;
    M2C_FIELD(temp_r3, s16 *, 0) = (s16) (M2C_FIELD(temp_r3, s16 *, 0) - (s8) M2C_FIELD(temp_r3, u8 *, 9));
    M2C_FIELD(temp_r3, u8 *, 9) = 0U;
    temp_r5 = M2C_FIELD(temp_r3, u8 *, 0xB);
    temp_r7 = M2C_FIELD(temp_r3, s16 *, 2);
    var_r29[4] += (s8) M2C_FIELD(temp_r3, u8 *, 0xB);
    *var_r28 += temp_r7;
    *var_r26 += (s8) temp_r5;
    *var_r27 += (s8) temp_r5 - temp_r7;
loop_6:
    if (var_r19 < (s16) *(var_r25 + (lbl_80386450 + 0x128))) {
        goto block_5;
    }
    if (var_r20 != 1) {
        goto block_23;
    }
    var_r19_2 = 0;
    var_r18_2 = 0;
    /* add `extern f32 fn_11_34440(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_11_34440((M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) * 0x10) | 1, 0);
    var_ctr = 0x80;
loop_9:
    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 4);
    if (!(temp_r5_2 & 0x10)) {
        goto block_13;
    }
    if (!(temp_r5_2 & 8)) {
        goto block_12;
    }
    var_r19_2 += M2C_FIELD(var_r3, s16 *, 0) - (s8) M2C_FIELD(var_r3, u8 *, 8);
    goto block_13;
block_12:
    var_r18_2 += M2C_FIELD(var_r3, s16 *, 0) - (s8) M2C_FIELD(var_r3, u8 *, 8);
block_13:
    temp_r5_3 = M2C_FIELD(var_r3, u8 *, 0x10);
    if (!(temp_r5_3 & 0x10)) {
        goto block_17;
    }
    if (!(temp_r5_3 & 8)) {
        goto block_16;
    }
    var_r19_2 += M2C_FIELD(var_r3, s16 *, 0xC) - (s8) M2C_FIELD(var_r3, u8 *, 0x14);
    goto block_17;
block_16:
    var_r18_2 += M2C_FIELD(var_r3, s16 *, 0xC) - (s8) M2C_FIELD(var_r3, u8 *, 0x14);
block_17:
    var_r3 += 0x18;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_9;
    }
    if ((var_r19_2 >= 0) != 0) {
        goto block_20;
    }
    var_r19_2 = 0;
block_20:
    if (var_r18_2 >= 0) {
        goto block_22;
    }
    var_r18_2 = 0;
block_22:
    *var_r27 = var_r18_2 + var_r19_2;
    M2C_FIELD(var_r23, u16 *, 0x44) = (u16) ((var_r18_2 * M2C_FIELD(arg0, s32 *, 0x168)) + (var_r19_2 * M2C_FIELD(arg0, s32 *, 0x16C)));
    goto block_24;
block_23:
    M2C_FIELD(var_r23, u16 *, 0x44) = (u16) (M2C_FIELD(var_r22, s32 *, 0x168) * *var_r27);
block_24:
    if ((u16) M2C_FIELD(var_r23, u16 *, 0x44) <= 0x2710U) {
        goto block_26;
    }
    M2C_FIELD(var_r23, u16 *, 0x44) = 0x2710U;
block_26:
    temp_r0 = *var_r28;
    if ((s32) M2C_FIELD(var_r22, s32 *, 0x3C) == temp_r0) {
        goto block_28;
    }
    M2C_FIELD(var_r22, f32 *, 0x128) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
    M2C_FIELD(var_r22, s32 *, 0x3C) = temp_r0;
block_28:
    M2C_FIELD(var_r22, s32 *, 0xF0) = (s32) *var_r28;
    M2C_FIELD(var_r22, s32 *, 0x100) = (s32) *var_r27;
    M2C_FIELD(var_r22, s32 *, 0xF8) = (s32) *var_r29;
block_29:
    var_r20 += 1;
    var_r28 += 4;
    var_r27 += 4;
    var_r26 += 4;
    var_r25 += 2;
    var_r24 += 0x50;
    var_r23 += 2;
    var_r22 += 4;
    var_r29 += 4;
    if (var_r20 < 2) {
        goto loop_3;
    }
    var_r23_2 = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0x124) = (s16) sp8;
    var_r19_3 = arg0;
    var_r20_2 = 0;
    var_r22_2 = 0;
    M2C_FIELD(lbl_80386450, s16 *, 0x126) = (s16) spC;
    M2C_FIELD(lbl_80386450, u16 *, 0x120) = (u16) ((M2C_FIELD(lbl_80386450, s16 *, 0x124) * M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC)) / 10000);
    M2C_FIELD(lbl_80386450, u16 *, 0x122) = (u16) ((M2C_FIELD(lbl_80386450, s16 *, 0x126) * M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA)) / 10000);
loop_31:
    temp_f1_2 = M2C_FIELD(var_r19_3, f32 *, 0x148);
    if (!(temp_f1_2 > M2C_FIELD(var_r19_3, f32 *, 0x158))) {
        goto block_40;
    }
    if ((s16) *(lbl_80386450 + (var_r20_2 + 0x128)) == 0) {
        goto block_39;
    }
    var_r24_2 = 0;
    var_r16 = 0;
    goto loop_38;
block_34:
    if ((s32) ((fn_80015AB8(0) % 100) + 1) > (s32) M2C_FIELD(var_r19_3, s32 *, 0x130)) {
        goto block_37;
    }
    temp_r4_2 = (void *) (*(var_r22_2 + (lbl_80386450 + var_r16 + 0x12C)));
    temp_r3_2 = fn_11_34440(M2C_FIELD(temp_r4_2, u8 *, 0xE), M2C_FIELD(temp_r4_2, s16 *, 0xA));
    if (M2C_FIELD(temp_r3_2, u8 *, 4) & 4) {
        goto block_37;
    }
    M2C_FIELD(temp_r3_2, u8 *, 0xB) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB) + 1);
    M2C_FIELD(var_r19_3, f32 *, 0x128) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
block_37:
    var_r16 += 4;
    var_r24_2 += 1;
loop_38:
    if (var_r24_2 < (s16) *(var_r20_2 + (lbl_80386450 + 0x128))) {
        goto block_34;
    }
block_39:
    M2C_FIELD(var_r19_3, f32 *, 0x148) = (f32) (M2C_FIELD(var_r19_3, f32 *, 0x158) - M2C_FIELD(var_r19_3, f32 *, 0x150));
    goto block_41;
block_40:
    M2C_FIELD(var_r19_3, f32 *, 0x148) = (f32) (lbl_80385B08 + temp_f1_2);
block_41:
    var_r23_2 += 1;
    var_r20_2 += 2;
    var_r22_2 += 0x50;
    var_r19_3 += 4;
    if (var_r23_2 < 2) {
        goto loop_31;
    }
    temp_r3_3 = (u16) M2C_FIELD(arg0, s16 *, 0x46);
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = (s16) temp_r3_3;
    if ((s16) temp_r3_3 <= 0x2710) {
        goto block_44;
    }
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = 0x2710;
    goto block_46;
block_44:
    if ((s16) temp_r3_3 >= 0) {
        goto block_46;
    }
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = 0;
block_46:
    temp_r3_4 = (u16) M2C_FIELD(arg0, s16 *, 0x44);
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = (s16) temp_r3_4;
    if ((s16) temp_r3_4 <= 0x2710) {
        goto block_48;
    }
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = 0x2710;
    goto block_50;
block_48:
    if ((s16) temp_r3_4 >= 0) {
        goto block_50;
    }
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = 0;
block_50:
    var_r3_2 = arg0;
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((f32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) / lbl_11_rodata_1540);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((f32) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) / lbl_11_rodata_1540);
    var_ctr_2 = 2;
loop_51:
    temp_f1_3 = M2C_FIELD(var_r3_2, f32 *, 0x128);
    if (lbl_11_rodata_1544 == temp_f1_3) {
        goto block_56;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x120) + temp_f1_3);
    temp_f1_4 = M2C_FIELD(var_r3_2, f32 *, 0x120);
    if (!(temp_f1_4 > lbl_11_rodata_1548)) {
        goto block_54;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) lbl_11_rodata_1548;
    M2C_FIELD(var_r3_2, f32 *, 0x128) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x128) * lbl_11_rodata_1538);
    goto block_56;
block_54:
    if (!(temp_f1_4 < lbl_11_rodata_154C)) {
        goto block_56;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x120) = (f32) lbl_11_rodata_154C;
    M2C_FIELD(var_r3_2, f32 *, 0x128) = (f32) lbl_11_rodata_1544;
block_56:
    temp_f1_5 = M2C_FIELD(var_r3_2, f32 *, 0x118);
    if (lbl_11_rodata_1544 == temp_f1_5) {
        goto block_61;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x110) + temp_f1_5);
    temp_f1_6 = M2C_FIELD(var_r3_2, f32 *, 0x110);
    if (!(temp_f1_6 > lbl_11_rodata_1548)) {
        goto block_59;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_1548;
    M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) (M2C_FIELD(var_r3_2, f32 *, 0x118) * lbl_11_rodata_1538);
    goto block_64;
block_59:
    if (!(temp_f1_6 < lbl_11_rodata_154C)) {
        goto block_64;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_154C;
    M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) lbl_11_rodata_1544;
    goto block_64;
block_61:
    if (!(M2C_FIELD(var_r3_2, f32 *, 0x108) > lbl_11_rodata_1550)) {
        goto block_63;
    }
    M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) (lbl_11_rodata_153C * lbl_80385B08);
    goto block_64;
block_63:
    M2C_FIELD(var_r3_2, f32 *, 0x110) = (f32) lbl_11_rodata_154C;
    M2C_FIELD(var_r3_2, f32 *, 0x118) = (f32) lbl_11_rodata_1544;
block_64:
    var_r3_2 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_51;
    }
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) + lbl_80385B08);
    M2C_FIELD(lbl_80386450, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x10C);
    fn_800FCC60((s32) lbl_80386450);
    fn_80126DCC(M2C_FIELD(arg0, s32 *, 0x100));
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) <= 0) {
        goto block_74;
    }
    if (sp10 != 0) {
        goto block_70;
    }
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
    if (fn_11_33E64(M2C_FIELD(lbl_80386450, u8 *, 0xC4), &lbl_11_rodata_1544, temp_r5_4, temp_r6, lbl_11_rodata_154C) != 0) {
        goto block_69;
    }
    fn_8001D1FC();
    return;
block_69:
    fn_11_33D20((s8) M2C_FIELD(lbl_80386450, u8 *, 0xD5), (s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC));
    M2C_FIELD(lbl_80386450, s32 *, 0x11C) = 0;
    return;
block_70:
    if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) < 0x2710) {
        goto block_73;
    }
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) (M2C_FIELD(arg0, f32 *, 0x160) + lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x160) != lbl_11_rodata_1554) {
        goto block_74;
    }
    temp_r5_5 = M2C_FIELD(arg0, s32 *, 0x38);
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r5_5 + 1);
    M2C_FIELD(lbl_80386450, f32 *, 0x1D4) = (f32) lbl_11_rodata_1558;
    fn_11_34C88(lbl_80386450, &lbl_11_rodata_1558, temp_r5_5);
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_155C;
    return;
block_73:
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_1544;
block_74:
    return;
}
