#include "types.h"

s32 fn_800EB9AC(u32, u32, u32, u32, s32 *);          /* extern */

s32 fn_800D3944(void *arg0, u32 arg1, u32 arg2, u32 arg3, s32 *arg4) {
    s32 sp8;

    if ((u32) M2C_FIELD(arg0, u32 *, 0x1A4) == 0U) {
        return -1;
    }
    sp8 = *arg4;
    return fn_800EB9AC(M2C_FIELD(arg0, u32 *, 0x1A4), arg1, arg2, arg3, &sp8);
}
