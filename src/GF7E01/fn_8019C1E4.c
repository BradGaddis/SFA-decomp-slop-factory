#include "types.h"

u32 fn_801A49D4(s32);                               /* extern */

u32 fn_8019C1E4(u32 arg0) {
    u32 temp_r31;
    u32 var_r3;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 3) {
        var_r3 = fn_801A49D4(M2C_FIELD(temp_r31, s32 *, 8));
        M2C_FIELD(temp_r31, s32 *, 0x8C) = 0;
        M2C_FIELD(temp_r31, s32 *, 4) = 0;
    }
    return var_r3;
}
