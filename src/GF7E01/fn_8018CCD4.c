#include "types.h"

extern u32 lbl_80386B10;

s32 fn_8018CCD4(void) {
    u32 temp_r0;

    temp_r0 = (lbl_80386B10 * 0x0696542D) + 0x3039;
    lbl_80386B10 = temp_r0;
    return (temp_r0 >> 0x10U) & 0x7FFF;
}
