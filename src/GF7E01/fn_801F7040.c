#include "types.h"

void fn_801F7040(u8* dst, u8* src, u32 n) {
    u8* d;
    u8* s;
    u32 t;
    u32 q;
    u32 sh;
    u32 rs;
    u32 w;
    u32 prev;

    d = dst + n;
    s = src + n;

    t = (u32)d & 3;
    if (t != 0) {
        n -= t;
        do {
            *--d = *--s;
        } while (--t != 0);
    }

    q = (u32)s & 3;
    sh = q * 8;
    rs = 32 - sh;
    t = n >> 3;

    s = s + (4 - q);
    prev = ((u32*)s)[-1];
    s -= 4;

    do {
        w = ((u32*)s)[-1];
        ((u32*)d)[-1] = (w << sh) | (prev >> rs);
        prev = ((u32*)s)[-2];
        s -= 8;
        d -= 8;
        ((u32*)d)[0] = (prev << sh) | (w >> rs);
    } while (--t != 0);

    if (n & 4) {
        w = ((u32*)s)[-1];
        s -= 4;
        d -= 4;
        ((u32*)d)[0] = (w << sh) | (prev >> rs);
    }

    t = n & 3;
    if (t != 0) {
        s += q;
        do {
            *--d = *--s;
        } while (--t != 0);
    }
}
