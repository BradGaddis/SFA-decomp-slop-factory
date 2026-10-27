#include "types.h"

void fn_8019A1AC(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    if ((s16) M2C_FIELD(arg0, s16 *, 0x9C) == 1) {
        fn_8019A1E0((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    fn_8019A518((u32) arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
