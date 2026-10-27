#include "types.h"

__declspec(section ".data") extern u32 lbl_8036AAA0;

u32 fn_801B73DC(u32 arg0) {
    s32 temp_r4;

    lbl_8036AAA0 = arg0;
    if (arg0 == 0) {
        return -1U;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x188);
    return (u32) ((s32) ((temp_r4 - 2) | (2 - temp_r4)) >> 0x1F);
}
