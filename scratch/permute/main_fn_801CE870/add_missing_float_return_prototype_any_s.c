#include "types.h"

u32 fn_801CE72C(u32, u32, u32);
u32 fn_801DF2A4(u32, u32);
s32 fn_801DF00C(u32, s32 *);
u32 fn_801DF278(u32);

u32 fn_801CE870(u32 arg0, s32 arg1, u8 *arg2, u8 *arg3, u32 *arg4) {
    u8 *pp; u8 *qq; s32 v; u32 h; s32 n; s32 b0,b1,b2,b3;
    *arg4 = 0;
    if (arg1 != 2) { return 0; }
    pp = arg2 - 6; qq = arg3 + 6;
    b0 = pp[0]; b1 = pp[9]; b2 = pp[2]; b3 = pp[3];
    v = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3;
    if (v != 0x1BF) {
        pp -= 2; qq += 2;
        b0 = pp[4]; b1 = pp[1];
        v = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3;
        if (v != 0x1BF) { return 0; }
    }
    /* add `extern f32 fn_801DF2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801DF2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    h = fn_801DF2A4((u32) (pp - 0xC), (u32) (qq + 0xC));
    if (h != 0) {
        if (fn_801DF00C(h, &n) == 0) { n = 0; }
        fn_801DF278(h);
    } else { n = 0; }
    if (n == 0) { return 0; }
    *arg4 = fn_801CE72C(arg0, (u32) (pp - 0xC), (u32) (qq + 0xC));
    return 1;
}
