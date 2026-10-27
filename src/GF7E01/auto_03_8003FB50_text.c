#include "types.h"

__declspec(section ".data") extern u32 lbl_802B2B00[];
extern s32 lbl_80385D44;

u32 fn_8003FB50(u32 arg0, f32 farg0, f32 farg1) {
    u32 var_r3;

    var_r3 = arg0;
    if ((s32) var_r3 < 5) {
        var_r3 = lbl_802B2B00[var_r3];
        if ((var_r3 != 0) && (M2C_FIELD(var_r3, f32 *, 0x240) < farg0)) {
            M2C_FIELD(var_r3, f32 *, 0x240) = farg0;
            M2C_FIELD(var_r3, f32 *, 0x244) = farg1;
            return var_r3;
        }
    }
    return var_r3;
}

void fn_8003FB88(void) {
    lbl_80385D44 = 0;
}
