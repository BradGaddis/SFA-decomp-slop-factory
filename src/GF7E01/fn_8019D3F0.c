#include "types.h"

u32 fn_8019D3F0(u32 arg0, u32 arg1, u32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x8C) = (s32) (M2C_FIELD(arg0, s32 *, 0x8C) + arg2);
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (M2C_FIELD(arg0, s32 *, 0x88) + arg2);
    return arg0;
}
