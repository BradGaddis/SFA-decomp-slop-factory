#include "types.h"

extern u32 fn_801778D0(u8 *);

u32 fn_801EF160(u8 *arg0, void (*arg1)(u8 *, s32)) {
    u32 i;
    u32 n;
    s32 stride;
    u8 *p;
    u32 ret;

    ret = (u32)arg0;
    if (arg0 != NULL) {
        if (arg1 != NULL) {
            stride = ((s32 *)arg0)[-4];
            i = 0;
            n = ((u32 *)arg0)[-3];
            p = arg0 + stride * n;
            while (i < n) {
                p -= stride;
                arg1(p, -1);
                i++;
            }
        }
        ret = fn_801778D0(arg0 - 0x10);
    }
    return ret;
}
