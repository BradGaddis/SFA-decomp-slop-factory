#include "types.h"

extern void fn_8003CE84(void *, void *);
extern void fn_800C29C4(void);
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_14_2FC(void *);
extern void fn_14_3C4(void);
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_AC;
extern const f32 lbl_14_rodata_B0;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[0x80];

void fn_14_1A8(u8 *self) {
    u8 *g;
    u8 *p;
    f32 zero;

    g = lbl_802A2B60;
    if (*(u16 *)(g + 0x14A) & 0x100) {
        if (*(u16 *)(self + 8) != 0) {
            fn_8003CE84(lbl_802B2900, self);
        }
        return;
    }
    if ((*(u8 *)(g + 0x177) >> 1) & 1) {
        if (*(u16 *)(self + 8) != 0) {
            fn_8003CE84(lbl_802B2900, self);
        }
        return;
    }
    if (*(u16 *)(self + 8) != 0) {
        return;
    }
    fn_800C29C4();
    if ((p = fn_8003D1D4(lbl_802B2900, self, -1, 0x150)) == 0) {
        return;
    }
    fn_8002010C(p, 1, 0);
    zero = lbl_14_rodata_A8;
    *(u32 *)(p + 0xA8) = 0;
    *(f32 *)(p + 0x80) = zero;
    *(f32 *)(p + 0x84) = lbl_14_rodata_AC;
    *(f32 *)(p + 0x88) = lbl_14_rodata_B0;
    *(u32 *)(p + 0x90) = 0;
    *(u32 *)(p + 0x94) = 0;
    *(u32 *)(p + 0x98) = 0;
    *(u8 *)(p + 0xAC) = 2;
    *(u8 *)(p + 0xE4) = 0;
    *(f32 *)(p + 0xD4) = zero;
    *(f32 *)(p + 0xD0) = zero;
    *(f32 *)(p + 0xCC) = zero;
    *(f32 *)(p + 0xE0) = zero;
    *(f32 *)(p + 0xDC) = zero;
    *(f32 *)(p + 0xD8) = zero;
    *(void **)(p + 0x20) = (void *)fn_14_2FC;
    *(void **)(p + 0x24) = (void *)fn_14_3C4;
    *(u32 *)(p + 0x2C) = 0;
    *(u32 *)(p + 0x28) = 0;
    *(u16 *)(p + 6) &= ~1;
}
