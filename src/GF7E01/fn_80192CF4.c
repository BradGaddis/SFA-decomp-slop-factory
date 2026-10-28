#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80333EE8;

u32 fn_80192CF4(u32 arg0, u32 arg1) {
    u8 *temp_r3;

    temp_r3 = (u8 *)&lbl_80333EE8 + (M2C_FIELD(arg0, s32 *, 0x18) * 0x68);
    M2C_FIELD(temp_r3, s32 *, 0x1C) += arg1;
    M2C_FIELD(temp_r3, volatile u32 *, 4) |= 0x40000000;
    return (u32) temp_r3;
}
