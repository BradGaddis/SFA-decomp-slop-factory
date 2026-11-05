#include "types.h"

extern f32 lbl_80389ACC;
extern f32 lbl_80389AD0;

s32 fn_800F4474(u8 *p) {
    if (M2C_FIELD(p, f32 *, 0x10) >= lbl_80389ACC) {
        return 1;
    }
    return 0;
}

u32 fn_800F4490(void) {
    return 0;
}

void fn_800F4498(u8 *p) {
    M2C_FIELD(p, f32 *, 0x10) = lbl_80389AD0;
}
