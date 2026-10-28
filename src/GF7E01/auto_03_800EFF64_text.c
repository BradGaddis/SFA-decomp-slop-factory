#include "types.h"

extern const f32 lbl_80389940;
extern u32 lbl_80386278;

s32 fn_800EFF64(u8 *p) {
    return *(f32 *)(p + 0x10) >= lbl_80389940;
}

u32 fn_800EFF80(void) {
    return lbl_80386278;
}
