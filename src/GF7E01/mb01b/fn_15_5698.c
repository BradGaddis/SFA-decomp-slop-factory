#include "types.h"

extern const f32 lbl_80385B08;
extern const f32 lbl_15_rodata_130;
extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_C0;
extern u32 fn_8003BF68(s32, s32, s32, f32);

void fn_15_5698(u8 *self) {
    u8 *a = *(u8 **)(self + 0x10);
    u8 *b = *(u8 **)(a + 0x10);

    *(f32 *)(self + 0xE8) = *(f32 *)(a + 0xE8);
    if (*(u8 *)(b + 0x12C) != 0 || *(u8 *)(b + 0x12B) != 0) {
        *(f32 *)(self + 0x100) += lbl_80385B08 / lbl_15_rodata_130;
        if (*(f32 *)(self + 0x100) > lbl_15_rodata_EC)
            *(f32 *)(self + 0x100) = lbl_15_rodata_EC;
    } else {
        *(f32 *)(self + 0x100) -= lbl_80385B08 / lbl_15_rodata_130;
        if (*(f32 *)(self + 0x100) < lbl_15_rodata_C0)
            *(f32 *)(self + 0x100) = lbl_15_rodata_C0;
    }
    *(u32 *)(self + 0x94) = fn_8003BF68(0, 0x2000, 1, *(f32 *)(self + 0x100));
}
