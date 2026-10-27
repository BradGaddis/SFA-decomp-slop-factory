#include "types.h"

extern u8 lbl_802A2B60[0x1AC];

u8 fn_800D37E8(void) {
    u32 var_r0;
    u8 var_r3;

    var_r3 = lbl_802A2B60[0x142];
    var_r0 = 0;
    if ((var_r3 < 3U) || (var_r3 >= 7U)) {
        var_r0 = 1;
    }
    return var_r0;
}
