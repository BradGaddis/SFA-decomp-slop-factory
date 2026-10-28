#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;

u32 fn_80197458(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

s32 fn_80194B40(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    void *temp_r6;
    u32 temp_r7;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x10)) {
        return -1;
    }
    temp_r7 = arg0 * 0x5C;
    temp_r6 = (u8 *) &lbl_803358E8 + temp_r7;
    if (M2C_FIELD(temp_r6, s32 *, 0x3C) == -1) {
        return -1;
    }
    temp_r0 = M2C_FIELD(temp_r6, s32 *, 0x58);
    switch (temp_r0) {
    case 0:
    case 1:
    case 4:
        return -1;
    case 2:
    case 3:
        return fn_80197458(arg0, arg1, arg2, M2C_FIELD(temp_r6, u32 *, 0x48));
    default:
        return -1;
    }
}
