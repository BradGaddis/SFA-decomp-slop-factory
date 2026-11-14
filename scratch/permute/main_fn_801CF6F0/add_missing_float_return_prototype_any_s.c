#include "types.h"
typedef struct { s64 offset; s32 buf; s32 len; } SeekArg;
typedef struct { s64 offset; s32 len; } SkipArg;
extern s32 fn_801CD17C(s32 arg0, s32 arg1, s32* out);
extern s32 fn_801D881C(s32 arg0, s32 arg1);
extern s32 fn_801D89A0(s32 arg0, s32 arg1, SeekArg* arg2, s32* arg3);
extern void fn_801B0C68(s32 arg0, s32 arg1, s32 arg2);
extern s32 fn_801CCEF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 (*lbl_8037EED0)(s32 arg0, SkipArg* arg1);
s32 fn_801CF6F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s64 arg4) {
    u16 s0;
    s32 info[7];
    SeekArg seek;
    SkipArg skip;
    s32 out;
    register s32 f0, f1, f2, f5;
    s32 ret;
    ret = fn_801CD17C(arg0, arg1, info);
    if (ret != 0) return ret;
    f1 = info[1]; f0 = info[0]; f2 = info[2];
    if (arg3 > f1 + info[3]) return 0;
    f5 = info[5];
    if (arg1 == 1) {
        if (arg4 >= 0) { } else {
            if (fn_801D881C(arg0, arg1) != 0) return 0;
            seek.offset = arg4; seek.buf = f0; seek.len = arg3;
            /* add `extern f32 fn_801D89A0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            /* add `extern f32 fn_801D89A0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            ret = fn_801D89A0(arg0, arg1, &seek, &out);
            if (ret) return ret;
        }
    } else if (arg1 == 2) {
        if (lbl_8037EED0 != 0) {
            skip.offset = arg4; skip.len = arg3;
            if (lbl_8037EED0(arg0 + 0x12D8, &skip) == -1) return 0;
        }
    }
    if (arg3 <= f1) { fn_801B0C68(f0, arg2, arg3); }
    else { fn_801B0C68(f0, arg2, f1); fn_801B0C68(f2, arg2 + f1, arg3 - f1); }
    ret = fn_801CCEF8(arg0, arg1, arg3, f5);
    if (ret != 0) return ret;
    return 1;
}
