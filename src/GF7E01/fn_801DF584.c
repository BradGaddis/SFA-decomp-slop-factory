#include "types.h"

void fn_801DF584(u32 *p, u32 v, u32 n) {
    u32 i;
    p += n;
    i = (n & 0xF) + 1;
    while (--i) {
        *--p = v;
    }
    i = (n >> 4) + 1;
    while (--i) {
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
        *--p = v;
    }
}
