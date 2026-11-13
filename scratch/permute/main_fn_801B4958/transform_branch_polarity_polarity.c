#include "types.h"

extern s32 fn_801B48A8();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802974B0;

u32 fn_801B4958(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r8_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r8_2;
    u32 *var_r4;
    u32 temp_r3_2;
    u32 temp_r7;
    u32 temp_r8;
    u32 var_r0;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_3;
    u32 var_r6;
    u32 var_r6_2;
    u32 var_r6_3;
    u32 var_r6_4;
    u32 var_r6_5;
    u32 var_r6_6;
    u32 var_r7;
    u32 var_r8;
    u8 *var_r3_7;

    temp_r4 = arg0 & 0xFFFFFFFC;
    temp_r3 = (arg0 - temp_r4) * 8;
    temp_r8 = M2C_FIELD(temp_r4, u32 *, 4);
    temp_r7 = M2C_FIELD(temp_r4, s32 *, 0) << temp_r3;
    if (temp_r3 == 0) {
        goto block_2;
    }
    var_r6 = temp_r8 << temp_r3;
    var_r0 = temp_r7 | (temp_r8 >> (0x20 - temp_r3));
    goto block_3;
block_2:
    var_r0 = temp_r7;
    var_r6 = temp_r8;
block_3:
    var_r7 = M2C_FIELD(temp_r4, u32 *, 8);
    var_r4 = (unsigned int *) (temp_r4 + 0xC);
    if (var_r0 == 0x101) {
        goto block_5;
    }
    return 0U;
block_5:
    if (!(temp_r3 < 0x1B)) {
        return 0U;
    }
        goto block_9;
        }
        var_r3 = temp_r3 - 0x1B;
        var_r6_2 = var_r7;
        if (var_r3 == 0) {
        goto block_8;
        }
        var_r6_2 = var_r7 << var_r3;
        block_8:
        var_r7 = M2C_FIELD(temp_r4, u32 *, 0xC);
        var_r4 += 4;
        goto block_10;
        block_9:
        var_r6_2 = var_r6 << 5;
        var_r3 = temp_r3 + 5;
        block_10:
        if (var_r3 != 0x1F) {
        goto block_12;
        }
        var_r6_3 = var_r7;
        var_r7 = *var_r4;
        var_r3_2 = 0;
        var_r4 += 4;
        goto block_13;
        block_12:
        var_r6_3 = var_r6_2 * 2;
        var_r3_2 = var_r3 + 1;
        block_13:
        if ((u32) (var_r6_2 >> 0x1FU) == 0) {
        goto block_15;
block_15:
    if (var_r3_2 != 0x1F) {
        goto block_17;
    }
    var_r6_4 = var_r7;
    var_r7 = *var_r4;
    var_r3_3 = 0;
    var_r4 += 4;
    goto block_18;
block_17:
    var_r6_4 = var_r6_3 * 2;
    var_r3_3 = var_r3_2 + 1;
block_18:
    if ((u32) (var_r6_3 >> 0x1FU) != 0) {
        goto block_20;
    }
    return 0U;
block_20:
    var_r8 = var_r6_4 >> 0x1BU;
    if (var_r3_3 <= 0x1B) {
        goto block_22;
    }
    var_r8 |= var_r7 >> (0x3B - var_r3_3);
block_22:
    if (var_r8 == 7) {
        goto block_24;
    }
    return 0U;
block_24:
    var_r3_4 = var_r3_3 + 5;
    if (var_r3_4 < 0x20) {
        goto block_26;
    }
    var_r3_4 -= 0x20;
    var_r6_5 = var_r7 << var_r3_4;
    var_r7 = *var_r4;
    var_r4 += 4;
    goto block_27;
block_26:
    var_r6_5 = var_r6_4 << 5;
block_27:
    var_r8_2 = arg2 - 1;
loop_28:
    var_r5 = var_r6_5 >> 0x15U;
    if (var_r3_4 <= 0x15) {
        goto block_30;
    }
    var_r5 |= var_r7 >> (0x35 - var_r3_4);
block_30:
    if (var_r5 != 8) {
        goto block_35;
    }
    var_r3_4 += 0xB;
    if (var_r3_4 < 0x20) {
        goto block_33;
    }
    var_r3_4 -= 0x20;
    var_r6_5 = var_r7 << var_r3_4;
    var_r7 = *var_r4;
    var_r4 += 4;
    goto block_34;
block_33:
    var_r6_5 <<= 0xB;
block_34:
    var_r8_2 -= 0x21;
    if (var_r8_2 > 0x21) {
        goto loop_28;
    }
block_35:
    if (var_r8_2 <= 0) {
        goto block_37;
    }
    if (var_r8_2 <= 0x21) {
        goto block_38;
    }
block_37:
    return 0U;
block_38:
    temp_r8_2 = *((u8 *)&lbl_802974B0 + (var_r8_2 * 2));
    temp_r5 = 0x20 - (temp_r8_2 & 0xFF);
    if (var_r3_4 < temp_r5) {
        goto block_43;
    }
    var_r3_5 = var_r3_4 - temp_r5;
    if (var_r3_5 == 0) {
        goto block_41;
    }
    var_r5_2 = (u32) (var_r6_5 | (var_r7 >> ((u8) temp_r8_2 - var_r3_5))) >> temp_r5;
    var_r6_6 = var_r7 << var_r3_5;
    goto block_42;
block_41:
    var_r5_2 = var_r6_5 >> temp_r5;
    var_r6_6 = var_r7;
block_42:
    var_r7 = *var_r4;
    var_r4 += 4;
    goto block_44;
block_43:
    var_r5_2 = var_r6_5 >> temp_r5;
    var_r3_5 = var_r3_4 + (u8) temp_r8_2;
    var_r6_6 = var_r6_5 << (u8) temp_r8_2;
block_44:
    if (var_r5_2 == (u32) ((u32) temp_r8_2 >> 8U)) {
        goto block_46;
    }
    return 0U;
block_46:
    var_r5_3 = var_r6_6 >> 0x1BU;
    if (var_r3_5 <= 0x1B) {
        goto block_48;
    }
    var_r5_3 |= var_r7 >> (0x3B - var_r3_5);
block_48:
    if (var_r5_3 == 7) {
        goto block_50;
    }
    return 0U;
block_50:
    var_r3_6 = var_r3_5 + 5;
    if (var_r3_6 < 0x20) {
        goto block_52;
    }
    var_r3_6 -= 0x20;
    var_r4 += 4;
block_52:
    var_r3_7 = (unsigned char *) ((var_r4 + ((s32) (var_r3_6 + 7) >> 3)) - 8);
    var_r0_2 = (int) (var_r3_7 - arg0);
    if (var_r0_2 <= (s32) arg1) {
        goto loop_54;
    }
    return 0U;
loop_54:
    temp_r3_2 = fn_801B46BC((u32) var_r3_7, arg1 - var_r0_2, 0xCCU);
    if (temp_r3_2 != 0) {
        goto block_56;
    }
    return 0U;
block_56:
    temp_r3_3 = fn_801B48A8();
    if (!(temp_r3_3 & 4)) {
        goto block_60;
    }
    if ((s32) ((((u8) M2C_FIELD(temp_r3_2, u8 *, 6) >> 7U) & 1 & ~6) | (((s8) M2C_FIELD(temp_r3_2, u8 *, 5) << 1) & 6)) == 3) {
        goto block_59;
    }
    return 0U;
block_59:
    var_r3_7 = (unsigned char *) (temp_r3_2 + 1);
    var_r0_2 = (int) (var_r3_7 - arg0);
    goto loop_54;
block_60:
    if (!(temp_r3_3 & 0x40)) {
        goto block_62;
    }
    var_r3_7 = (unsigned char *) (temp_r3_2 + 1);
    var_r0_2 = (int) (var_r3_7 - arg0);
    goto loop_54;
block_62:
    if (!(temp_r3_3 & 0x80)) {
        goto block_65;
    }
    if ((s32) ((temp_r3_2 + 4) - arg0) <= (s32) arg1) {
        goto block_71;
    }
    return 0U;
block_65:
    if (!(temp_r3_3 & 8)) {
        goto block_70;
    }
    if (!(M2C_FIELD(temp_r3_2, u8 *, 7) & 0x40)) {
        goto block_69;
    }
    if ((s32) ((temp_r3_2 + 7) - arg0) <= (s32) arg1) {
        goto block_71;
    }
    return 0U;
block_69:
    return 0U;
block_70:
    return 0U;
block_71:
    return 1U;
}
