#include "types.h"
extern s32 fn_11_342D8(u8);
extern u8 *fn_11_34440(u8, s32);

u32 fn_11_35BA4(u8 * __restrict arg0, u8 * __restrict arg1) {
    u8 *self = arg0;
    s32 i; u8 *base; u8 *w; u8 *t; u8 *o; s32 n;
    t = (u8 *) fn_11_342D8(arg1[0xe]);
    n = (s8) self[0x13];
    if (n == 2 || n < 2 || n >= 4) return 1;
    base = (u8 *) ((u32) t + *(u32 *) (t + 0x10) + 0x10);
    base += *(u32 *) (self + 0x14) * 8;
    w = (u8 *) ((u32) t + *(u32 *) base);
    for (i = 0; i < (s8) base[4]; i++, w += 2) {
        o = fn_11_34440(arg1[0xe], *(s16 *) w);
        o[6] |= 1;
    }
    return 0xFFFFFFFF;
}
