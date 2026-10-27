#include "types.h"

extern u32 lbl_803858F8;

s32 fn_8015F430(void) {
    u32 temp_r0;

    temp_r0 = (lbl_803858F8 * 0x6C078965) + 0x3039;
    lbl_803858F8 = temp_r0;
    return (temp_r0 >> 0x10U) & 0x7FFF;
}
