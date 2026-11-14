#include "types.h"

extern "C" void *memcpy(void *dst, const void *src, u32 n);

extern "C" void fn_800EF924(u8 *o, s32 n, u8 *src, u8 *src2) {
    s32 sum;
    s32 i;

    sum = 0;
    for (i = 0; i < n; i++) {
        sum += src[i * 4];
    }
    if (n < 0x14 && sum < 0x3C) {
        *(s32 *)(o + 0x178) = n;
        memcpy(o + 0x34, src, n * 4);
        memcpy(o + 0x84, src2, sum * 4);
        *(s32 *)(o + 0x174) = 0;
    }
}
