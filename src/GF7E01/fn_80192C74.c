#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80333EE8;
u32 fn_80192C74(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;
    void *temp_r31;

    temp_r31 = (u8 *) &lbl_80333EE8 + (M2C_FIELD(arg0, s32 *, 0x18) * 0x68);
    M2C_FIELD(temp_r31, u32 *, 0x14) = fn_80191538((s32) arg1);
    temp_r3 = fn_801918BC((u32) temp_r31);
    M2C_FIELD(temp_r31, s32 *, 4) |= 0x40000000;
    return temp_r3;
}
