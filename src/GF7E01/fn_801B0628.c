#include "types.h"

u32 fn_801B0628(u8 *src, u8 *dst) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        s32 q;
        s32 m;
        s32 r;
        s32 v;

        v = (s8) src[0];
        q = v / 8;
        m = v % 8;
        if ((q % 2) == 0) {
            m = m * 2;
        } else {
            q = q - 1;
            m = m * 2 + 1;
        }
        r = q * 8 + m;
        if (r < 0 || r >= 0x100) {
            for (;;) {
            }
        }
        dst[0] = (s8) r;

        v = (s8) src[1];
        q = v / 8;
        m = v % 8;
        if ((q % 2) == 0) {
            m = m * 2;
        } else {
            q = q - 1;
            m = m * 2 + 1;
        }
        r = q * 8 + m;
        if (r < 0 || r >= 0x100) {
            for (;;) {
            }
        }
        dst[1] = (s8) r;

        src += 2;
        dst += 2;
    }
    return (u32) src;
}
