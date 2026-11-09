#include "types.h"

void fn_801F7254(u8 *dst, u8 *src, u32 n) {
    u32 t;
    u32 *sw;
    u32 *dw;

    t = (0u - (u32) dst) & 3;
    --dst;
    --src;
    if (t != 0) {
        n -= t;
        do {
            *++dst = *++src;
        } while (--t != 0);
    }

    sw = (u32 *) (src + 1) - 1;
    dw = (u32 *) (dst + 1) - 1;

    t = n >> 5;
    if (t != 0) {
        do {
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
            *++dw = *++sw;
        } while (--t != 0);
    }

    t = (n >> 2) & 7;
    if (t != 0) {
        do {
            *++dw = *++sw;
        } while (--t != 0);
    }

    t = n & 3;
    src = (u8 *) sw + 3;
    dst = (u8 *) dw + 3;
    if (t != 0) {
        do {
            *++dst = *++src;
        } while (--t != 0);
    }
}
