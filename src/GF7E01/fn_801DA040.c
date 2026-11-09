#include "types.h"

u32 fn_801DA040(u32 arg0, u32 arg1, u32 *arg2, u32 *arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 t;

    t = M2C_FIELD(arg1, s32 *, 0x8) * 0x0CDFE600;
    t += M2C_FIELD(arg1, s32 *, 0x10) * 0xEA60;
    t += (M2C_FIELD(arg1, s32 *, 0x14) + M2C_FIELD(arg1, s32 *, 0x18)) * 0x3E8;
    t += M2C_FIELD(arg1, s16 *, 0x1E) * 0x1F4;
    t += M2C_FIELD(arg1, s32 *, 0xC) * 0x36EE80;

    *arg2 = t;
    *arg3 = 0xEA60U;
    *arg3 = arg0;
    return arg0;
}
