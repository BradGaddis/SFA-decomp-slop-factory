#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

u32 fn_8007919C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r3;
    void *__restrict temp_r4;

    M2C_FIELD(&lbl_802A2B60, s8 *, 0x127) = 3;
    temp_r3 = fn_800797EC(arg0, 1U, arg1, arg2, arg3, 0U);
    if ((temp_r3 != 0) && ((s32) M2C_FIELD(temp_r3, u8 *, 0x1FE) == 1)) {
        M2C_FIELD(temp_r3, s8 *, 0x136) = 3;
        M2C_FIELD(temp_r3, u8 *, 0x1FE) = 1U;
        M2C_FIELD(temp_r3, s8 *, 0x1FF) = 2;
        temp_r4 = (u8 *)&lbl_802A2D20 + (arg1 * 0x10) + 0x24;
        M2C_FIELD(temp_r3, s8 *, 0x367) = 1;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) & 0x3FFF);
        M2C_FIELD(temp_r4, s16 *, 4) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r4, s16 *, 6) = (s16) M2C_FIELD(temp_r3, s16 *, 0xDE);
    }
    return temp_r3;
}
