#include "types.h"

extern u8 lbl_15_data_94[];
__declspec(section ".rodata") extern const f32 lbl_15_rodata_1E0;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_1E4;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_EC;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_C0;
extern void fn_800293D0(void *, void *, void *, s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80091020(f32);

void fn_15_5440(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *p1;
    u8 *p2;
    f32 v[3];
    s32 i;

    p1 = *(u8 **) (self_ + 0x10);
    p2 = *(u8 **) (p1 + 0x10);
    *(f32 *) (self_ + 0xe8) = *(f32 *) (p1 + 0xe8);
    *(u32 *) (p2 + 0x13c) += *(s16 *) (self_ + 0xde);
    if (*(u8 *) (p2 + 0x12c) != 0 && *(u8 *) (p2 + 0x12b) == 0) {
        *(u8 *) (self_ + 0xcc) = 0x1e;
        if (*(s32 *) (self_ + 0x100) >= 0x73a) {
            *(u8 *) (p2 + 0x12c) = 0;
            *(u8 *) (p2 + 0x14d) = 1;
            *(u32 *) (self_ + 0x100) = 0;
        }
    } else {
        *(u8 *) (self_ + 0xcc) = 0x10;
        *(u32 *) (self_ + 0x100) = 0;
        *(u8 *) (p2 + 0x14e) = 0;
    }
    if (*(u8 *) (p2 + 0x12b) == 0) {
        if (*(u8 *) (p2 + 0x129) != 0) {
            *(u8 *) (p2 + 0x129) = 0;
            if (*(u8 *) (p2 + 0xf5) != 0) {
                v[0] = *(f32 *) (self_ + 0x70);
                v[1] = lbl_15_rodata_1E0 + *(f32 *) (self_ + 0x74);
                v[2] = *(f32 *) (self_ + 0x78);
                for (i = 0; i < 4; i++) {
                    fn_800293D0(self_, v, lbl_15_data_94 + i * 0xc, *(u32 *) (p2 + 0xc8), 0x7b);
                }
                fn_80091E9C(0x16, 0, 0, 0, lbl_15_rodata_EC, lbl_15_rodata_C0);
                fn_80091020(lbl_15_rodata_1E4);
            }
        }
    }
}
