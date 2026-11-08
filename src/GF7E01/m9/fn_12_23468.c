#include "types.h"

extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_80011CCC(void *, void *, f32);
extern void fn_8001F670(u32, s32);
extern void fn_8003CFD0(void *, void *);
extern f32 lbl_12_bss_2D4[];
extern const f32 lbl_12_rodata_D7C;
extern const f32 lbl_12_rodata_E8C;
extern const f32 lbl_12_rodata_E94;
extern u8 lbl_802B2900[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;

void fn_12_23468(u8 *self) {
    volatile s16 spC;
    volatile s16 spA;
    volatile s16 sp8;
    f32 old;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 r;
    s32 timer;

    *(f32 *) (self + 0x10C) = lbl_12_rodata_D7C *
        (lbl_12_rodata_E94 - *(f32 *) (self + 0x10C)) * lbl_80385B00 +
        *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xC0) += *(f32 *) (self + 0xCC);
    *(f32 *) (self + 0xC4) += *(f32 *) (self + 0xD0);
    *(f32 *) (self + 0xC8) += *(f32 *) (self + 0xD4);
    sp8 = 0;
    spA = 0;
    spC = 0;
    fn_800139B8(self + 0xD8, (void *)&sp8, 0, self + 0xC0);
    *(f32 *) (self + 0xD8) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xDC) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xE0) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xE4) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xE8) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xEC) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xF0) *= *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0xF4) *= *(f32 *) (self + 0x10C);
    old = *(f32 *) (self + 0xF8);
    *(f32 *) (self + 0xF8) = old * *(f32 *) (self + 0x10C);
    *(f32 *) (self + 0x80) = *(f32 *) (self + 0xC0);
    *(f32 *) (self + 0x84) = *(f32 *) (self + 0xC4);
    *(f32 *) (self + 0x88) = *(f32 *) (self + 0xC8);
    *(s32 *) (self + 0x90) = sp8;
    *(s32 *) (self + 0x94) = spA;
    *(s32 *) (self + 0x98) = spC;
    fn_80011CCC(self + 0x40, self + 0xD8, old);
    dy = lbl_12_bss_2D4[1] - *(f32 *) (self + 0xC4);
    dx = lbl_12_bss_2D4[0] - *(f32 *) (self + 0xC0);
    dz = lbl_12_bss_2D4[2] - *(f32 *) (self + 0xC8);
    r = *(f32 *) (self + 0x10C);
    if (dx * dx + dy * dy + dz * dz < lbl_12_rodata_E8C * r * r) {
        fn_8001F670(*(u32 *) (self + 0x10), 0xA1);
    }
    timer = *(s32 *) (self + 0x108);
    if (timer > 0) {
        *(s32 *) (self + 0x108) = timer - lbl_80385AFC;
        if (*(s32 *) (self + 0x108) <= 0) {
            *(s32 *) (self + 0x108) = 0;
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}
