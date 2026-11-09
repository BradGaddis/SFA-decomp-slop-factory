#include "types.h"
s32 fn_801DE8D0(void *arg0, s32 *arg1) {
    s32 x = *(s32 *)arg0;
    s32 y;
    s32 v;
    s32 w;
    *arg1 = -1;
    if (x < 2) {
        if (x >= -1) { v = 0; goto done1; }
        goto block4;
    } else {
block4:
        v = 1;
    }
done1:
    if (v == 0) {
        w = 0;
    } else {
        y = *(s32 *)((u8 *)arg0 + 0xc);
        w = 0;
        if ((y == 0x6b) || (y >= 0x6e)) {
            w = 1;
        }
        if (w == 0) {
            w = 0;
        } else {
            w = 1;
        }
    }
    if (w == 0) {
        return 0;
    }
    *arg1 = ((u8 *)*(void **)((u8 *)arg0 + 4))[0x84];
    return 1;
}
