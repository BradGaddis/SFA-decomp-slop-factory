#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;

u32 fn_8018E62C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    void *temp_r7;

    if (((s32) arg0 >= (s32) lbl_80386B30) || ((s32) arg0 < 0)) {
        return 0x8000000AU;
    }
    temp_r7 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
    M2C_FIELD(temp_r7, u32 *, 0x98) = arg1;
    M2C_FIELD(temp_r7, u32 *, 0x9C) = arg2;
    M2C_FIELD(temp_r7, s8 *, 9) = (s8) arg3;
    return 0U;
}
