#include "types.h"

u32 fn_801CC2D8(u32 arg0) {
    s32 temp_r3;
    s32 var_r0;

    if (fn_801D946C(arg0, 6U) == 0) {
        return 0U;
    }
    temp_r3 = fn_801DB198(arg0, 3U, 6U, 0U, 0U);
    var_r0 = 0;
    if (temp_r3 != 0) {
        var_r0 = temp_r3;
    }
    return (u32) var_r0;
}
