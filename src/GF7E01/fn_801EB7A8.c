#include "types.h"

void fn_801EB7A8(u8 *dst, u8 val, u32 n) {
    u8 *p = dst - 1;
    u32 v = val;
    u32 a;
    u32 *q;

    if (n >= 0x20) {
        a = ~(u32) p & 3;
        if (a != 0) {
            n -= a;
            do {
                *++p = v;
            } while (--a != 0);
        }
        if (v != 0) {
            v |= (v << 24) | (v << 16) | (v << 8);
        }
        q = (u32 *) (p - 3);
        a = n >> 5;
        if (a != 0) {
            do {
                q[1] = v;
                q[2] = v;
                q[3] = v;
                q[4] = v;
                q[5] = v;
                q[6] = v;
                q[7] = v;
                q += 8;
                q[0] = v;
            } while (--a != 0);
        }
        a = (n >> 2) & 7;
        if (a != 0) {
            do {
                q += 1;
                q[0] = v;
            } while (--a != 0);
        }
        p = (u8 *) q + 3;
        n &= 3;
    }
    if (n != 0) {
        do {
            *++p = v;
        } while (--n != 0);
    }
}
