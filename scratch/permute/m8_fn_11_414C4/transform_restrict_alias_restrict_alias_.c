#include "types.h"

extern void fn_8015E8A8(f32 *, f32 *, u8 *);
extern f32 fn_8015ECE4(f32 *);
extern void fn_8015E904(f32 *, f32 *);
extern void fn_8015E8DC(f32 *, f32 *);
extern f32 fn_11_38D38(u32, u32);
extern f32 lbl_80385B08[];
extern const f32 lbl_11_rodata_1658;

void fn_11_414C4(u8 * __restrict self) {
    u8 *self_ = self;
    u8 *q = *(u8 **)(self_ + 0x108);
    f32 src[4] __attribute__((aligned(16)));
    f32 m[4];
    f32 out[4];
    f32 s;
    f32 d;

    src[0] = *(f32 *)(q + 0x10);
    src[1] = *(f32 *)(q + 0x14);
    src[2] = *(f32 *)(q + 0x18);
    *(f32 *)(self_ + 0x1C0) = src[0];
    *(f32 *)(self_ + 0x1C4) = src[1];
    *(f32 *)(self_ + 0x1C8) = src[2];
    fn_8015E8A8(m, src, self_ + 0x80);
    s = fn_8015ECE4(m);
    fn_8015E904(m, m);
    d = *(f32 *)(q + 4);
    if (lbl_11_rodata_1658 == d)
        d = lbl_80385B08[0] * fn_11_38D38(*(u32 *)(self_ + 0x104), 5);
    else
        d = d * lbl_80385B08[0];
    *(f32 *)(self_ + 0x184) = s / d;
    fn_8015E8DC(out, m);
    *(f32 *)(self_ + 0x1B4) = out[0];
    *(f32 *)(self_ + 0x1B8) = out[1];
    *(f32 *)(self_ + 0x1BC) = out[2];
    *(u16 *)(self_ + 0x10E) = *(u32 *)(q + 0x1C);
    *(s16 *)(self_ + 0x10C) += 1;
}
