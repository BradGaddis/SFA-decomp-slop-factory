#include "types.h"

u32 fn_801CC6B4(u32 arg0, u32 arg1, u32 arg2) {
    u32 var_r3;
    void *temp_r6;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF0001A1U);
    }
    var_r3 = fn_801D946C(arg0, 6U);
    if ((s32) var_r3 != 0) {
        temp_r6 = M2C_FIELD(arg0, void **, 0x210C);
        var_r3 = M2C_FIELD(temp_r6, u32 (**)(u32, u32, u32, void *), 4)(arg0, arg1, arg2, temp_r6);
    }
    return var_r3;
}
