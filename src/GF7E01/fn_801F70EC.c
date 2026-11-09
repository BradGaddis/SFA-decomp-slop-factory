#include "types.h"

void fn_801F70EC(u8* dst, u8* src, u32 n) {
    u32* dp;
    u8* d;
    u8* s;
    u32 t;
    u32 q;
    u32 sh;
    u32 rs;
    u32 w;
    u32 prev;

    s = src - 1;
    d = dst - 1;

    t = (-(u32)dst) & 3;
    if (t != 0) {
        n -= t;
        do {
            *++d = *++s;
        } while (--t != 0);
    }

    dp = (u32*)(d - 3);
    q = ((u32)s + 1) & 3;
    t = n >> 3;
    s -= q;
    sh = q * 8;
    prev = *(u32*)++s;
    rs = 32 - sh;

    do {
        w = ((u32*)s)[1];
        dp[1] = (prev << sh) | (w >> rs);
        prev = ((u32*)s)[2];
        s += 8;
        dp += 2;
        dp[0] = (w << sh) | (prev >> rs);
    } while (--t != 0);

    if (n & 4) {
        w = ((u32*)s)[1];
        s += 4;
        dp[1] = (prev << sh) | (w >> rs);
        dp += 1;
    }

    t = n & 3;
    if (t != 0) {
        d = (u8*)(dp + 1) - 1;
        s = s + 3 - (4 - q);
        do {
            *++d = *++s;
        } while (--t != 0);
    }
}
