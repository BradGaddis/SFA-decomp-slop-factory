#include "types.h"

extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, int, u32);
extern void fn_8012F190(u32, u32, u32);

s32 fn_19_A44(u8 * __restrict a, u8 * __restrict b) {
    u8 *self = a;
    u8 *p;
    u8 *end;
    u32 np;
    u32 cnt;
    u32 lo;
    u32 c;
    u32 t;
    u32 stride;
    u8 *src;
    u32 off;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 hi5;
    u32 base;
    u32 acc;
    u32 i;
    u32 st;
    u32 mask;
    u32 n;
    u32 h;
    u32 l;

    if (*(u32 *) (b + 0x13F8) & 0x400) {
        return -1;
    }
    p = *(u8 **) (b + 0x1404);
    end = p + 0x10000;
    if (p[0x15] != 0) {
        return 0x4F8;
    }
    memset(b + 0x200, 0, 0x600);
    np = p[0x19];
    cnt = p[0x3B];
    p += 0x3E;
    while (cnt != 0 && p < end) {
        if (p[0] != 3) {
            break;
        }
        if (p[0x12] != 4) {
            break;
        }
        lo = p[0xD] | (p[0xE] << 8);
        if (p[2] <= np) {
            c = p[0xB] | (p[0xC] << 8);
            if (p[0xF] != 0) {
                if (c < 0x2000 && lo <= 0x2000) {
                    memcpy(*(u8 **) (b + 0x139C) + c, p + 0x13, lo);
                }
            } else {
                if ((c < 0x800 || c > 0x5FFF) && c < 0xE000 &&
                    ((c + lo) <= 0x800 || (c + lo) > 0x6000) &&
                    (c + lo) <= 0xE000 && lo <= 0x8000 && lo != 0) {
                    if (c < 0x800) {
                        memcpy(b + c, p + 0x13, lo);
                    } else {
                        c = *(u32 *) (b + 0x13A0) + c;
                        memcpy((u8 *) (c - 0x6000), p + 0x13, lo);
                    }
                }
            }
        }
        p = lo + p;
        cnt--;
        p += 0x15;
    }
    off = 0;
    do {
        u32 k;

        k = off >> 4;
        t = *(u32 *) (self + 8);
        stride = 0x100;
        src = *(u8 **) (b + 0x139C) + off;
        if (t <= 0x100000) {
            stride = t >> 12;
        }
        v0 = (k & 0x40) << 5;
        v1 = (k & 0x180) >> 4;
        base = v0 + v1;
        v2 = (k & 0x3E00) << 3;
        base = base + v2;
        v3 = (k & 0x3F) << 5;
        base = v3 + base;
        st = stride >> 3;
        acc = 0;
        hi5 = (k & 0x3E00) >> 9;
        i = 0;
        do {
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
                ((u8 *) (base + (acc << 12)))[*(u32 *) (self + 0xC) + n] =
                    (h ? 2 : 0) | (l ? 1 : 0);
            }
            fn_8012F190(v1 + (*(u32 *) (self + 0xC) +
                              (v3 + (v0 + ((hi5 + acc) << 12)))),
                        0x20, lo);
            i++;
            acc += st;
        } while (i < 8);
        off += 0x10;
    } while (off < 0x2000);
    return 0;
}
