#include "types.h"

u32 fn_80040D3C(s32);                               /* extern */

u32 fn_800547E8(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u32 temp_r3;

    temp_r3 = fn_80040D3C(arg0 + 0x3B0);
    M2C_FIELD(arg0, f32 *, 0x3A8) = farg0;
    M2C_FIELD(arg0, s8 *, 0x3A5) = (s8) arg2;
    M2C_FIELD(arg0, s8 *, 0x3A4) = 1;
    return temp_r3;
}
