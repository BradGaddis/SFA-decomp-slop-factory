#include "types.h"

void fn_801BCD74(u8 *arg0, u8 *arg1) {
    u32 *row;
    u8 *src;
    u8 *dst;
    s32 stride;
    s32 n;
    u32 c;
    f32 v0;
    f32 v1;
    f32 v2;
    f32 v3;

    src = arg0;
    row = (u32 *) (arg1 + 4);
    n = 6;
    do {
        dst = (u8 *) row[0];
        stride = (s32) row[1];
        row += 2;
        if (((u32) dst & 0x1F) == 0) {
            c = 2;
            do {
                __dcbz(dst, 0);
                v0 = *(f32 *) (src + 0);
                v1 = *(f32 *) (src + 0x4);
                v2 = *(f32 *) (src + 0x8);
                v3 = *(f32 *) (src + 0xc);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                __dcbz(dst, 0);
                v0 = *(f32 *) (src + 0x10);
                v1 = *(f32 *) (src + 0x14);
                v2 = *(f32 *) (src + 0x18);
                v3 = *(f32 *) (src + 0x1c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                __dcbz(dst, 0);
                v0 = *(f32 *) (src + 0x20);
                v1 = *(f32 *) (src + 0x24);
                v2 = *(f32 *) (src + 0x28);
                v3 = *(f32 *) (src + 0x2c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                __dcbz(dst, 0);
                v0 = *(f32 *) (src + 0x30);
                v1 = *(f32 *) (src + 0x34);
                v2 = *(f32 *) (src + 0x38);
                v3 = *(f32 *) (src + 0x3c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                src += 0x40;
                c -= 1;
            } while (c != 0);
        } else {
            c = 2;
            do {
                v0 = *(f32 *) (src + 0);
                v1 = *(f32 *) (src + 0x4);
                v2 = *(f32 *) (src + 0x8);
                v3 = *(f32 *) (src + 0xc);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                v0 = *(f32 *) (src + 0x10);
                v1 = *(f32 *) (src + 0x14);
                v2 = *(f32 *) (src + 0x18);
                v3 = *(f32 *) (src + 0x1c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                v0 = *(f32 *) (src + 0x20);
                v1 = *(f32 *) (src + 0x24);
                v2 = *(f32 *) (src + 0x28);
                v3 = *(f32 *) (src + 0x2c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                v0 = *(f32 *) (src + 0x30);
                v1 = *(f32 *) (src + 0x34);
                v2 = *(f32 *) (src + 0x38);
                v3 = *(f32 *) (src + 0x3c);
                *(f32 *) (dst + 0) = v0;
                *(f32 *) (dst + 2) = v1;
                *(f32 *) (dst + 4) = v2;
                *(f32 *) (dst + 6) = v3;
                dst += stride;
                src += 0x40;
                c -= 1;
            } while (c != 0);
        }
    } while (--n > 0);
}
