#include "types.h"


u32 fn_801B1474(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp14;
    s8 sp13;
    s8 sp12;
    s8 sp11;
    s8 sp10;
    s8 spF;
    s8 spE;
    s8 spD;
    s8 spC;
    u32 sp8;
    s32 (*temp_r12)(s32, u32 *, u32);
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r3;
    s32 var_r3_10;
    s32 var_r3_11;
    s32 var_r3_12;
    s32 var_r3_13;
    s32 var_r3_14;
    s32 var_r3_15;
    s32 var_r3_16;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r3_8;
    s32 var_r3_9;
    u32 *var_r6;
    u32 temp_r0_2;
    u32 temp_r5;
    u32 var_r0;
    u32 var_r0_10;
    u32 var_r0_11;
    u32 var_r0_12;
    u32 var_r0_13;
    u32 var_r0_14;
    u32 var_r0_15;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_4;
    u32 var_r0_5;
    u32 var_r0_6;
    u32 var_r0_7;
    u32 var_r0_8;
    u32 var_r0_9;
    u32 var_r11;
    u32 var_r31;
    u32 var_r5;
    u32 var_r9;
    u8 *temp_r28;

    temp_r0 = arg1 + 4;
    temp_r6 = temp_r0 & 0xFFFFFFFC;
    temp_r3 = (temp_r0 - temp_r6) * 8;
    var_r5 = M2C_FIELD(temp_r6, u32 *, 4);
    var_r6 = (unsigned int *) (temp_r6 + 8);
    temp_r0_2 = M2C_FIELD(temp_r6, s32 *, 0) << temp_r3;
    if (temp_r3 < 0x10) {
        goto block_5;
    }
    var_r3_2 = temp_r3 - 0x10;
    if (var_r3_2 == 0) {
        goto block_3;
    }
    M2C_FIELD(arg0, u32 *, 0x28) = (u32) ((u32) (temp_r0_2 | (var_r5 >> (0x10 - var_r3_2))) >> 0x10U);
    var_r0 = var_r5 << var_r3_2;
    goto block_4;
block_3:
    var_r0 = var_r5;
    M2C_FIELD(arg0, u32 *, 0x28) = (u32) (temp_r0_2 >> 0x10U);
block_4:
    var_r5 = M2C_FIELD(temp_r6, u32 *, 8);
    var_r6 += 4;
    goto block_6;
block_5:
    var_r0 = temp_r0_2 << 0x10;
    M2C_FIELD(arg0, u32 *, 0x28) = (u32) (temp_r0_2 >> 0x10U);
    var_r3_2 = temp_r3 + 0x10;
block_6:
    var_r3_3 = var_r3_2 + 1;
    if (var_r3_3 < 0x20) {
        goto block_8;
    }
    var_r3_3 -= 0x20;
    var_r0_2 = var_r5 << var_r3_3;
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_9;
block_8:
    var_r0_2 = var_r0 * 2;
block_9:
    if (var_r3_3 < 0xA) {
        goto block_14;
    }
    var_r3_4 = var_r3_3 - 0xA;
    if (var_r3_4 == 0) {
        goto block_12;
    }
    M2C_FIELD(arg0, u32 *, 0x2C) = (u32) ((u32) (var_r0_2 | (var_r5 >> (0x16 - var_r3_4))) >> 0xAU);
    var_r0_3 = var_r5 << var_r3_4;
    goto block_13;
block_12:
    var_r0_3 = var_r5;
    M2C_FIELD(arg0, u32 *, 0x2C) = (u32) (var_r0_2 >> 0xAU);
block_13:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_15;
block_14:
    var_r0_3 = var_r0_2 << 0x16;
    M2C_FIELD(arg0, u32 *, 0x2C) = (u32) (var_r0_2 >> 0xAU);
    var_r3_4 = var_r3_3 + 0x16;
block_15:
    var_r3_5 = var_r3_4 + 1;
    if (var_r3_5 < 0x20) {
        goto block_17;
    }
    var_r3_5 -= 0x20;
    var_r0_4 = var_r5 << var_r3_5;
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_18;
block_17:
    var_r0_4 = var_r0_3 * 2;
block_18:
    if (var_r3_5 < 0x1A) {
        goto block_23;
    }
    var_r3_6 = var_r3_5 - 0x1A;
    if (var_r3_6 == 0) {
        goto block_21;
    }
    M2C_FIELD(arg0, u32 *, 0x30) = (u32) ((u32) (var_r0_4 | (var_r5 >> (6 - var_r3_6))) >> 0x1AU);
    var_r0_5 = var_r5 << var_r3_6;
    goto block_22;
block_21:
    var_r0_5 = var_r5;
    M2C_FIELD(arg0, u32 *, 0x30) = (u32) (var_r0_4 >> 0x1AU);
block_22:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_24;
block_23:
    var_r0_5 = var_r0_4 << 6;
    M2C_FIELD(arg0, u32 *, 0x30) = (u32) (var_r0_4 >> 0x1AU);
    var_r3_6 = var_r3_5 + 6;
block_24:
    M2C_FIELD(arg0, u32 *, 0x38) = (u32) (var_r0_5 >> 0x1FU);
    if (var_r3_6 != 0x1F) {
        goto block_26;
    }
    var_r0_6 = var_r5;
    var_r5 = *var_r6;
    var_r3_7 = 0;
    var_r6 += 4;
    goto block_27;
block_26:
    var_r0_6 = var_r0_5 * 2;
    var_r3_7 = var_r3_6 + 1;
block_27:
    M2C_FIELD(arg0, u32 *, 0x3C) = (u32) (var_r0_6 >> 0x1FU);
    if (var_r3_7 != 0x1F) {
        goto block_29;
    }
    var_r0_7 = var_r5;
    var_r5 = *var_r6;
    var_r3_8 = 0;
    var_r6 += 4;
    goto block_30;
block_29:
    var_r0_7 = var_r0_6 * 2;
    var_r3_8 = var_r3_7 + 1;
block_30:
    M2C_FIELD(arg0, u32 *, 0x40) = (u32) (var_r0_7 >> 0x1FU);
    if (var_r3_8 != 0x1F) {
        goto block_32;
    }
    var_r0_8 = var_r5;
    var_r5 = *var_r6;
    var_r3_9 = 0;
    var_r6 += 4;
    goto block_33;
block_32:
    var_r0_8 = var_r0_7 * 2;
    var_r3_9 = var_r3_8 + 1;
block_33:
    M2C_FIELD(arg0, u32 *, 0x44) = (u32) (var_r0_8 >> 0x1FU);
    if (var_r3_9 != 0x1F) {
        goto block_35;
    }
    var_r0_9 = var_r5;
    var_r5 = *var_r6;
    var_r3_10 = 0;
    var_r6 += 4;
    goto block_36;
block_35:
    var_r0_9 = var_r0_8 * 2;
    var_r3_10 = var_r3_9 + 1;
block_36:
    var_r3_11 = var_r3_10 + 1;
    if (var_r3_11 < 0x20) {
        goto block_38;
    }
    var_r3_11 -= 0x20;
    var_r0_10 = var_r5 << var_r3_11;
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_39;
block_38:
    var_r0_10 = var_r0_9 * 2;
block_39:
    if (var_r3_11 < 0x1B) {
        goto block_44;
    }
    var_r3_12 = var_r3_11 - 0x1B;
    if (var_r3_12 == 0) {
        goto block_42;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) ((u32) (var_r0_10 | (var_r5 >> (5 - var_r3_12))) >> 0x1BU);
    var_r0_11 = var_r5 << var_r3_12;
    goto block_43;
block_42:
    var_r0_11 = var_r5;
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (var_r0_10 >> 0x1BU);
block_43:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_45;
block_44:
    var_r0_11 = var_r0_10 << 5;
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (var_r0_10 >> 0x1BU);
    var_r3_12 = var_r3_11 + 5;
block_45:
    if (var_r3_12 < 0x18) {
        goto block_50;
    }
    var_r3_13 = var_r3_12 - 0x18;
    if (var_r3_13 == 0) {
        goto block_48;
    }
    var_r31 = (u32) (var_r0_11 | (var_r5 >> (8 - var_r3_13))) >> 0x18U;
    var_r0_12 = var_r5 << var_r3_13;
    goto block_49;
block_48:
    var_r31 = var_r0_11 >> 0x18U;
    var_r0_12 = var_r5;
block_49:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_51;
block_50:
    var_r31 = var_r0_11 >> 0x18U;
    var_r0_12 = var_r0_11 << 8;
    var_r3_13 = var_r3_12 + 8;
block_51:
    sp14 = 0;
loop_52:
    if ((var_r0_12 >> 0x1FU) == 0) {
        goto block_72;
    }
    if (var_r3_13 < 0x18) {
        goto block_58;
    }
    var_r3_14 = var_r3_13 - 0x18;
    if (var_r3_14 == 0) {
        goto block_56;
    }
    var_r9 = (u32) (var_r0_12 | (var_r5 >> (8 - var_r3_14))) >> 0x18U;
    var_r0_13 = var_r5 << var_r3_14;
    goto block_57;
block_56:
    var_r9 = var_r0_12 >> 0x18U;
    var_r0_13 = var_r5;
block_57:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_59;
block_58:
    var_r9 = var_r0_12 >> 0x18U;
    var_r0_13 = var_r0_12 << 8;
    var_r3_14 = var_r3_13 + 8;
block_59:
    var_r3_15 = var_r3_14 + 2;
    if (var_r3_15 < 0x20) {
        goto block_61;
    }
    var_r3_15 -= 0x20;
    var_r0_14 = var_r5 << var_r3_15;
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_62;
block_61:
    var_r0_14 = var_r0_13 * 4;
block_62:
    if (var_r3_15 != 0x1F) {
        goto block_64;
    }
    var_r0_15 = var_r5;
    var_r5 = *var_r6;
    var_r3_16 = 0;
    var_r6 += 4;
    goto block_65;
block_64:
    var_r0_15 = var_r0_14 * 2;
    var_r3_16 = var_r3_15 + 1;
block_65:
    if (var_r3_16 < 0x13) {
        goto block_70;
    }
    var_r3_13 = var_r3_16 - 0x13;
    if (var_r3_13 == 0) {
        goto block_68;
    }
    var_r11 = (u32) (var_r0_15 | (var_r5 >> (0xD - var_r3_13))) >> 0x13U;
    var_r0_12 = var_r5 << var_r3_13;
    goto block_69;
block_68:
    var_r11 = var_r0_15 >> 0x13U;
    var_r0_12 = var_r5;
block_69:
    var_r5 = *var_r6;
    var_r6 += 4;
    goto block_71;
block_70:
    var_r11 = var_r0_15 >> 0x13U;
    var_r0_12 = var_r0_15 << 0xD;
    var_r3_13 = var_r3_16 + 0xD;
block_71:
    M2C_FIELD(&(&sp8)[sp14], s8 *, 0x10) = (s8) var_r9;
    M2C_FIELD(&(&sp8)[sp14], s8 *, 0x11) = (s8) (var_r0_14 >> 0x1FU);
    M2C_FIELD(&(&sp8)[sp14], s16 *, 0x12) = (s16) var_r11;
    sp14 += 1;
    goto loop_52;
block_72:
    temp_r28 = (unsigned char *) ((var_r6 + ((s32) (var_r3_13 + 7) >> 3)) - 8);
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) (temp_r28 - arg1);
    var_r3 = fn_801B1F08(temp_r28);
    if (var_r3 != 0) {
        goto block_75;
    }
    /* add `extern f32 fn_801B1F08(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801B1F08(temp_r28 + 1);
    if ((u32) (var_r3 + 0xFFFC0000) != 0U) {
        goto block_75;
    }
    var_r3 = M2C_FIELD(arg2, M2C_UNK *, 0);
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) (var_r3 + 1);
block_75:
    temp_r12 = M2C_FIELD(arg0, s32 (**)(s32, u32 *, u32), 0xE4);
    if (temp_r12 == NULL) {
        goto block_77;
    }
    sp8 = M2C_FIELD(arg0, u32 *, 0x2C);
    spC = (s8) M2C_FIELD(arg0, u32 *, 0x30);
    spD = (s8) M2C_FIELD(arg0, u32 *, 0x38);
    spE = (s8) M2C_FIELD(arg0, u32 *, 0x3C);
    spF = (s8) M2C_FIELD(arg0, u32 *, 0x40);
    sp10 = (s8) M2C_FIELD(arg0, u32 *, 0x44);
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x34);
    sp11 = (s8) temp_r5;
    sp12 = (var_r31 >> 7U) & 1;
    sp13 = var_r31 & 0x7F;
    var_r3 = temp_r12(M2C_FIELD(arg0, s32 *, 0xE8), &sp8, temp_r5);
block_77:
    return (u32) var_r3;
}
