#include "types.h"

extern void fn_8003CFD0(void *, void *);
extern const f32 lbl_16_rodata_23C;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[0x80];

void fn_16_640(u8 *self) {
    *(f32 *)(self + 0xC4) = *(f32 *)(self + 0xC4) + *(f32 *)(self + 0xD0);
    *(f32 *)(self + 0x80) = *(f32 *)(self + 0x80) + *(f32 *)(self + 0xC0);
    *(f32 *)(self + 0x84) = *(f32 *)(self + 0x84) + *(f32 *)(self + 0xC4);
    *(f32 *)(self + 0x88) = *(f32 *)(self + 0x88) + *(f32 *)(self + 0xC8);
    *(f32 *)(self + 0x70) = *(f32 *)(self + 0x80);
    *(f32 *)(self + 0x74) = *(f32 *)(self + 0x84);
    *(f32 *)(self + 0x78) = *(f32 *)(self + 0x88);
    *(f32 *)(self + 0xCC) = *(f32 *)(self + 0xCC) - lbl_80385B08;
    if (*(f32 *)(self + 0xCC) < lbl_16_rodata_23C) {
        fn_8003CFD0(lbl_802B2900, self);
    }
}
