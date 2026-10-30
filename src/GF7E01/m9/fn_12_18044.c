#include "types.h"

extern u8 lbl_802B2900;
extern const f32 lbl_12_rodata_A64;
extern const f32 lbl_12_rodata_A68;
extern const f32 lbl_12_rodata_A6C;

extern f32 fn_800317AC(s32, f32, f32, f32);
extern f32 fn_80066520(f32 *, void *, void *, s32);
extern void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);

void fn_12_18044(u8 *self) {
    f32 v[3];
    u8 buf[0x34];
    f32 ret;

    v[0] = *(f32 *) (self + 0x80);
    v[1] = *(f32 *) (self + 0x84);
    v[2] = *(f32 *) (self + 0x88);
    v[1] += lbl_12_rodata_A64;
    *(s16 *) buf = -1;
    ret = fn_80066520(v, buf, self, 0x20);
    if (*(s16 *) buf >= 0 && *(f32 *) (buf + 0x18) <= v[1] &&
        *(f32 *) (buf + 0x18) >= v[1] - lbl_12_rodata_A68) {
        *(f32 *) (self + 0x84) = fn_800317AC(0x898, *(f32 *) (self + 0x84), ret,
                                             lbl_12_rodata_A6C);
    }
    fn_8008C92C(self + 0x80, self + 0x1D0, self + 0x1E8, self + 0x1C0, 0, 6, 0);
    if (*(u16 *) (self + 0x08) != 0) {
        if (*(u32 *) (*(u32 *) (self + 0x18) + 0x15C) == 1) {
            if (*(u16 *) (self + 0x08) != 0) {
                fn_8003CE84(&lbl_802B2900, self);
            }
            fn_8003CFD0(&lbl_802B2900, self);
        }
    }
}
