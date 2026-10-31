#include "types.h"

s32 fn_80151A08(s32);
u32 fn_80151C8C(s32, u32);
u32 fn_80151ECC(s32, u32);

s32 fn_80152150(s32 a) {
    s32 v;
    s32 t;

    v = fn_80151A08(a);
    if (v < 0) {
        return v;
    }
    t = fn_80151C8C(a, 0);
    v = t + fn_80151ECC(a, 0);
    switch (v) {
    case 0:
        return 0;
    case 1:
        return -6;
    default:
        return -6;
    }
}
