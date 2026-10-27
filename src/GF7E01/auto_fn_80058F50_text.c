#include "types.h"

u32 fn_8016F89C(u32);

u32 fn_80058F50(u32 arg0) {
    u32 var_r31;
    s32 var_r30;
    u32 temp_r29;
    u32 var_r3;

    var_r3 = arg0;
    temp_r29 = var_r3;
    var_r31 = temp_r29;
    var_r30 = 0;
    while (var_r30 < (s32) M2C_FIELD(temp_r29, s32 *, 0x38)) {
        var_r3 = fn_8016F89C(var_r31 + 0x40);
        var_r30 += 1;
        var_r31 += 0x50;
    }
    return var_r3;
}
