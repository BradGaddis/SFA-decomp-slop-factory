#include "types.h"

u32 fn_801EEF9C(u32, s32);

u32 CircleBufferInitialize(u32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;

    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg0, s32 *, 8);
    temp_r4 = M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 4) = temp_r4;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = M2C_FIELD(arg0, s32 *, 0xC);
    return fn_801EEF9C(arg0 + 0x18, temp_r4);
}
