#include "types.h"

extern const f32 lbl_16_rodata_26C;
extern const f32 lbl_16_rodata_2B8;
extern const f32 lbl_16_rodata_2BC;
extern f32 fn_800317AC(s32, f32, f32, f32);

void fn_16_20D8(u8 *self) {
    u8 *p;
    f32 scale;

    p = *(u8 **)(self + 0xEC);
    if (p != NULL && *(u32 *)p == *(u32 *)(self + 0xF0)) {
        p = *(u8 **)(self + 0xEC);
    } else {
        p = NULL;
    }
    if (p != NULL) {
        if (*(s32 *)(p + 0x34) == 2) {
            *(u16 *)(self + 6) |= 2;
            scale = lbl_16_rodata_2B8;
        } else {
            *(u16 *)(self + 6) &= ~2;
            scale = lbl_16_rodata_2BC;
        }
        *(f32 *)(self + 0x84) = fn_800317AC(0x96, *(f32 *)(self + 0x84), scale, lbl_16_rodata_26C);
    }
}
