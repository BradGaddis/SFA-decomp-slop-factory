#include "types.h"

u32 fn_801D9FBC(u32 arg0, u32 arg1, u32 *arg2, u32 *arg3, u32 arg4, u32 arg5, u32 arg6) {
    *arg2 = (s32) (((M2C_FIELD(arg1, s32 *, 0x14) + ((M2C_FIELD(arg1, s32 *, 8) * 0x15114) + ((M2C_FIELD(arg1, s32 *, 0xC) * 0x59E) + ((M2C_FIELD(arg1, s32 *, 0xC) / 10) * 2) + (M2C_FIELD(arg1, s32 *, 0x10) * 0x18)) + M2C_FIELD(arg1, s32 *, 0x18))) * 0x3E8) + (M2C_FIELD(arg1, s16 *, 0x1E) * 0x1F4));
    *arg3 = arg0;
    return arg0;
}
