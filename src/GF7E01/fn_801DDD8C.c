#include "types.h"

s32 fn_801DDD8C(u8 *arg0, u32 arg1, s32 *arg2) {
    s32 flag;
    s32 v;
    s32 t;
    u8 *p;
    u8 *base;
    u8 *s;
    u8 c;
    u32 k;
    s32 i;
    u32 x;

    *arg2 = flag = 0;
    base = *(u8 **)(arg0 + 4);
    if (*(s32 *)arg0 < 2) {
        if (*(s32 *)arg0 < -1) {
            goto L590;
        }
        goto L594;
    } else {
L590:
        flag = 1;
    }
L594:;
    if (flag == 0) {
        v = 0;
    } else {
        t = *(s32 *)(arg0 + 0xC);
        v = 0;
        if ((t == 0x6B) || (t >= 0x6E)) {
            v = 1;
        }
        if (v == 0) {
            v = 0;
        } else {
            v = 1;
        }
    }
    if (v == 0) {
        p = 0;
    } else {
        p = 0;
        for (i = 0; i < 13; i++) {
            s = base + i * 0x80 + 0x180;
            if (s[0x18] == (u8)arg1) {
                p = s;
                break;
            }
            s = base + i * 0x80 + 0x1C0;
            if (s[0x18] == (u8)arg1) {
                p = s;
                break;
            }
        }
    }
    if (p == 0) {
        return 0;
    }
    c = (u8)arg1;
    if (c >= 0xC0 && c <= 0xDF) {
        k = 0xC0;
    } else if (c >= 0xE0 && c <= 0xEF) {
        k = 0xE0;
    } else if (c == 0xBD || c == 0xBF) {
        k = 0xBD;
    } else {
        k = 0;
    }
    if (k != 0xC0) {
        return 0;
    }
    x = *(u32 *)(p + 0x1C);
    *arg2 = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
    return 1;
}
