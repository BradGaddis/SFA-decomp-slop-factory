#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_21_data_6260;

s32 fn_21_1D2C(s32 arg0, void const * __restrict arg1) {
    void *self = arg1;
    void *spE4;
    s32 spE0;
    void *spC;
    s32 sp8;
    s32 temp_r7_2;
    u8 temp_r7;
    void *temp_r30;

    spE0 = arg0;
    spE4 = self;
    sp8 = arg0;
    spC = self;
    temp_r7 = M2C_FIELD(self, u8 *, 0x1364);
    if ((s32) temp_r7 < 1) {
        goto block_2;
    }
block_1:
    return 0x969;
block_2:
    temp_r30 = (u8 *)&lbl_21_data_6260 + (temp_r7 * 0x14);
    temp_r7_2 = M2C_FIELD(temp_r30, s32 *, 4);
    M2C_FIELD(self, s32 *, 0x11F0) = temp_r7_2;
    M2C_FIELD(self, s32 *, 0x11F4) = (s32) M2C_FIELD(temp_r30, s32 *, 8);
    M2C_FIELD(self, s32 *, 0x11F8) = (s32) M2C_FIELD(temp_r30, s32 *, 0xC);
    M2C_FIELD(self, s32 *, 0x11FC) = (s32) M2C_FIELD(temp_r30, s32 *, 0x10);
    if (temp_r7_2 == 0) {
        goto block_1;
    }
    M2C_ERROR(/* unknown instruction: bnectrl */);
    return 0;
}
