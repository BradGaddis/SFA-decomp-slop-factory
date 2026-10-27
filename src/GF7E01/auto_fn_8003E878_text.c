#include "types.h"

extern u32 lbl_802B2B00[5];
extern u32 fn_8003CE38(u32, u32, u32);

u32 fn_8003E878(u32 arg0) {
    u32 var_r3;
    s32 i;
    u32 bits;

    bits = arg0;
    for (i = 0; i < 5; i++) {
        var_r3 = lbl_802B2B00[i];
        if (var_r3 != 0) {
            if (bits & 1) {
                var_r3 = fn_8003CE38(var_r3, 0U, 0U);
            } else {
                var_r3 = fn_8003CE38(var_r3, 1U, 1U);
            }
        }
        bits = bits >> 1U;
    }
    return var_r3;
}
