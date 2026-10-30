#include "types.h"

extern const f32 lbl_11_rodata_3E4[];
extern const f32 lbl_11_rodata_3E8[];
extern const f32 lbl_11_rodata_3EC[];

extern s32 fn_800203E4(u32);

void fn_11_1C00(u8 *self) {
    fn_800203E4(0xFFFF);
    *(f32 *) (self + 0x0) = lbl_11_rodata_3E4[0] + (f32) (fn_800203E4(0x32) - 0x19);
    *(f32 *) (self + 0x4) = lbl_11_rodata_3E8[0] + (f32) fn_800203E4(0x14);
    *(f32 *) (self + 0x8) = lbl_11_rodata_3EC[0] + (f32) fn_800203E4(0x32);
    if (fn_800203E4(1))
        *(f32 *) (self + 0x8) = -*(f32 *) (self + 0x8);
}
