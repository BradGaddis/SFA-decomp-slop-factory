#include "types.h"

void fn_80199218(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x9C);
    if (temp_r0 != 2) {
        goto block_2;
    }
    fn_801992CC((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    return;
block_2:
    if (temp_r0 != 1) {
        goto block_4;
    }
    fn_8019967C((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    return;
block_4:
    if (temp_r0 != 0) {
        goto block_6;
    }
    fn_80199A20((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
block_6:
    return;
}
