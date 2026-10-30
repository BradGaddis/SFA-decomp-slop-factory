#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern f32 lbl_80385B08;
__declspec(section ".data") extern const f32 lbl_4_rodata_B0;
__declspec(section ".data") extern const f32 lbl_4_rodata_C8;

void fn_4_1BCC(u8 *self) {
    if (*(u8 *)(lbl_802A2B60 + 0x168) == 0) {
        return;
    }
    *(f32 *)(self + 0x134) -= lbl_80385B08;
    if (*(f32 *)(self + 0x134) <= lbl_4_rodata_B0) {
        *(f32 *)(self + 0x138) -= lbl_80385B08 / lbl_4_rodata_C8;
        if (*(f32 *)(self + 0x138) < lbl_4_rodata_B0) {
            *(f32 *)(self + 0x138) = lbl_4_rodata_B0;
        }
    }
    *(f32 *)(self + 0x7C) = *(f32 *)(self + 0x138);
    *(f32 *)(self + 0xCC) = *(f32 *)(self + 0x138);
    *(f32 *)(self + 0x11C) = *(f32 *)(self + 0x138);
}
