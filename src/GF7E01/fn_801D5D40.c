#include "types.h"

typedef struct S_fn_801D5D40 {
    u32 f_000;
    u32 f_004;
    u32 f_008;
    s16 f_00C;
    s16 f_00E;
} S_fn_801D5D40;

void fn_801D5D40(u32 arg0, s32 arg1, s32 arg2, S_fn_801D5D40 *arg3) {
    s32 q;
    s32 q2;
    s32 r7;
    s32 r8;
    u32 w;
    u32 h;

    q = (arg1 + 0xF) / 16;
    r7 = q * 16;
    w = ((r7 + 0x1F) / 32) * 32;
    arg3->f_00E = w;
    h = (((((q >> 27) & 1) + r7) >> 1) + 0x1F) / 32 * 32;
    arg3->f_00C = h;
    q2 = (arg2 + 0xF) / 16;
    r8 = q2 * 16;
    arg3->f_008 = arg0;
    arg3->f_000 = arg3->f_008 + r8 * w;
    arg3->f_004 = arg3->f_000 + ((((q2 >> 27) & 1) + r8) >> 1) * h;
}
