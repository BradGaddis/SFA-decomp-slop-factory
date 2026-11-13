#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036CE28;

void fn_801D5DC8(void *arg0, void *arg1, void *arg2) {
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r31_3;
    s32 var_ctr;
    s32 var_r31;
    u8 *temp_r12;
    u8 *temp_r12_2;
    void *temp_r7;
    u8 *var_r5;
    u8 *var_r12;
    u32 b0;

    *((s32 *) &var_r5) = arg2;
    temp_r7 = (u8 *)&lbl_8036CE28 + 0x58;
    var_r12 = (u8 *)&lbl_8036CE28 + 0x10;
    var_r31 = 0;
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x68) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x6C) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x70) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x74) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x78) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(temp_r7, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r7, s32 *, 0x20) = 0;
    M2C_FIELD(&lbl_8036CE28, s32 *, 0x50) = (s32) ((M2C_FIELD(arg1, s32 *, 0) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(((u8 *)&lbl_8036CE28 + 0x50), s32 *, 4) = (s32) ((M2C_FIELD(arg1, s32 *, 4) + 0x1F) & 0xFFFFFFE0);
    var_ctr = 4;
loop_1:
    if (var_r31 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        goto block_3;
    }
    M2C_FIELD(var_r12, s32 *, 0) = (s32) ((M2C_FIELD(var_r5, s32 *, 0) + 0x1F) & 0xFFFFFFE0);
    goto block_4;
block_3:
    M2C_FIELD(var_r12, s32 *, 0) = 0;
block_4:
    temp_r31 = var_r31 + 1;
    temp_r12 = var_r12 + 4;
    if (temp_r31 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        goto block_6;
    }
    M2C_FIELD(var_r12, s32 *, 4) = (s32) ((M2C_FIELD(var_r5, s32 *, 4) + 0x1F) & 0xFFFFFFE0);
    goto block_7;
block_6:
    M2C_FIELD(var_r12, s32 *, 4) = 0;
block_7:
    temp_r31_2 = temp_r31 + 1;
    temp_r12_2 = temp_r12 + 4;
    if (temp_r31_2 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        goto block_9;
    }
    M2C_FIELD(temp_r12, s32 *, 4) = (s32) ((M2C_FIELD(var_r5, s32 *, 8) + 0x1F) & 0xFFFFFFE0);
    goto block_10;
block_9:
    M2C_FIELD(temp_r12, s32 *, 4) = 0;
block_10:
    temp_r31_3 = temp_r31_2 + 1;
    if (temp_r31_3 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        goto block_12;
    }
    M2C_FIELD(temp_r12_2, s32 *, 4) = (s32) ((M2C_FIELD(var_r5, s32 *, 0xC) + 0x1F) & 0xFFFFFFE0);
    goto block_13;
block_12:
    M2C_FIELD(temp_r12_2, s32 *, 4) = 0;
block_13:
    var_r5 += 0x10;
    var_r12 = temp_r12_2 + 4 + 4;
    var_r31 = temp_r31_3 + 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    return;
}
