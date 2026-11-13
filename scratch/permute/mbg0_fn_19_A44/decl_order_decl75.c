#include "types.h"

extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, int, u32);
extern void fn_8012F190(u32, u32, u32);

s32 fn_19_A44(u8 *a, u8 *b) {
    u8 *p;
    u8 *ptr;
    u8 *end;
    u32 np;
    u32 cnt;
    u32 lo;
    u32 c;
    u32 sum;
    u32 off;
    u32 k;
    u32 t;
    u32 stride;
    u8 *src;
    u32 bit11;
    u32 hi5;
    u32 base;
    u32 acc;
    u32 i;
    u32 st;
    u32 bits;
    u32 n;
    u32 n2;
    u32 cnt2;
    u32 fld;
    u32 x;
    u32 l;
    u32 dst;
    u32 h;

    if (*(u32 *) (b + 0x13F8) & 0x400) {
        return -1;
    }
    p = *(u8 **) (b + 0x1404);
    if (p[0x15] != 0) {
        return 0x4F8;
    }
    memset(b + 0x200, 0, 0x600);
    np = p[0x19];
    cnt = p[0x3B];
    ptr = p + 0x3E;
    end = p + 0x10000;
    while (cnt != 0 && ptr < end) {
        if (ptr[0] != 3) {
            break;
        }
        if (ptr[0x12] != 4) {
            break;
        }
        lo = ptr[0xD] | (ptr[0xE] << 8);
        if (ptr[2] <= np) {
            c = ptr[0xB] | (ptr[0xC] << 8);
            if (ptr[0xF] != 0) {
                if (c < 0x2000 && lo <= 0x2000) {
                    memcpy(*(u8 **) (b + 0x139C) + c, ptr + 0x13, lo);
                }
            } else {
                if ((c < 0x800 || c > 0x5FFF) && c < 0xE000 &&
                    ((c + lo) <= 0x800 || (c + lo) > 0x6000) &&
                    (c + lo) <= 0xE000 && lo <= 0x8000 && lo != 0) {
                    if (c < 0x800) {
                        memcpy(b + c, ptr + 0x13, lo);
                    } else {
                        memcpy((u8 *) ((c + *(u32 *) (b + 0x13A0)) - 0x6000), ptr + 0x13, lo);
                    }
                }
            }
        }
        ptr += lo;
        cnt--;
        ptr += 0x15;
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
        bit11 = (k << 5) & 0x800;
        hi5 = (k >> 9) & 0x1F;
        base = ((k << 5) & 0x7E0) + (bit11 + (((k >> 4) & 0x18) + ((k << 3) & 0x1F000)));
        i = 0;
        acc = 0;
        st = stride >> 3;
        do {
            if (i & 1) {
                lo = src[7 - (i >> 1)] | (src[0xF - (i >> 1)] << 8);
            } else {
                x = i >> 1;
                lo = src[x] | (src[x + 8] << 8);
            }
            bits = 0x8080;
            n = 0;
            cnt2 = 4;
            do {
                x = lo & bits;
                h = x & 0xFF00;
                l = x & 0xFF;
                bits >>= 1;
                dst = base + (acc << 12) + (*(u32 *) (a + 0xC) + n);
                *(u8 *) dst = (2 & ((s32) (-h | h) >> 31)) | ((u32) (-l | l) >> 31);
                n++;
                x = lo & bits;
                h = x & 0xFF00;
                l = x & 0xFF;
                bits >>= 1;
                dst = base + (acc << 12) + (*(u32 *) (a + 0xC) + n);
                *(u8 *) dst = (2 & ((s32) (-h | h) >> 31)) | ((u32) (-l | l) >> 31);
                n++;
            } while (--cnt2 != 0);
            fld = *(u32 *) (a + 0xC);
            fn_8012F190(((k >> 4) & 0x18) + (fld + (((k << 5) & 0x7E0) + (bit11 + ((hi5 + acc) << 12)))), 0x20, lo);
            i++;
            acc += st;
        } while (i < 8);
        off += 0x10;
        k++;
    } while (off < 0x2000);
    return 0;
}
