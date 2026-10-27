#include "types.h"

extern u8 lbl_80385C90;

void fn_8001F4C0(void *arg0, u16 arg1) {
    u16 var_r4;

    var_r4 = arg1;
    if ((u8) lbl_80385C90 == 0) {
        var_r4 = (var_r4 >> 1U) & 0x7FFF;
        if (var_r4 == 0) {
            var_r4 = 1;
        }
    }
    M2C_FIELD(arg0, u16 *, 0xDE) = var_r4;
    M2C_FIELD(arg0, u16 *, 0xE0) = var_r4;
}

u32 fn_8001F4E4(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if ((u8) lbl_80385C90 == 0) {
        var_r3 = (var_r3 >> 1U) & 0x7FFF;
        if (var_r3 == 0) {
            return 1U;
        }
    }
    return var_r3;
}
