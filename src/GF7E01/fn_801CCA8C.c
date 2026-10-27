#include "types.h"

u32 fn_801CCA8C(u32 arg0, u32 arg1, u32 arg2) {
    void *temp_r4;

    temp_r4 = (void *)(arg0 + (arg1 * 0x74));
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x130C) == 0) {
        return fn_801DB198(arg0, M2C_FIELD(temp_r4, u32 *, 0x1354), 0xBU, arg2, 0U);
    }
    return 0U;
}
