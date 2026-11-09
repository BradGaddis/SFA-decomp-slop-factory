#include "types.h"

s32 fn_801DE834(u8 *arg0, void *arg1) {
    s32 flag;
    s32 v;
    s32 t;

    *(s32 *)arg1 = flag = 0;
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
    {
        s16 h = *(s16 *)(*(u8 **)(arg0 + 4) + 0x88);
        *(s32 *)arg1 = (s16)(u16)(((h & 0xFF) << 8) | ((h >> 8) & 0xFF));
    }
    return 1;
}
