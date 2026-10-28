#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80327A60;

u32 fn_8018D6BC(u32 arg0, u32 arg1) {
    s32 temp_r4;

    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x80)) {
        return 0x80000010U;
    }
    temp_r4 = arg0 * 0xC;
    if (((s32) *((s32 *)&lbl_80327A60 + arg0 * 3) != -1) && ((u32) M2C_FIELD(((u8 *)&lbl_80327A60 + temp_r4), u32 *, 8) != 0U)) {
        return 0U;
    }
    return 0x80000010U;
}
