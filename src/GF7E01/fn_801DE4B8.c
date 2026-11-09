#include "types.h"

s32 fn_801DE4B8(u8 *arg0, s32 *arg1) {
    s32 flag;
    s32 v;
    s32 t;
    u32 x;

    *arg1 = flag = 0;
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
        return 0;
    }
    if (*(s32 *)(arg0 + 0xC) < 0x6E) {
        return 0;
    }
    x = *(u32 *)(*(u8 **)(arg0 + 4) + 0xB4);
    *arg1 = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
    return 1;
}
