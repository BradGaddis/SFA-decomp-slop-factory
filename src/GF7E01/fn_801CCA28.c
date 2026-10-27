#include "types.h"

u32 fn_801CCA28(u32 arg0, u32 arg1, u32 arg2) {
    u32 var_r4;
    void *temp_r6;

    var_r4 = 0;
    temp_r6 = (void *)(arg0 + (arg1 * 0x74));
    if ((s32) M2C_FIELD(temp_r6, s32 *, 0x130C) == 0) {
        var_r4 = fn_801DB198(arg0, M2C_FIELD(temp_r6, u32 *, 0x1354), 0xCU, arg2, 0U);
    }
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    return var_r4;
}
