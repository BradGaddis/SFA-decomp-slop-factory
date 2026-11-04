#include "types.h"

s32 fn_8015F430();

s32 fn_80020344(s32 arg0, s32 arg1) {
    s32 t;

    if (arg0 > arg1) {
        t = arg1;
        arg1 = arg0;
        arg0 = t;
    }
    arg1 -= arg0;
    return arg0 + (s32)(((f32)(arg1 + 1) * (f32)fn_8015F430()) / 32768.0f);
}

s32 fn_800203E4(s32 arg0) {
    s32 res;

    res = (s32)((f32)(arg0 + 1) * (f32)fn_8015F430() / 32768.0f);
    return res;
}
