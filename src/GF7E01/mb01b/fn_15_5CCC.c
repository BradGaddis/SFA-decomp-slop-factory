#include "types.h"

extern f32 lbl_15_rodata_C0;
extern f32 lbl_15_rodata_210;
extern f32 lbl_15_rodata_1C8;
extern f32 lbl_15_rodata_F4;
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D1600(void *, u32, u32, u32);

void fn_15_5CCC(u8 *arg0, u8 *arg1, f32 *arg2, f32 *arg3)
{
    f32 buf[8];
    u32 pair[2];
    f32 x, y, z;
    f32 s, inv;
    f64 v0, v1, v2;
    f64 p0, p1, p2;
    f32 a0, a1, a2;
    u8 g;

    g = 0;
    if (*(u8 **)(arg0 + 0xc) != 0
        && *(u32 *)(*(u8 **)(arg0 + 0xc)) == *(u32 *)(arg0 + 0x10))
        g = 1;
    if (g != 0)
        return;

    *(f32 *)(arg0 + 0x0) = lbl_15_rodata_C0;
    *(f32 *)(arg0 + 0x80) = arg3[0];
    *(f32 *)(arg0 + 0x84) = arg3[1];
    *(f32 *)(arg0 + 0x88) = arg3[2];
    x = *(f32 *)(arg0 + 0x80);
    y = *(f32 *)(arg0 + 0x84);
    z = *(f32 *)(arg0 + 0x88);
    a0 = arg2[0];
    a1 = arg2[1];
    a2 = arg2[2];
    s = x * x + y * y + z * z;
    inv = lbl_15_rodata_C0;
    if (s != lbl_15_rodata_C0) {
        inv = (f32)__frsqrte(s);
    }
    v0 = x * inv;
    v1 = y * inv;
    v2 = z * inv;
    buf[2] = v0;
    buf[3] = v1;
    buf[4] = v2;
    p0 = (f32)v0 * lbl_15_rodata_210;
    p1 = (f32)v1 * lbl_15_rodata_210;
    p2 = (f32)v2 * lbl_15_rodata_210;
    *(f32 *)(arg0 + 0x80) = (f32)p0 + a0;
    *(f32 *)(arg0 + 0x84) = (f32)p1 + a1;
    *(f32 *)(arg0 + 0x88) = (f32)p2 + a2;
    *(f32 *)(arg0 + 0x98) = lbl_15_rodata_C0;
    *(f32 *)(arg0 + 0x9c) = lbl_15_rodata_C0;
    *(f32 *)(arg0 + 0xa0) = lbl_15_rodata_C0;
    buf[5] = p0;
    buf[6] = p1;
    buf[7] = p2;
    *(f32 *)(arg0 + 0xa4) = lbl_15_rodata_1C8 * arg3[0];
    *(f32 *)(arg0 + 0xa8) = lbl_15_rodata_1C8 * arg3[1];
    *(f32 *)(arg0 + 0xac) = lbl_15_rodata_C0;
    fn_800D335C(buf, arg0 + 0xc, arg1, 0xc7, 0, 0, 0, 1, lbl_15_rodata_F4);
    pair[0] = *(u32 *)(arg0 + 0xc);
    pair[1] = *(u32 *)(arg0 + 0x10);
    fn_800D1600(pair, 0xb, (u32)(arg0 + 0x14), 0xffffffff);
}
