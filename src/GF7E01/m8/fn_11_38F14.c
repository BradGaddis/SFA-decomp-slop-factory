#include "types.h"

extern u8 lbl_80386450[];
extern u8 lbl_802B2900[];
extern void *fn_8003D1D4(void *, u32, s32, s32);
extern void fn_80020288(void *, u32);
extern void fn_11_3901C(void);

u8 *fn_11_38F14(u8 *a, u8 *b, u8 *c) {
    u8 *g = *(u8 **) lbl_80386450;
    u8 *o;
    u32 p;

    if (g == 0)
        return 0;
    p = *(u32 *) (g + 0x10C);
    if (p == 0)
        return 0;
    o = (u8 *) fn_8003D1D4(lbl_802B2900, p, -1, 0x60);
    if (o != 0) {
        fn_80020288(o, 0);
        *(u32 *) (o + 0x20) = (u32) fn_11_3901C;
        *(f32 *) (o + 0x38) = (f32) *(s8 *) (b + 0x7);
        *(u32 *) (o + 0x4C) = (u32) b;
        *(f32 *) (o + 0x40) = *(f32 *) (c + 0x0);
        *(f32 *) (o + 0x44) = *(f32 *) (c + 0x4);
        *(f32 *) (o + 0x48) = *(f32 *) (c + 0x8);
        *(u32 *) (o + 0x54) = (u32) a;
        if (a != 0)
            *(u8 *) (o + 0x50) = *(u8 *) (a + 0xE);
    }
    return o;
}
