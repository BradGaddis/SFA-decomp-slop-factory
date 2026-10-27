#include "types.h"

void fn_8019AD24(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x9C);
    if (temp_r0 == 2) {
        fn_8019AD68((u32) arg0);
        return;
    }
    if (temp_r0 == 1) {
        fn_8019B12C((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    fn_8019B464((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
