#include "types.h"

extern u32 fn_801ECFFC(u32 arg0, u32 arg1, u32 *arg2, u32 arg3, u32 arg4);

u32 TRKTargetReadInstruction(u32 arg0, u32 arg1) {
    u32 sp8 = 4U;
    u32 ret = fn_801ECFFC(arg0, arg1, &sp8, 0U, 1U);

    if ((s32) ret == 0 && sp8 != 4U) {
        ret = 0x700;
    }
    return ret;
}
