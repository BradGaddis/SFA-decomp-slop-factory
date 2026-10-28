#include "types.h"

extern u32 lbl_80385AA0;

s32 fn_801F9500(void) {
    u32 temp_r0;

    temp_r0 = (lbl_80385AA0 * 0x41C64E6D) + 0x3039;
    lbl_80385AA0 = temp_r0;
    return (temp_r0 >> 0x10U) & 0x7FFF;
}
