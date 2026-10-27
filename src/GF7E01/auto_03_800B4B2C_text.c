#include "types.h"

extern void *lbl_80386118;
extern s32 lbl_80386124;

s32 fn_800B4B2C(void) {
    u8 var_r4;

    var_r4 = 0;
    if (((s32) lbl_80386124 != 0) || ((u32) M2C_FIELD(lbl_80386118, u32 *, 0x4C) != 0U)) {
        var_r4 = 1;
    }
    return var_r4 != 0;
}

s32 fn_800B4B64(void) {
    return 1;
}
