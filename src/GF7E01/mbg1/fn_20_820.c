#include "types.h"

extern void fn_8012F190(u32, u32, u32);

void fn_20_820(u32 *a, u8 *b, u32 k) {
    u32 t;
    u32 stride;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 st;
    u32 acc;
    u32 hi5;
    u32 lo;
    u32 base;
    u32 i;
    u32 n;
    u32 mask;
    u32 h;
    u32 l;
    u8 *src;

    t = *(u32 *) ((u8 *) a + 8);
    stride = 0x100;
    if (t <= 0x100000) {
        stride = t >> 12;
    }
    src = b;
    v0 = (k & 0x40) << 5;
    v1 = (k & 0x180) >> 4;
    base = v0 + v1;
    v2 = (k & 0x3E00) << 3;
    base = base + v2;
    v3 = (k & 0x3F) << 5;
    base = v3 + base;
    st = stride >> 3;
    acc = 0;
    hi5 = (k >> 4) & 0x1F;
    i = 0;
    do {
        acc = i * st;
        if (i & 1) {
            lo = src[7 - (i >> 1)] | (src[0xF - (i >> 1)] << 8);
        } else {
            n = i >> 1;
            lo = src[n] | (src[n + 8] << 8);
        }
        mask = 0x8080;
        for (n = 0; n < 8; n++) {
            h = (lo & mask) & 0xFF00;
            l = (lo & mask) & 0xFF;
            mask >>= 1;
            ((u8 *) (base + (acc << 12)))[*(u32 *) ((u8 *) a + 0xC) + n] =
                (h ? 2 : 0) | (l ? 1 : 0);
        }
        fn_8012F190(v1 + (*(u32 *) ((u8 *) a + 0xC) +
                          (v3 + (v0 + ((hi5 + acc) << 12)))),
                    0x20, lo);
        i++;
    } while (i < 8);
}
