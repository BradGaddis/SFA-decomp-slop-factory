#include "types.h"

extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, int, u32);
extern void fn_8012F190(u32, u32, u32);

s32 fn_19_A44(u8 *a, u8 *b) {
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
    u32 k;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 hi5;
    u32 base;
    u32 acc;
    u32 i;
    u32 st;
    u32 bits;
    u32 n;
    u32 nn;
    u32 x;
    s32 h;
    s32 l;
    u32 fld;
    u32 dst;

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
                        dst = *(u32 *) (b + 0x13A0) + c;
                        memcpy((u8 *) (dst - 0x6000), p + 0x13, lo);
                    }
                }
            }
        }
        p = lo + p;
        cnt--;
        p += 0x15;
    }
    off = 0;
    k = 0;
    do {
        t = *(u32 *) (a + 8);
        stride = 0x100;
        src = *(u8 **) (b + 0x139C) + off;
        if (t <= 0x100000) {
            stride = t >> 12;
        }
        v0 = (k << 5) & 0x800;
        v1 = (k >> 4) & 0x18;
        base = v0 + v1;
        fld = (k << 3) & 0x1F000;
        base = base + fld;
        v2 = (k << 5) & 0x7E0;
        st = stride >> 3;
        acc = 0;
        hi5 = (k >> 9) & 0x1F;
        base = v2 + base;
        i = 0;
        do {
            if (i & 1) {
                lo = src[7 - (i >> 1)] | (src[0xF - (i >> 1)] << 8);
            } else {
                nn = i >> 1;
                lo = src[nn] | (src[nn + 8] << 8);
            }
            bits = 0x8080;
            n = 0;
            for (nn = 0; nn < 4; nn++) {
                x = lo & bits;
                h = (s32) (x & 0xFF00);
                l = (s32) (x & 0xFF);
                bits >>= 1;
                ((u8 *) (base + (acc << 12)))[*(u32 *) (a + 0xC) + n] =
                    (2 & ((-h | h) >> 31)) | ((u32) ((-l | l) >> 31));
                n++;
                x = lo & bits;
                h = (s32) (x & 0xFF00);
                l = (s32) (x & ~0xFFFFFF00);
                bits >>= 1;
                ((u8 *) (base + (acc << 12)))[*(u32 *) (a + 0xC) + n] =
                    (2 & ((-h | h) >> 31)) | ((u32) ((-l | l) >> 31));
                n++;
            }
            fn_8012F190(v1 + (*(u32 *) (a + 0xC) +
                              (v2 + (v0 + ((hi5 + acc) << 12)))),
                        0x20, lo);
            i++;
            acc += st;
        } while (i < 8);
        off += 0x10;
        k++;
    } while (off < 0x2000);
    return 0;
}
