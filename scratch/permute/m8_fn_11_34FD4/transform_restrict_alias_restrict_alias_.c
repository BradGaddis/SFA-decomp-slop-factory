#include "types.h"

extern s32 fn_11_35104();                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_data_1D50;

s32 fn_11_34FD4(void * __restrict arg0) {
    void *self = arg0;
    M2C_UNK sp8;
    s32 temp_r29;
    s32 temp_r3;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r31;
    u32 var_r28;
    u32 var_r27;

    var_r28 = fn_8015FFD4(0x400);
    if (var_r28 != 0) {
        goto block_2;
    }
    return -1;
block_2:
    M2C_FIELD(self, u32 *, 0x248) = var_r28;
    var_r31 = 0;
    var_r30 = 0;
    M2C_FIELD(self, s32 *, 0x244) = 0;
loop_3:
    temp_r3 = fn_11_35104(self, var_r30);
    var_r30 += 1;
    var_r31 += temp_r3;
    if (var_r30 < 8) {
        goto loop_3;
    }
    if (var_r31 == 0) {
        goto block_13;
    }
    var_r27 = fn_8015FFD4(var_r31 * 0x30);
    if (var_r27 == 0) {
        goto block_12;
    }
    temp_r29 = M2C_FIELD(self, s32 *, 0x244);
    var_r30_2 = 0;
    M2C_FIELD(self, u32 *, 0x24C) = var_r27;
    goto loop_10;
block_7:
    if ((u32) M2C_FIELD(((u8 *)&lbl_11_data_1D50 + (M2C_FIELD(var_r28, s32 *, 0) * 0x14)), u32 *, 8) == 0U) {
        goto block_9;
    }
    M2C_FIELD(var_r28, u32 *, 8) = var_r27;
    fn_800950A4((u32) &sp8, var_r27, M2C_FIELD(((u8 *)&lbl_11_data_1D50 + (M2C_FIELD(var_r28, s32 *, 0) * 0x14)), u32 *, 8));
    var_r27 += M2C_FIELD(var_r28, s32 *, 4) * 0x30;
block_9:
    var_r30_2 += 1;
    var_r28 += 0x10;
loop_10:
    if (var_r30_2 < temp_r29) {
        goto block_7;
    }
    goto block_14;
block_12:
    fn_80160030((s32) var_r28);
    M2C_FIELD(self, u32 *, 0x248) = 0U;
    return -1;
block_13:
    fn_80160030((s32) var_r28);
    M2C_FIELD(self, u32 *, 0x248) = 0U;
    return -1;
block_14:
    return 0;
}
