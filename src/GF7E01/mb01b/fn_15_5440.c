#include "types.h"

extern const f32 lbl_15_rodata_1E0;
extern const f32 lbl_15_rodata_1E4;
extern const f32 lbl_15_rodata_C0;
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_15_data_94[];
extern void fn_800293D0(u8 *, f32 *, u8 *, u32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80091020(f32);

void fn_15_5440(u8 *self) {
    u8 *a = *(u8 **)(self + 0x10);
    u8 *b = *(u8 **)(a + 0x10);
    f32 v[3];
    s32 i;

    *(f32 *)(self + 0xE8) = *(f32 *)(a + 0xE8);
    *(u32 *)(b + 0x13C) += *(s16 *)(self + 0xDE);
    if (*(u8 *)(b + 0x12C) != 0 && *(u8 *)(b + 0x12B) == 0) {
        *(u8 *)(self + 0xCC) = 0x1E;
        if (*(s32 *)(self + 0x100) >= 0x73A) {
            *(u8 *)(b + 0x12C) = 0;
            *(u8 *)(b + 0x14D) = 1;
            *(u32 *)(self + 0x100) = 0;
        }
    } else {
        *(u8 *)(self + 0xCC) = 0x10;
        *(u32 *)(self + 0x100) = 0;
        *(u8 *)(b + 0x14E) = 0;
    }
    if (*(u8 *)(b + 0x12B) != 0)
        return;
    if (*(u8 *)(b + 0x129) == 0)
        return;
    *(u8 *)(b + 0x129) = 0;
    if (*(u8 *)(b + 0xF5) == 0)
        return;
    v[0] = *(f32 *)(self + 0x70);
    v[1] = lbl_15_rodata_1E0 + *(f32 *)(self + 0x74);
    v[2] = *(f32 *)(self + 0x78);
    for (i = 0; i < 4; i++)
        fn_800293D0(self, v, lbl_15_data_94 + i * 0xC, *(u32 *)(b + 0xC8), 0x7B);
    fn_80091E9C(0x16, 0, 0, 0, *(f32 *)lbl_15_rodata_EC, lbl_15_rodata_C0);
    fn_80091020(lbl_15_rodata_1E4);
}
