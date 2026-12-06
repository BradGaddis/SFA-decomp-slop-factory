#include "types.h"

void fn_801E87E4(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 i;
    s32 v;
    s32 j;
    s32 num;
    s32 base;
    s32 top;
    s32 denom;
    u8 *p;

    i = 0;
    v = 0;
    p = arg0;
loop_2:
    if (i < 0x10) {
        *p = v;
        v += 1;
        i += 2;
        p[1] = v;
        v += 2;
        p += 2;
        goto loop_2;
    }
    while (i < 0xB0) {
        arg0[i] = v;
        arg0[i + 1] = v;
        i += 2;
        v += 1;
    }
    while (i < 0xC0) {
        arg0[i] = v;
        i += 1;
        v += 1;
    }
    while (i < 0x100) {
        arg0[i] = (v < 0xFF) ? v : 0xFF;
        i += 1;
        v += 2;
    }

    i = 0x80;
    v = 0x80;
    while (i > 0x68) {
        arg1[i] = v;
        arg2[i] = v;
        arg1[i - 1] = v;
        arg2[i - 1] = v;
        arg1[i - 2] = v;
        arg2[i - 2] = v;
        i -= 3;
        v -= 1;
    }

    j = i;
    num = j * v;
    while (j >= 0) {
        s32 q = num / i;
        arg1[j] = q;
        arg2[j] = q;
        num -= v;
        j -= 1;
    }

    i = 0x80;
    v = 0x80;
    while (i < 0x98) {
        arg1[i] = v;
        arg2[i] = v;
        arg1[i + 1] = v;
        arg2[i + 1] = v;
        arg1[i + 2] = v;
        arg2[i + 2] = v;
        i += 3;
        v += 1;
    }

    base = i;
    top = 0xFF - v;
    denom = 0xFF - i;
    for (; i <= 0xFF; i++) {
        s32 val = v + (top * (i - base)) / denom;
        arg1[i] = val;
        arg2[i] = val;
    }
}
