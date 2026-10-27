#include "types.h"

u32 fn_801D5C94(u32 arg0, u32 arg1, u32 arg2) {
    u32 var_r31;
    u32 var_r3;

    var_r31 = arg2;
    if (arg0 == 0) {
        var_r3 = 0;
        goto block_5;
    }
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000181U);
    }
    var_r3 = *M2C_FIELD(arg0, u32 **, 0x1FB8);
block_5:
    if ((s32) arg1 == 5) {
        var_r31 = 0;
    }
    if (fn_801B749C(var_r3, arg1, var_r31) != 0) {
        return fn_801CEB3C(arg0, 0xFF000F12U);
    }
    return 0U;
}
