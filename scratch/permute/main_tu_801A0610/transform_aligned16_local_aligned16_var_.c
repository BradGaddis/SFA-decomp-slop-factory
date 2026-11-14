#include "types.h"

__declspec(section ".data") extern f64 lbl_802172D8;
__declspec(section ".data") extern s32 lbl_802971A0;

u32 fn_801A0610(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 *var_r5;
    s16 temp_r27;
    s16 *var_r7;
    s16 *var_r6;
    s16 temp_r27_2;
    s16 var_r29;
    s16 __attribute__((aligned(16))) var_r29_2;
    s16 var_r29_4;
    s16 var_r30;
    s16 var_r30_2;
    s32 temp_r10;
    s32 temp_r27_3;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r7;
    s32 var_r8;
    s32 var_r9;
    u32 var_r27;
    u32 var_r28;
    u32 var_r29_3;
    u8 *var_r12;
    void *temp_r11;
    u8 *var_r4;

    temp_r7 = arg0 + (arg1 << 6);
    var_r9 = 0;
    temp_r10 = 8 / (s32) M2C_FIELD(arg0, s32 *, 0x54);
    temp_r11 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x80);
    var_r6 = (short *) (temp_r7 + 0x190);
    var_r5 = (short *) (temp_r7 + 0x110);
    var_r4 = temp_r11;
    var_r12 = (unsigned char *) ((arg0 + ((arg1 * 0x10) + 0x2A8)) - 1);
    var_r7 = (short *) (temp_r7 + 0x210);
    var_r8 = 0;
    goto loop_28;
block_1:
    if (temp_r11 != NULL) {
        goto block_3;
    }
    var_r29 = 0;
    goto block_4;
block_3:
    var_r29 = M2C_FIELD(var_r4, s16 *, 0x18);
block_4:
    *var_r5 = var_r29;
    var_r29_2 = -0x8000;
    temp_r27 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) *var_r5);
    if (temp_r27 < -0x8000) {
        goto block_6;
    }
    var_r29_2 = temp_r27;
block_6:
    if (var_r29_2 <= 0x7FFF) {
        goto block_8;
    }
    var_r30 = 0x7FFF;
    goto block_10;
block_8:
    var_r30 = -0x8000;
    if (temp_r27 < -0x8000) {
        goto block_10;
    }
    var_r30 = temp_r27;
block_10:
    *var_r6 = var_r30;
    if ((s16) *var_r6 >= 0) {
        goto block_12;
    }
    var_r27 = (var_r30 - 0x924) / 4681;
    goto block_13;
block_12:
    var_r27 = (var_r30 + 0x924) / 4681;
block_13:
    var_r29_3 = -8U;
    if ((s32) var_r27 < -8) {
        goto block_15;
    }
    var_r29_3 = var_r27;
block_15:
    if ((s32) var_r29_3 >= 7) {
        goto block_18;
    }
    var_r28 = -8U;
    if ((s32) var_r27 < -8) {
        goto block_19;
    }
    var_r28 = var_r27;
    goto block_19;
block_18:
    var_r28 = 7;
block_19:
    var_r29_4 = -0x8000;
    temp_r27_2 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) (var_r28 * M2C_FIELD(temp_r11, s16 *, 0x7C)));
    if (temp_r27_2 < -0x8000) {
        goto block_21;
    }
    var_r29_4 = temp_r27_2;
block_21:
    if (var_r29_4 <= 0x7FFF) {
        goto block_23;
    }
    var_r30_2 = 0x7FFF;
    goto block_25;
block_23:
    var_r30_2 = -0x8000;
    if (temp_r27_2 < -0x8000) {
        goto block_25;
    }
    var_r30_2 = temp_r27_2;
block_25:
    *var_r7 = var_r30_2;
    if ((var_r8 % temp_r10) != 0) {
        goto block_27;
    }
    var_r9 = 1;
    var_r12 += 1;
    M2C_FIELD(var_r12, s8 *, 1) = 0;
block_27:
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x54);
    temp_r31 = temp_r10 - var_r9;
    var_r9 += 1;
    temp_r27_3 = 8 - temp_r30;
    var_r4 += 2;
    var_r5 += 2;
    var_r6 += 2;
    var_r7 += 2;
    var_r8 += 1;
    var_r12[0] |= (s8) (((s32) (u8) (var_r28 << temp_r27_3) >> temp_r27_3) << (temp_r30 * temp_r31));
loop_28:
    if (var_r8 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        goto block_1;
    }
    return arg0;
}

u32 fn_801A0844(u32 arg0, u32 arg1) {
    s16 *var_r4;
    s16 *var_r7;
    s16 temp_r0;
    s16 temp_r11;
    s16 temp_r12;
    s16 temp_r30;
    s16 temp_r6_2;
    s16 temp_r8_2;
    s16 temp_r8_3;
    s16 temp_r8_4;
    s16 var_r11;
    s16 var_r11_2;
    s16 var_r11_4;
    s16 var_r12;
    s16 var_r12_3;
    s16 var_r29_2;
    s16 var_r6;
    s16 var_r6_2;
    s16 var_r6_3;
    s16 var_r6_5;
    s16 var_r6_6;
    s16 var_r6_7;
    s16 var_r6_8;
    s16 var_r8_2;
    s16 var_r8_3;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r11_3;
    s32 var_r12_2;
    s32 var_r29;
    s32 var_r5_2;
    s32 var_r8;
    u8 var_r11_5;
    u8 var_r6_4;
    u8 var_r8_4;
    u8 *temp_r10;
    void *temp_r29;
    void *temp_r6;
    void *temp_r8;
    u8 *temp_r9;
    u8 *var_r29_3;
    u8 *var_r30;
    u8 *var_r4_2;
    u8 *var_r5;

    var_r7 = (short *) (arg0 + ((arg1 << 6) + 0x90));
    temp_r6 = (void *) (arg0 + (arg1 * 2));
    var_r4 = var_r7;
    var_r8 = 0;
    temp_r9 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x80);
    temp_r10 = M2C_FIELD(temp_r9, void **, 0x88);
    var_r5 = temp_r9;
    M2C_FIELD(temp_r9, s16 *, 8) = (s16) M2C_FIELD(temp_r6, s16 *, 0x88);
    M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r6, s16 *, 0x8C);
    goto loop_21;
block_1:
    temp_r0 = *var_r4;
    if (var_r8 != 0) {
        goto block_6;
    }
    var_r29 = 0;
    var_r30 = temp_r9;
    goto loop_4;
block_3:
    M2C_FIELD(var_r30, s16 *, 0x18) = 0;
    var_r30 += 2;
    var_r29 += 1;
loop_4:
    if (var_r29 < (s32) M2C_FIELD(temp_r9, s32 *, 0x14)) {
        goto block_3;
    }
    M2C_FIELD(temp_r9, s32 *, 0x78) = 0;
block_6:
    if (temp_r9 == NULL) {
        goto block_20;
    }
    var_r11 = -0x8000;
    temp_r12 = (temp_r0 - ((s32) (M2C_FIELD(temp_r9, s16 *, 4) * M2C_FIELD(temp_r9, s16 *, 8)) >> 0xC)) - ((s32) (M2C_FIELD(temp_r9, s16 *, 6) * M2C_FIELD(temp_r9, s16 *, 0xA)) >> 0xC);
    if (temp_r12 < -0x8000) {
        goto block_9;
    }
    var_r11 = temp_r12;
block_9:
    if (var_r11 <= 0x7FFF) {
        goto block_11;
    }
    var_r11_2 = 0x7FFF;
    goto block_13;
block_11:
    var_r11_2 = -0x8000;
    if (temp_r12 < -0x8000) {
        goto block_13;
    }
    var_r11_2 = temp_r12;
block_13:
    var_r29_2 = var_r11_2;
    M2C_FIELD(var_r5, s16 *, 0x18) = var_r11_2;
    var_r12 = var_r29_2;
    if (var_r29_2 >= 0) {
        goto block_15;
    }
    var_r12 = -var_r29_2;
block_15:
    if (var_r12 <= (s32) M2C_FIELD(temp_r9, s32 *, 0x78)) {
        goto block_19;
    }
    if (var_r29_2 >= 0) {
        goto block_18;
    }
    var_r29_2 = -var_r29_2;
block_18:
    M2C_FIELD(temp_r9, s32 *, 0x78) = (s32) var_r29_2;
block_19:
    M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
    M2C_FIELD(temp_r9, s16 *, 8) = temp_r0;
block_20:
    var_r4 += 2;
    var_r5 += 2;
    var_r8 += 1;
loop_21:
    if (var_r8 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        goto block_1;
    }
    var_r11_3 = lbl_802971A0;
    var_r0 = var_r11_3;
    temp_r4 = ((M2C_FIELD(temp_r9, s32 *, 0x78) - 1) / 7) + 1;
    if (temp_r4 >= var_r11_3) {
        goto block_24;
    }
    var_r0 = temp_r4;
block_24:
    if (var_r0 <= 1) {
        goto block_27;
    }
    if (temp_r4 >= var_r11_3) {
        goto block_28;
    }
    var_r11_3 = temp_r4;
    goto block_28;
block_27:
    var_r11_3 = 1;
block_28:
    M2C_FIELD(temp_r9, s16 *, 0x7C) = (s16) var_r11_3;
    temp_r0_2 = M2C_FIELD(temp_r9, s32 *, 0x78);
    if (temp_r0_2 != 0) {
        goto block_30;
    }
    M2C_FIELD(temp_r9, f64 *, 0x80) = (f64) lbl_802172D8;
    goto block_31;
block_30:
    M2C_FIELD(temp_r9, f64 *, 0x80) = (f64) (lbl_802172D8 / (f64) temp_r0_2);
block_31:
    temp_r8 = M2C_FIELD(temp_r9, void **, 0x88);
    var_r5_2 = 0;
    var_r4_2 = temp_r9;
    M2C_FIELD(temp_r8, s16 *, 8) = (s16) M2C_FIELD(temp_r6, s16 *, 0x88);
    M2C_FIELD(temp_r8, s16 *, 0xA) = (s16) M2C_FIELD(temp_r6, s16 *, 0x8C);
    goto loop_84;
block_32:
    temp_r6_2 = *var_r7;
    M2C_FIELD(temp_r9, s16 *, 8) = (s16) M2C_FIELD(temp_r10, s16 *, 8);
    M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r10, s16 *, 0xA);
    if (var_r5_2 != 0) {
        goto block_37;
    }
    var_r12_2 = 0;
    var_r29_3 = temp_r9;
    goto loop_35;
block_34:
    M2C_FIELD(var_r29_3, s16 *, 0x18) = 0;
    var_r29_3 += 2;
    var_r12_2 += 1;
loop_35:
    if (var_r12_2 < (s32) M2C_FIELD(temp_r9, s32 *, 0x14)) {
        goto block_34;
    }
    M2C_FIELD(temp_r9, s32 *, 0x78) = 0;
block_37:
    if (temp_r9 == NULL) {
        goto block_51;
    }
    var_r8_2 = -0x8000;
    temp_r11 = (temp_r6_2 - ((s32) (M2C_FIELD(temp_r9, s16 *, 4) * M2C_FIELD(temp_r9, s16 *, 8)) >> 0xC)) - ((s32) (M2C_FIELD(temp_r9, s16 *, 6) * M2C_FIELD(temp_r9, s16 *, 0xA)) >> 0xC);
    if (temp_r11 < -0x8000) {
        goto block_40;
    }
    var_r8_2 = temp_r11;
block_40:
    if (var_r8_2 <= 0x7FFF) {
        goto block_42;
    }
    var_r8_3 = 0x7FFF;
    goto block_44;
block_42:
    var_r8_3 = -0x8000;
    if (temp_r11 < -0x8000) {
        goto block_44;
    }
    var_r8_3 = temp_r11;
block_44:
    var_r12_3 = var_r8_3;
    M2C_FIELD(var_r4_2, s16 *, 0x18) = var_r8_3;
    var_r11_4 = var_r12_3;
    if (var_r12_3 >= 0) {
        goto block_46;
    }
    var_r11_4 = -var_r12_3;
block_46:
    if (var_r11_4 <= (s32) M2C_FIELD(temp_r9, s32 *, 0x78)) {
        goto block_50;
    }
    if (var_r12_3 >= 0) {
        goto block_49;
    }
    var_r12_3 = -var_r12_3;
block_49:
    M2C_FIELD(temp_r9, s32 *, 0x78) = (s32) var_r12_3;
block_50:
    M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
    M2C_FIELD(temp_r9, s16 *, 8) = temp_r6_2;
block_51:
    if (temp_r9 != NULL) {
        goto block_53;
    }
    var_r6 = 0;
    goto block_54;
block_53:
    var_r6 = M2C_FIELD(var_r4_2, s16 *, 0x18);
block_54:
    var_r6_2 = -0x8000;
    temp_r8_2 = (s16) ((f64) var_r6 * M2C_FIELD(temp_r9, f64 *, 0x80));
    if (temp_r8_2 < -0x8000) {
        goto block_56;
    }
    var_r6_2 = temp_r8_2;
block_56:
    if (var_r6_2 <= 0x7FFF) {
        goto block_58;
    }
    var_r6_3 = 0x7FFF;
    goto block_60;
block_58:
    var_r6_3 = -0x8000;
    if (temp_r8_2 < -0x8000) {
        goto block_60;
    }
    var_r6_3 = temp_r8_2;
block_60:
    if (var_r6_3 >= 0) {
        goto block_62;
    }
    var_r8_4 = (var_r6_3 - 0x924) / 4681;
    goto block_63;
block_62:
    var_r8_4 = (var_r6_3 + 0x924) / 4681;
block_63:
    var_r6_4 = -8U;
    if ((s32) var_r8_4 < -8) {
        goto block_65;
    }
    var_r6_4 = var_r8_4;
block_65:
    if ((s32) var_r6_4 >= 7) {
        goto block_68;
    }
    var_r11_5 = -8U;
    if ((s32) var_r8_4 < -8) {
        goto block_69;
    }
    var_r11_5 = var_r8_4;
    goto block_69;
block_68:
    var_r11_5 = 7;
block_69:
    *(temp_r9 + (var_r5_2 + 0x58)) = var_r11_5;
    var_r6_5 = -0x8000;
    temp_r8_3 = var_r11_5 * M2C_FIELD(temp_r9, s16 *, 0x7C);
    if (temp_r8_3 < -0x8000) {
        goto block_71;
    }
    var_r6_5 = temp_r8_3;
block_71:
    if (var_r6_5 <= 0x7FFF) {
        goto block_73;
    }
    var_r6_6 = 0x7FFF;
    goto block_75;
block_73:
    var_r6_6 = -0x8000;
    if (temp_r8_3 < -0x8000) {
        goto block_75;
    }
    var_r6_6 = temp_r8_3;
block_75:
    temp_r29 = M2C_FIELD(temp_r9, void **, 0x88);
    if (temp_r29 == NULL) {
        goto block_83;
    }
    var_r6_7 = -0x8000;
    temp_r30 = M2C_FIELD(temp_r29, s16 *, 8);
    temp_r8_4 = var_r6_6 + ((s32) ((M2C_FIELD(temp_r29, s16 *, 4) * temp_r30) + (M2C_FIELD(temp_r29, s16 *, 6) * M2C_FIELD(temp_r29, s16 *, 0xA))) >> 0xC);
    if (temp_r8_4 <= -0x8000) {
        goto block_78;
    }
    var_r6_7 = temp_r8_4;
block_78:
    if (var_r6_7 >= 0x7FFF) {
        goto block_81;
    }
    var_r6_8 = -0x8000;
    if (temp_r8_4 <= -0x8000) {
        goto block_82;
    }
    var_r6_8 = temp_r8_4;
    goto block_82;
block_81:
    var_r6_8 = 0x7FFF;
block_82:
    M2C_FIELD(temp_r29, s16 *, 0xA) = temp_r30;
    M2C_FIELD(temp_r29, s16 *, 8) = var_r6_8;
block_83:
    var_r7 += 2;
    var_r4_2 += 2;
    var_r5_2 += 1;
loop_84:
    if (var_r5_2 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        goto block_32;
    }
    return 0U;
}
