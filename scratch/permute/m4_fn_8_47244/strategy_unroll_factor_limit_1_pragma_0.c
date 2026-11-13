#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8_3B7DC(void *, s32, M2C_UNK, s32 *, u8); /* extern */
M2C_UNK fn_8_47360(void *, s32, M2C_UNK *, void *, u8); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1A6C;

void *fn_8_47244(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 spC;
    s32 temp_r4;
    s32 var_r28;
    u8 temp_r5;
    u8 temp_r7;
    void *temp_r9;
    u8 *var_r31;

    u8 *sp8;
    var_r31 = arg4;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &lbl_8_data_1334;
    temp_r9 = arg0 + 0xC;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &lbl_8_data_11E4;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0x10) = (unsigned char) (sp8);
    M2C_FIELD(arg0, void **, 0x14) = temp_r9;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &lbl_8_data_1A6C;
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1C) = arg2;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    fn_8_47360(arg0 + 0x20, arg3, &lbl_8_data_1A6C, temp_r9, (unsigned char) sp8);
    var_r28 = 0;
    goto loop_2;
block_1:
    temp_r5 = M2C_FIELD(var_r31, u8 *, 2);
    temp_r4 = (M2C_FIELD(var_r31, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r31, u8 *, 1) << 8) & 0xFF00);
    temp_r7 = M2C_FIELD(var_r31, u8 *, 3);
    var_r31 += 4;
    spC = (((temp_r4 & ~0xFF0000) | ((temp_r5 << 0x10) & 0xFF0000)) & ~0xFF000000) | (temp_r7 << 0x18);
    fn_8_3B7DC(arg0 + 0x20, M2C_FIELD(arg0, s32 *, 0x28) + (M2C_FIELD(arg0, s32 *, 0x24) * 4), 1, &spC, temp_r7);
    var_r28 += 1;
loop_2:
    if (var_r28 < arg3) {
        goto block_1;
    }
    return arg0;
}
