#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80142CA4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801815DC(M2C_UNK);
extern "C" M2C_UNK fn_801F6038(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029A650;
extern "C" s32 lbl_80385AFC;
extern "C" s16 lbl_80385BD0;

extern "C" void fn_800168CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 *var_r29;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 var_r24_2;
    s32 *var_r30;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r11;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    s32 var_r8;
    u32 temp_r4_2;
    void **var_r31;
    void *temp_r3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *var_r25;
    u8 *var_r26;
    u8 *var_r27;
    u8 *var_r7;

    var_r28 = 0;
    var_r29 = &lbl_80385BD0;
    var_r27 = (u8 *)&lbl_8029A650 + 0x260;
    var_r31 = (void **) ((u8 *)&lbl_8029A650 + 0x4C0);
    var_r30 = (int *) ((u8 *)&lbl_8029A650 + 0x4D0);
loop_1:
    temp_r3 = (void *) (fn_801815DC(var_r28));
    *var_r31 = temp_r3;
    temp_r4 = M2C_FIELD(var_r27, s32 *, 0xC);
    temp_r0 = M2C_FIELD(temp_r3, s16 *, 0x1C);
    var_r11 = M2C_FIELD(temp_r3, s32 *, 0x10);
    if (temp_r0 < 0xC0) {
        goto block_3;
    }
    var_r11 |= 0x20000;
    goto block_5;
block_3:
    if (temp_r0 > -0xC0) {
        goto block_5;
    }
    var_r11 |= 0x10000;
block_5:
    temp_r0_2 = M2C_FIELD(temp_r3, s16 *, 0x1E);
    if (temp_r0_2 < 0xC0) {
        goto block_7;
    }
    var_r11 |= 0x80000;
    goto block_9;
block_7:
    if (temp_r0_2 > -0xC0) {
        goto block_9;
    }
    var_r11 |= 0x40000;
block_9:
    temp_r0_3 = M2C_FIELD(temp_r3, s16 *, 0x18);
    if (temp_r0_3 < 0xC0) {
        goto block_11;
    }
    var_r11 |= 0x200000;
    goto block_13;
block_11:
    if (temp_r0_3 > -0xC0) {
        goto block_13;
    }
    var_r11 |= 0x100000;
block_13:
    temp_r0_4 = M2C_FIELD(temp_r3, s16 *, 0x1A);
    if (temp_r0_4 < 0xC0) {
        goto block_15;
    }
    var_r11 |= 0x800000;
    goto block_17;
block_15:
    if (temp_r0_4 > -0xC0) {
        goto block_17;
    }
    var_r11 |= 0x400000;
block_17:
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0x30) < 0x80) {
        goto block_19;
    }
    var_r11 |= 0x01000000;
block_19:
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0x32) < 0x80) {
        goto block_21;
    }
    var_r11 |= 0x02000000;
block_21:
    M2C_FIELD(var_r27, s32 *, 8) = var_r11;
    temp_r9 = var_r11 & temp_r4;
    temp_r6 = ~(var_r11 | temp_r4);
    M2C_FIELD(var_r27, s32 *, 0xC) = (s32) ~(var_r11 | var_r11);
    var_r7 = var_r27;
    M2C_FIELD(var_r27, s32 *, 0x10) = temp_r9;
    var_r8 = 1;
    M2C_FIELD(var_r27, s32 *, 0x18) = temp_r9;
    if (M2C_FIELD(var_r27, s32 *, 0x18)) M2C_FIELD(var_r27, s32 *, 0x14) = temp_r6;
    var_ctr = 7;
loop_22:
    if (!(var_r11 & var_r8)) {
        goto block_26;
    }
    temp_r0_5 = M2C_FIELD(var_r7, s16 *, 0x1C);
    if (temp_r0_5 >= 0x3200) {
        goto block_25;
    }
    M2C_FIELD(var_r7, s16 *, 0x1C) = (s16) (temp_r0_5 + lbl_80385AFC);
    goto block_27;
block_25:
    M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | var_r8);
    goto block_27;
block_26:
    M2C_FIELD(var_r7, s16 *, 0x1C) = 0;
block_27:
    temp_r8 = var_r8 * 2;
    temp_r7 = var_r7 + 2;
    if (!(var_r11 & temp_r8)) {
        goto block_31;
    }
    temp_r0_6 = M2C_FIELD(temp_r7, s16 *, 0x1C);
    if (temp_r0_6 >= 0x3200) {
        goto block_30;
    }
    M2C_FIELD(temp_r7, s16 *, 0x1C) = (s16) (temp_r0_6 + lbl_80385AFC);
    goto block_32;
block_30:
    M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8);
    goto block_32;
block_31:
    M2C_FIELD(temp_r7, s16 *, 0x1C) = 0;
block_32:
    temp_r8_2 = temp_r8 * 2;
    temp_r7_2 = temp_r7 + 2;
    if (!(var_r11 & temp_r8_2)) {
        goto block_36;
    }
    temp_r0_7 = M2C_FIELD(temp_r7_2, s16 *, 0x1C);
    if (temp_r0_7 >= 0x3200) {
        goto block_35;
    }
    M2C_FIELD(temp_r7_2, s16 *, 0x1C) = (s16) (temp_r0_7 + lbl_80385AFC);
    goto block_37;
block_35:
    M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8_2);
    goto block_37;
block_36:
    M2C_FIELD(temp_r7_2, s16 *, 0x1C) = 0;
block_37:
    temp_r8_3 = temp_r8_2 * 2;
    temp_r7_3 = temp_r7_2 + 2;
    if (!(var_r11 & temp_r8_3)) {
        goto block_41;
    }
    temp_r0_8 = M2C_FIELD(temp_r7_3, s16 *, 0x1C);
    if (temp_r0_8 >= 0x3200) {
        goto block_40;
    }
    M2C_FIELD(temp_r7_3, s16 *, 0x1C) = (s16) (temp_r0_8 + lbl_80385AFC);
    goto block_42;
block_40:
    M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8_3);
    goto block_42;
block_41:
    M2C_FIELD(temp_r7_3, s16 *, 0x1C) = 0;
block_42:
    var_r8 = temp_r8_3 * 2;
    var_r7 = temp_r7_3 + 2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_22;
    }
    var_r26 = (unsigned char *) (temp_r3);
    var_r25 = var_r27;
    var_r23 = 0;
loop_44:
    temp_r4_2 = M2C_FIELD(var_r25, s16 *, 0x56) + M2C_FIELD(var_r26, s16 *, 0x18);
    var_r24 = (s32) ((temp_r4_2 >> 0x1FU) + temp_r4_2) >> 1;
    if (fn_801F6038(M2C_FIELD(var_r25, s16 *, 0x76) - var_r24, (s32) temp_r4_2) >= 2) {
        goto block_46;
    }
    var_r24 = (s32) M2C_FIELD(var_r25, s16 *, 0x76);
    goto block_47;
block_46:
    M2C_FIELD(var_r25, s16 *, 0x76) = (s16) var_r24;
block_47:
    if (var_r24 <= 8) {
        goto block_49;
    }
    var_r24_2 = var_r24 - 8;
    goto block_52;
block_49:
    if (var_r24 >= -8) {
        goto block_51;
    }
    var_r24_2 = var_r24 + 8;
    goto block_52;
block_51:
    var_r24_2 = 0;
block_52:
    var_r23 += 1;
    M2C_FIELD(var_r25, s16 *, 0x56) = var_r24_2;
    var_r26 += 2;
    var_r25 += 2;
    if (var_r23 < 0x10) {
        goto loop_44;
    }
    temp_r3_2 = *var_r30;
    if (temp_r3_2 <= 0) {
        goto block_58;
    }
    *var_r30 = temp_r3_2 - 1;
    if ((s32) *var_r30 != 0) {
        goto block_58;
    }
    if ((s16) *var_r29 == 0) {
        goto block_57;
    }
    fn_80142CA4(var_r28, 2);
    goto block_58;
block_57:
    fn_80142CA4(var_r28, 0);
block_58:
    var_r28 += 1;
    var_r30 += 4;
    var_r29 += 2;
    var_r27 += 0x98;
    var_r31 += 4;
    if (var_r28 < 4) {
        goto loop_1;
    }
    return;
}
