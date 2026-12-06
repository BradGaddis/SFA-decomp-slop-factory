#include "types.h"

typedef struct Num {
    u8 b0;      /* 0x00 */
    s16 w2;     /* 0x02 */
    u8 len;     /* 0x04 */
    u8 d[0x24]; /* 0x05 */
} Num;

void fn_801F5DB0(Num *out, Num *a, Num *b) {
    u8 buf[0x54];
    u8 *p;
    u8 *end;
    u32 carry;
    s32 n;
    s32 lo;
    s32 hi;
    s32 len;
    s32 k;
    u8 *ap;
    u8 *bp;
    u8 *q;
    u8 *base;
    u32 cnt;
    u32 ctr;
    u32 rem;

    carry = 0;
    n = a->len + b->len - 1;
    p = buf + n + 1;
    end = p;
    out->b0 = 0;
    while (n > 0) {
        lo = n - b->len;
        if (lo >= 0) {
            hi = b->len - 1;
        } else {
            lo = 0;
            hi = n - 1;
        }
        len = hi + 1;
        if (len > a->len - lo) {
            len = a->len - lo;
        }
        ap = &a->d[lo];
        bp = &b->d[hi];
        rem = (u32)len;
        ctr = rem >> 3U;
        if (ctr != 0) {
            do {
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                carry += (u32)*ap++ * (u32)*bp--;
                ctr -= 1;
            } while (ctr != 0);
            rem &= 7;
            if (rem == 0) {
                goto after;
            }
        }
        ctr = rem;
        do {
            carry += (u32)*ap++ * (u32)*bp--;
            ctr -= 1;
        } while (ctr != 0);
after:
        *--p = (u8)(carry % 10);
        carry = carry / 10;
        n--;
    }
    out->w2 = a->w2 + b->w2;
    if (carry != 0) {
        *--p = (u8)carry;
        out->w2 = out->w2 + 1;
    }
    for (k = 0; k < 0x24 && p < end; k++) {
        out->d[k] = *p++;
    }
    out->len = (u8)k;
    if (p < end && *p >= 5) {
        if (*p == 5) {
            q = p + 1;
            while (q < end) {
                if (*q != 0) {
                    goto roundup;
                }
                q++;
            }
            if ((p[-1] & 1) == 0) {
                goto done;
            }
        }
roundup:
        q = out->d + out->len - 1;
        base = out->d;
        for (;;) {
            if (*q < 9) {
                *q = (u8)(*q + 1);
                goto done;
            }
            if (q == base) {
                *q = 1;
                out->w2 = out->w2 + 1;
                goto done;
            }
            *q = 0;
            q--;
        }
    }
done:
    ;
}
