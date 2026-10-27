#include "types.h"

extern u32 lbl_80386178;

u32 fn_800C9830(u32 arg0) {
    u32 var_r3;

    var_r3 = M2C_FIELD(arg0, u32 *, 0x40);
    if (var_r3 != 0) {
        var_r3 = fn_80160030(var_r3);
        M2C_FIELD(arg0, u32 *, 0x40) = 0U;
    }
    if (arg0 == (u32) lbl_80386178) {
        lbl_80386178 = 0U;
    }
    return var_r3;
}
