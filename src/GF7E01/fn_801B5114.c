#include "types.h"

s32 fn_801B73DC(s32);
s32 fn_801B4FC4(s32, s32);
s32 fn_801B5A58(s32);
s32 fn_801B575C(s32, s32, s32);

s32 fn_801B5114(u32 arg0, u32 arg1) {
    s32 err;
    s32 r;

    if (fn_801B73DC(arg0) != 0) return fn_801B4FC4(0, 0xFF03020A);
    err = 0xFF030305;
    do {
        r = fn_801B5A58(arg1);
        if (r == 0) break;
        if (r & 0xCC) { err = 0; break; }
    } while (fn_801B575C(arg1, 1, 4) == 4);
    return fn_801B4FC4(arg0, err);
}
