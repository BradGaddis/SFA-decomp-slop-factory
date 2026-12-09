#include "types.h"

extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2B60[];
extern f32 lbl_80385AF8;

__declspec(section ".rodata") extern const f64 lbl_4_rodata_D8;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_C4;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_C0;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_BC;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_CC;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_D0;

u32 fn_800A0984(u32, s32);
f32 fn_8015EFD0(s32);

void fn_4_168C(u8 *self) {
    s32 v;
    s32 t;
    u8 *p;

    if (*(s32 *)(self + 0x34) == 0) {
        *(s32 *)(self + 0xE4) = 0;
        *(s32 *)(self + 0xE8) = 0;
        *(f32 *)(self + 0x94) = lbl_4_rodata_C4 * (f32) * (s32 *)(self + 0xE4) + lbl_4_rodata_C0;
        *(f32 *)(self + 0xCC) = lbl_4_rodata_BC;
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        return;
    }
    if (!(*(u16 *)(lbl_802A2B60 + 0x148) & 0x100)) {
        if (fn_800A0984(*(u32 *)(self + 0xE0), 8) != 0) {
            *(s32 *)(self + 0xE8) = 0;
            *(s32 *)(self + 0xE4) = *(s32 *)(self + 0xE4) - 1;
            if (*(s32 *)(self + 0xE4) < 0) {
                *(s32 *)(self + 0xE4) = 3;
            }
        }
        if (fn_800A0984(*(u32 *)(self + 0xE0), 4) != 0) {
            *(s32 *)(self + 0xE8) = 0;
            *(s32 *)(self + 0xE4) = *(s32 *)(self + 0xE4) + 1;
            if (*(s32 *)(self + 0xE4) > 3) {
                *(s32 *)(self + 0xE4) = 0;
            }
        }
        *(f32 *)(self + 0x94) = lbl_4_rodata_C4 * (f32) * (s32 *)(self + 0xE4) + lbl_4_rodata_C0;
        t = *(s32 *)(self + 0xE8) + (s32)(lbl_4_rodata_CC * (lbl_4_rodata_D0 / lbl_80385AF8));
        *(s32 *)(self + 0xE8) = t;
        p = lbl_8029A8B0 + 0x10;
        *(f32 *)(self + 0xCC) = 0.5f * fn_8015EFD0(t) + 0.5f;
        v = *(s32 *)(p + *(u32 *)(self + 0xE0) * 0x98);
        if ((v & 0x100) && (*(s32 *)(self + 0xE4) > 0)) {
            switch (*(s32 *)(self + 0xE4)) {
            case 1:
                lbl_802A2B60[0x14C] = 2;
                return;
            case 2:
                lbl_802A2B60[0x14C] = 3;
                return;
            case 3:
                lbl_802A2B60[0x14C] = 1;
                return;
            }
        } else if (v & 0x1300) {
            *(s32 *)(*(u32 *)(self + 0x10) + 0x38) = 1;
        }
    }
}
