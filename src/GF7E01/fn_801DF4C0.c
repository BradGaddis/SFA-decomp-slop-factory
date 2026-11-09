#include "types.h"

void fn_801DF4C0(u32 *dst, u32 *src, u32 n) {
    s32 a;
    s32 b;
    u32 x0;
    u32 x1;
    u32 x2;
    u32 x3;

    a = (n & 0xF) + 1;
    while (--a) {
        *dst++ = *src++;
    }
    b = (n >> 4) + 1;
    while (--b) {
        x0 = src[0]; x1 = src[1]; x2 = src[2]; x3 = src[3];
        dst[0] = x0; dst[1] = x1; dst[2] = x2; dst[3] = x3;
        x0 = src[4]; x1 = src[5]; x2 = src[6]; x3 = src[7];
        dst[4] = x0; dst[5] = x1; dst[6] = x2; dst[7] = x3;
        x0 = src[8]; x1 = src[9]; x2 = src[10]; x3 = src[11];
        dst[8] = x0; dst[9] = x1; dst[10] = x2; dst[11] = x3;
        x0 = src[12]; x1 = src[13]; x2 = src[14]; x3 = src[15];
        dst[12] = x0; dst[13] = x1; dst[14] = x2; dst[15] = x3;
        src += 16;
        dst += 16;
    }
}
