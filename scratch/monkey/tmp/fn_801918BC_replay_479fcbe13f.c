#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295F00;
extern u32 lbl_80386B40;

u32 fn_801918BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r0_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_r10;
    s32 var_r11;
    s32 var_r4;
    s32 var_r9;
    u32 temp_r0;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r5_2;
    u8 *temp_r3;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r6_2;

    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_r3_3 > 0x7F) {
        goto block_2;
    }
    if (temp_r3_3 >= -0x7F) {
        goto block_3;
    }
block_2:
    M2C_FIELD(arg0, s32 *, 0x14) = fn_80191538(temp_r3_3);
block_3:
    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_r3_4 > 0x7F) {
        goto block_5;
    }
    if (temp_r3_4 >= -0x7F) {
        goto block_6;
    }
block_5:
    M2C_FIELD(arg0, s32 *, 0x18) = fn_80191538(temp_r3_4);
block_6:
    if ((u32) lbl_80386B40 == 3U) {
        goto block_8;
    }
    if ((u32) lbl_80386B40 != 2U) {
        goto block_9;
    }
block_8:
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x14);
    temp_r4 = (u8 *)&lbl_80295F00 + 0xD8C;
    temp_r3_5 = temp_r5 + 0x13F;
    temp_r5_2 = temp_r3_5 >> 0x1FU;
    temp_r0 = (temp_r3_5 << 0x18) - temp_r5_2;
    var_r9 = (s32) M2C_FIELD((temp_r4 + (temp_r5 * 2)), u16 *, 0xFE);
    var_r4 = (s32) *(temp_r4 + ((((temp_r0 << 8) | (temp_r0 >> 0x18U)) + temp_r5_2) * 2));
    var_r10 = 0x7F - var_r4;
    var_r11 = 0x7F - var_r9;
    goto block_16;
block_9:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_r0_2 < 0) {
        goto block_11;
    }
    var_r9 = M2C_FIELD(arg0, s32 *, 0x18);
    var_r10 = 0x7F - temp_r0_2;
    var_r4 = temp_r0_2;
    var_r11 = 0x7F - var_r9;
    goto block_16;
block_11:
    var_r4 = -temp_r0_2;
    var_r10 = 0x7F - var_r4;
    var_r9 = *((u8 *)&lbl_80295F00 + 0xD8C + (temp_r0_2 * -2)) * 2;
    if (var_r9 >= 0) {
        goto block_13;
    }
    var_r9 = 0;
block_13:
    if (var_r9 <= 0x7F) {
        goto block_15;
    }
    var_r9 = 0x7F;
block_15:
    var_r11 = 0x7F - var_r9;
block_16:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x24) == 0) {
        goto block_18;
    }
    var_r9 = 0x7F;
    var_r11 = 0;
block_18:
    if ((u32) lbl_80386B40 != 3U) {
        goto block_20;
    }
    temp_r8 = var_r4 * 2;
    temp_r6 = (u8 *)&lbl_80295F00 + 0x400;
    temp_r7 = var_r10 * 2;
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) *(temp_r6 + temp_r8);
    temp_r3 = (u8 *)&lbl_80295F00 + 0x500;
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) *(temp_r6 + temp_r7);
    M2C_FIELD(arg0, u32 *, 0x30) = (u32) *(temp_r6 + (var_r11 * 2));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) *(temp_r6 + (var_r9 * 2));
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) *(temp_r3 + temp_r7);
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) *(temp_r3 + temp_r8);
    return (u32) temp_r3;
block_20:
    temp_r6_2 = (u8 *)&lbl_80295F00 + 0x200;
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) *(temp_r6_2 + (var_r4 * 4));
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) *(temp_r6_2 + (var_r10 * 4));
    temp_r3_2 = *(temp_r6_2 + (var_r11 * 4));
    M2C_FIELD(arg0, u32 *, 0x30) = temp_r3_2;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) *(temp_r6_2 + (var_r9 * 4));
    return temp_r3_2;
}