#include "types.h"

extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8001F670(u32, s32);
extern void fn_8003CFD0(void *, void *);
extern f32 lbl_12_bss_2D4[];
extern const f32 lbl_12_rodata_E88;
extern const f32 lbl_12_rodata_DC0;
extern const f32 lbl_12_rodata_E8C;
extern const f32 lbl_12_rodata_E90;
extern const f32 lbl_12_rodata_DA8;
extern u8 lbl_802B2900[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;

void fn_12_23220(u8 * __restrict self) {
    u8 *self_ = self;
    s16 sp[3];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 r;
    f32 lo;
    f32 hi;
    f32 s2;
    s32 timer;

    if (*(f32 *) (self_ + 0x10C) < lbl_12_rodata_E88) {
        *(f32 *) (self_ + 0x10C) = lbl_12_rodata_DC0 * lbl_80385B00 +
                                  *(f32 *) (self_ + 0x10C);
    }
    *(f32 *) (self_ + 0xC0) += *(f32 *) (self_ + 0xCC);
    *(f32 *) (self_ + 0xC4) += *(f32 *) (self_ + 0xD0);
    *(f32 *) (self_ + 0xC8) += *(f32 *) (self_ + 0xD4);
    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    fn_800139B8(self_ + 0xD8, sp, 0, self_ + 0xC0);
    *(f32 *) (self_ + 0xD8) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xDC) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xE0) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xE4) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xE8) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xEC) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xF0) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xF4) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0xF8) *= *(f32 *) (self_ + 0x10C);
    *(f32 *) (self_ + 0x80) = *(f32 *) (self_ + 0xC0);
    *(f32 *) (self_ + 0x84) = *(f32 *) (self_ + 0xC4);
    *(f32 *) (self_ + 0x88) = *(f32 *) (self_ + 0xC8);
    *(s32 *) (self_ + 0x90) = sp[0];
    *(s32 *) (self_ + 0x94) = sp[1];
    *(s32 *) (self_ + 0x98) = sp[2];
    fn_80011CCC(self_ + 0x40, self_ + 0xD8);
    r = *(f32 *) (self_ + 0x10C) * *(f32 *) (self_ + 0x10C);
    dz = lbl_12_bss_2D4[2] - *(f32 *) (self_ + 0xC8);
    dx = lbl_12_bss_2D4[0] - *(f32 *) (self_ + 0xC0);
    dy = lbl_12_bss_2D4[1] - *(f32 *) (self_ + 0xC4);
    lo = r * lbl_12_rodata_E8C;
    hi = r * lbl_12_rodata_E90;
    if ((dz * dz < lbl_12_rodata_DA8) != 0) {
        s2 = dx * dx + dy * dy;
        if (lo < s2 && s2 < hi) {
            fn_8001F670(*(u32 *) (self_ + 0x10), 0xA4);
        }
    }
    timer = *(s32 *) (self_ + 0x108);
    if (timer > 0) {
        *(s32 *) (self_ + 0x108) = timer - lbl_80385AFC;
        if (*(s32 *) (self_ + 0x108) <= 0) {
            *(s32 *) (self_ + 0x108) = 0;
            fn_8003CFD0(lbl_802B2900, self_);
        }
    }
}
