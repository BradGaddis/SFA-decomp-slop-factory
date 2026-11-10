#include "types.h"

typedef struct S0 { s32 f_000; u8 * f_004; u8 pad_008[0x4]; s32 f_00C; } S0;

s32 fn_801DEF1C(S0 *arg0, u32 arg1, s32 *arg2) {
    s32 flag;
    s32 ok;
    s32 x;
    s32 y;
    u8 *p;
    u8 *res;
    u8 *cand;
    s32 i;
    u8 a;

    flag = 0;
    *arg2 = 0;
    x = arg0->f_000;
    p = arg0->f_004;
    if (x < 2) {
        if (x < -1) flag = 1;
    } else {
        flag = 1;
    }
    if (flag == 0) {
        ok = 0;
    } else {
        y = arg0->f_00C;
        ok = 0;
        if ((y == 0x6B) || (y >= 0x6E)) ok = 1;
        if (ok == 0) { ok = 0; } else { ok = 1; }
    }
    if (ok == 0) return 0;
    res = 0;
    a = (u8) arg1;
    for (i = 0; i < 13; i++) {
        cand = p + 0x180;
        if (p[0x198] == a) { res = cand; break; }
        cand = p + 0x1C0;
        if (p[0x1D8] == a) { res = cand; break; }
        p += 0x80;
    }

    if (res != 0) *arg2 = 1;
    else *arg2 = 0;
    return 1;
}
