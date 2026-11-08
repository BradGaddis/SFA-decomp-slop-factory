#include "types.h"

extern u32 lbl_80385B10;
extern u32 lbl_80385B14[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];

__declspec(section ".rodata") extern const f32 lbl_4_rodata_F0[];
__declspec(section ".rodata") extern const f32 lbl_4_rodata_F4;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_F8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_C8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_B0;

void fn_80058F50(void);

void fn_4_1A70(u8 *self) {
    u8 *p;
    f32 f0, f1, f2, f3, f4, f5, f6, f7, f8;
    u8 m0v, m1v;

    if (lbl_80385B14[0] != *(u32 *)(self + 0x130)) {
        return;
    }
    p = (u8 *)lbl_80385B10;
    f5 = *(f32 *)(p + 0x74);
    f0 = lbl_4_rodata_F0[0];
    f7 = f5 / f0;
    f3 = lbl_4_rodata_F4;
    f4 = lbl_4_rodata_C8;
    f2 = *(f32 *)(p + 0x6C);
    f1 = *(f32 *)(p + 0x78);
    f0 = *(f32 *)(p + 0x70);
    m0v = lbl_802A2B60[0x153];
    f5 = f5 * f4 + f2;
    m1v = lbl_802A2E54[7];
    f8 = f3 * f7;
    f6 = f1 * f4 + f0;
    if (m0v == m1v) {
        f1 = f5 - f8;
        f2 = f6 - f8;
        f0 = f5 + f8;
        *(f32 *)(self + 0x40) = f1;
        *(f32 *)(self + 0x44) = f2;
        *(f32 *)(self + 0x64) = f7;
        *(f32 *)(self + 0x60) = f7;
        *(f32 *)(self + 0x90) = f0;
        *(f32 *)(self + 0x94) = f2;
        *(f32 *)(self + 0xB4) = f7;
        *(f32 *)(self + 0xB0) = f7;
    } else {
        f1 = lbl_4_rodata_F8;
        f2 = f5 - f8;
        f0 = f5 + f8;
        f4 = f6 - f8;
        f2 = f2 - f1;
        f0 = f3 + f0;
        f1 = f1 + f4;
        *(f32 *)(self + 0x40) = f2;
        *(f32 *)(self + 0x44) = f1;
        *(f32 *)(self + 0x64) = f7;
        *(f32 *)(self + 0x60) = f7;
        *(f32 *)(self + 0x90) = f0;
        *(f32 *)(self + 0x94) = f4;
        *(f32 *)(self + 0xB4) = f7;
        *(f32 *)(self + 0xB0) = f7;
    }
    if (*(s32 *)(self + 0x3C) != 2) {
        f0 = f6 + f8;
        *(f32 *)(self + 0xE0) = f5;
        *(f32 *)(self + 0xE4) = f0;
        *(f32 *)(self + 0x104) = f7;
        *(f32 *)(self + 0x100) = f7;
    } else {
        *(f32 *)(self + 0xE0) = f5;
        *(f32 *)(self + 0xE4) = f6;
        *(f32 *)(self + 0x104) = f7;
        *(f32 *)(self + 0x100) = f7;
    }
    if (*(s32 *)(self + 0x3C) == 2) {
        *(f32 *)(self + 0x7C) = lbl_4_rodata_B0;
        *(f32 *)(self + 0xCC) = lbl_4_rodata_B0;
    }
    fn_80058F50();
}
