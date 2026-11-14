#include "types.h"

u32 fn_801CE72C(u32, u32, u32);
extern "C" u32 fn_801DF2A4(u32, u32);
extern "C" s32 fn_801DF00C(u32, s32 *);
u32 fn_801DF278(u32);

u32 fn_801CE870(u32 arg0, s32 arg1, u8 *arg2, u8 *arg3, u32 *arg4) {
    u8 *pp;
    u8 *qq;
    s32 v;
    u32 h;
    s32 n;
    s32 m;
    u32 b0;

    *arg4 = 0;
    if (arg1 != 2) { return 0; }
    pp = arg2 - 6;
    qq = arg3 + 6;
    v = pp[0] << 24;
    v |= pp[1] << 16;
    v |= pp[2] << 8;
    v |= pp[3];
    if (v != 0x1BF) {
        pp -= 2;
        qq += 2;
        v = pp[0] << 24;
        v |= pp[1] << 16;
        v |= pp[2] << 8;
        v |= pp[3];
        if (v != 0x1BF) { return 0; }
    }
    /* add `extern f32 fn_801DF2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    h = fn_801DF2A4((u32)(pp - 0xC), (u32)(qq + 0xC));
    if (h == 0) {
        m = 0;
    } else {
        if (fn_801DF00C(h, &n) == 0) { n = 0; }
        fn_801DF278(h);
        m = n;
    }
    if (m == 0) { return 0; }
    *arg4 = fn_801CE72C(arg0, (u32)(pp - 0xC), (u32)(qq + 0xC));
    return 1;
}
