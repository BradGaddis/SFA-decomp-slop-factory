#include "types.h"

u32 fn_801CC4C8(u32 arg0, u32 arg1) {
    u32 (*temp_r12)(u32, u32);
    u32 var_r3;

    var_r3 = fn_801D946C(arg0, 6U);
    if ((s32) var_r3 != 0) {
        var_r3 = M2C_FIELD(arg0, u32 *, 0x210C);
        temp_r12 = M2C_FIELD(var_r3, u32 (**)(u32, u32), 0x14);
        if (temp_r12 != NULL) {
            var_r3 = temp_r12(arg0, arg1);
        }
    }
    return var_r3;
}
