#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80335F60;

u32 fn_8019564C(u32 arg0) {
    u32 temp_r3;
    void *temp_r31;

    temp_r31 = (u8 *)&lbl_80335F60 + 0x20;
    memset(temp_r31, 0, 0x30);
    M2C_FIELD(temp_r31, s32 *, 0x20) = 0x11;
    M2C_FIELD(&lbl_80335F60, s32 *, 0x20) = 1;
    M2C_FIELD(temp_r31, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(temp_r31, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(temp_r31, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(temp_r31, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(temp_r31, s32 *, 0x24) = 0;
    temp_r3 = fn_801E39FC((u32) temp_r31);
    M2C_FIELD(temp_r31, u32 *, 0x1C) = temp_r3;
    return temp_r3;
}
