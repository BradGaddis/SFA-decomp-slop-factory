#include "types.h"

extern "C" {
extern s32 fn_800D3944(void *arg0, u32 arg1, u32 arg2, u32 arg3, s32 *arg4);

s32 fn_800D13CC(void *arg0, u32 arg1, u32 arg2, u32 arg3, s32 *arg4) {
    u32 *p;
    u8 ok;
    u32 *q;
    s32 *pp;
    s32 sp8;
    u8 ok2;

    p = *(u32 * volatile *)arg0;
    ok = 0;
    if ((p != 0) && (*p == *(u32 *)((u8 *)arg0 + 4))) {
        ok = 1;
    }
    if (!ok) {
        return -1;
    }
    q = *(u32 **)arg0;
    pp = &sp8;
    sp8 = *arg4;
    ok2 = 0;
    if ((q != 0) && (*q == *(u32 *)((u8 *)arg0 + 4))) {
        ok2 = 1;
    }
    q = ok2 ? q : 0;
    return fn_800D3944(q, arg1, arg2, arg3, pp);
}
}
