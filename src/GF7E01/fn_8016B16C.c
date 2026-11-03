#include "types.h"

u32 fn_8016B16C(u32 arg0) {
    fn_80187990(M2C_FIELD(arg0, s32 *, 0x90) + 0xD0, M2C_FIELD(arg0, s32 *, 0x20) + 0x1E, 0U);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1E);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 3);
    return fn_80182218(M2C_FIELD(arg0, u32 *, 0), 0U, 0U, 0U, 0x7DU);
}
