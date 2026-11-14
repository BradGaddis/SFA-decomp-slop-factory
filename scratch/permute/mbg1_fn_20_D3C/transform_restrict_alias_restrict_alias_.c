#include "types.h"

extern s32 memcmp(void *, void *, u32);
extern void *memcpy(void *, void *, u32);

s32 fn_20_D3C(u8 * __restrict arg0, u8 * __restrict p) {
    u8 *self = arg0;
    u32 cnt;
    u32 off;
    u32 n;
    u32 i;
    u32 lim;
    u8 *end;
    u8 *rec;
    u8 *q;
    u32 s2;
    u8 *base;

    if (*(u32 *) (p + 0x13F8) & 0x400) {
        return -1;
    }
    if (p[0x1388] != 0) {
        return -1;
    }
    for (n = 0, off = 0; n < (u32) p[0x136A]; n++, off += 0x10000) {
        rec = (u8 *) (*(u32 *) (p + 0x1404) + off);
        if (memcmp(rec + 0xF, p + 0x136E, 0xA) == 0) {
            goto found;
        }
    }
    return -1;
found:
    cnt = p[0xE];
    end = rec + 0x10000;
    q = rec + 0x3E;
    while (cnt != 0 && q < end) {
        if (q[0] != 3 || q[0x12] != 4) {
            return -1;
        }
        cnt--;
        q = q + (u32) (q[0xD] | (q[0xE] << 8));
        q = q + 0x15;
    }
    s2 = p[0x1383] | (p[0x1384] << 8);
    base = (u8 *) (p[0x1386] | (p[0x1387] << 8));
    lim = s2 + (u32) q;
    if ((u32) (lim + 0x15) >= (u32) end) {
        return -1;
    }
    q[0] = 3;
    q[1] = p[0xE];
    memcpy(q + 2, p + 0x1378, 0xE);
    q[0x12] = 4;
    q += 0x13;
    for (i = 0; i < s2; i++) {
        *q++ = base[*(u32 *) (p + 0x1280 + ((((u32) (base + i)) >> 13) << 2)) + i];
    }
    *(u8 *) (rec + 0x3B) = p[0xE] + 1;
    p[0x12BD] = 1;
    return 0;
}
