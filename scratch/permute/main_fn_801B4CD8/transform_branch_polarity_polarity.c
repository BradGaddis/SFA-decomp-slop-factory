#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802974B0;

u32 fn_801B4CD8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 temp_r10_2;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r10_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    u32 *var_r7;
    u32 temp_r10;
    u32 temp_r9;
    u32 var_r0;
    u32 var_r10;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_3;
    u32 var_r8;
    u32 var_r8_2;
    u32 var_r8_3;
    u32 var_r8_4;
    u32 var_r8_5;
    u32 var_r8_6;
    u32 var_r9;

    temp_r7 = arg0 & 0xFFFFFFFC;
    temp_r6 = (arg0 - temp_r7) * 8;
    temp_r10 = M2C_FIELD(temp_r7, u32 *, 4);
    temp_r9 = M2C_FIELD(temp_r7, s32 *, 0) << temp_r6;
    if (temp_r6 == 0) {
        goto block_2;
    }
    var_r8 = temp_r10 << temp_r6;
    var_r0 = temp_r9 | (temp_r10 >> (0x20 - temp_r6));
    goto block_3;
block_2:
    var_r0 = temp_r9;
    var_r8 = temp_r10;
block_3:
    var_r9 = M2C_FIELD(temp_r7, u32 *, 8);
    var_r7 = (unsigned int *) (temp_r7 + 0xC);
    if (var_r0 == 0x101) {
        goto block_5;
    }
    return 0U;
block_5:
    if (!(temp_r6 < 0x1B)) {
        return 0U;
    }
        goto block_9;
        }
        var_r6_2 = temp_r6 - 0x1B;
        var_r8_2 = var_r9;
        if (var_r6_2 == 0) {
        goto block_8;
        }
        var_r8_2 = var_r9 << var_r6_2;
        block_8:
        var_r9 = M2C_FIELD(temp_r7, u32 *, 0xC);
        var_r7 += 4;
        goto block_10;
        block_9:
        var_r8_2 = var_r8 << 5;
        var_r6_2 = temp_r6 + 5;
        block_10:
        if (var_r6_2 != 0x1F) {
        goto block_12;
        }
        var_r8_3 = var_r9;
        var_r9 = *var_r7;
        var_r6_3 = 0;
        var_r7 += 4;
        goto block_13;
        block_12:
        var_r8_3 = var_r8_2 * 2;
        var_r6_3 = var_r6_2 + 1;
        block_13:
        if ((u32) (var_r8_2 >> 0x1FU) == 0) {
        goto block_15;
block_15:
    if (var_r6_3 != 0x1F) {
        goto block_17;
    }
    var_r8_4 = var_r9;
    var_r9 = *var_r7;
    var_r6_4 = 0;
    var_r7 += 4;
    goto block_18;
block_17:
    var_r8_4 = var_r8_3 * 2;
    var_r6_4 = var_r6_3 + 1;
block_18:
    if ((u32) (var_r8_3 >> 0x1FU) != 0) {
        goto block_20;
    }
    return 0U;
block_20:
    var_r10 = var_r8_4 >> 0x1AU;
    if (var_r6_4 <= 0x1A) {
        goto block_22;
    }
    var_r10 |= var_r9 >> (0x3A - var_r6_4);
block_22:
    if ((s32) var_r10 >= 0x16) {
        goto block_25;
    }
    if ((s32) var_r10 == 0xB) {
        goto block_29;
    }
    goto block_32;
block_25:
    if ((s32) var_r10 >= 0x18) {
        goto block_32;
    }
    var_r6_5 = var_r6_4 + 5;
    if (var_r6_5 < 0x20) {
        goto block_28;
    }
    var_r6_5 -= 0x20;
    var_r8_5 = var_r9 << var_r6_5;
    var_r9 = *var_r7;
    var_r7 += 4;
    goto block_33;
block_28:
    var_r8_5 = var_r8_4 << 5;
    goto block_33;
block_29:
    var_r6_5 = var_r6_4 + 6;
    if (var_r6_5 < 0x20) {
        goto block_31;
    }
    var_r6_5 -= 0x20;
    var_r8_5 = var_r9 << var_r6_5;
    var_r9 = *var_r7;
    var_r7 += 4;
    goto block_33;
block_31:
    var_r8_5 = var_r8_4 << 6;
    goto block_33;
block_32:
    return 0U;
block_33:
    var_r10_2 = arg2 - 1;
loop_34:
    var_r5 = var_r8_5 >> 0x15U;
    if (var_r6_5 <= 0x15) {
        goto block_36;
    }
    var_r5 |= var_r9 >> (0x35 - var_r6_5);
block_36:
    if (var_r5 != 8) {
        goto block_41;
    }
    var_r6_5 += 0xB;
    if (var_r6_5 < 0x20) {
        goto block_39;
    }
    var_r6_5 -= 0x20;
    var_r8_5 = var_r9 << var_r6_5;
    var_r9 = *var_r7;
    var_r7 += 4;
    goto block_40;
block_39:
    var_r8_5 <<= 0xB;
block_40:
    var_r10_2 -= 0x21;
    if (var_r10_2 > 0x21) {
        goto loop_34;
    }
block_41:
    if (var_r10_2 <= 0) {
        goto block_43;
    }
    if (var_r10_2 <= 0x21) {
        goto block_44;
    }
block_43:
    return 0U;
block_44:
    temp_r10_2 = *((u8 *)&lbl_802974B0 + (var_r10_2 * 2));
    temp_r5 = 0x20 - (u8) temp_r10_2;
    if (var_r6_5 < temp_r5) {
        goto block_49;
    }
    var_r6_6 = var_r6_5 - temp_r5;
    if (var_r6_6 == 0) {
        goto block_47;
    }
    var_r5_2 = (u32) (var_r8_5 | (var_r9 >> ((u8) temp_r10_2 - var_r6_6))) >> temp_r5;
    var_r8_6 = var_r9 << var_r6_6;
    goto block_48;
block_47:
    var_r5_2 = var_r8_5 >> temp_r5;
    var_r8_6 = var_r9;
block_48:
    var_r9 = *var_r7;
    var_r7 += 4;
    goto block_50;
block_49:
    var_r5_2 = var_r8_5 >> temp_r5;
    var_r6_6 = var_r6_5 + (u8) temp_r10_2;
    var_r8_6 = var_r8_5 << (u8) temp_r10_2;
block_50:
    if (var_r5_2 == (u32) ((u32) temp_r10_2 >> 8U)) {
        goto block_52;
    }
    return 0U;
block_52:
    var_r5_3 = var_r8_6 >> 0x1AU;
    if (var_r6_6 <= 0x1A) {
        goto block_54;
    }
    var_r5_3 |= var_r9 >> (0x3A - var_r6_6);
block_54:
    if ((s32) var_r5_3 >= 0x16) {
        goto block_57;
    }
    if ((s32) var_r5_3 == 0xB) {
        goto block_60;
    }
    goto block_62;
block_57:
    if ((s32) var_r5_3 >= 0x18) {
        goto block_62;
    }
    var_r6 = var_r6_6 + 5;
    if (var_r6 < 0x20) {
        goto block_63;
    }
    var_r6 -= 0x20;
    var_r7 += 4;
    goto block_63;
block_60:
    var_r6 = var_r6_6 + 6;
    if (var_r6 < 0x20) {
        goto block_63;
    }
    var_r6 -= 0x20;
    var_r7 += 4;
    goto block_63;
block_62:
    return 0U;
block_63:
    return (int) (((((u32) var_r7 + ((s32) (var_r6 + 7) >> 3)) - 8) - arg0) <= (s32) arg1);
}
