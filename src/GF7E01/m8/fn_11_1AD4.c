#include "types.h"

extern const f32 lbl_11_rodata_3C4[];
extern const f32 lbl_11_rodata_3C8[];
extern const f32 lbl_11_rodata_3CC[];

extern s32 fn_800203E4(u32);

void fn_11_1AD4(u8 *self) {
    *(f32 *) (self + 0x0) = lbl_11_rodata_3C4[0] + (f32) (fn_800203E4(0x32) - 0x19);
    *(f32 *) (self + 0x4) = lbl_11_rodata_3C8[0] + (f32) fn_800203E4(0x14);
    *(f32 *) (self + 0x8) = lbl_11_rodata_3CC[0] + (f32) fn_800203E4(0x32);
    if (fn_800203E4(1))
        *(f32 *) (self + 0x8) = -*(f32 *) (self + 0x8);
}
