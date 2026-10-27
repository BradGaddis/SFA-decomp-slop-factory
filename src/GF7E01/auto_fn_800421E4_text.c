#include "types.h"

u32 fn_800421E4(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u32 temp_r3;

    temp_r3 = fn_8003E900(arg0, 0U);
    if (temp_r3 != 0) {
        fn_8004227C(temp_r3, 0U, arg1, arg2, farg0);
    }
    temp_r3 = fn_8003E900(arg0, 1U);
    if (temp_r3 != 0) {
        return fn_8004227C(temp_r3, 1U, arg1, arg2, farg0);
    }
    return temp_r3;
}
