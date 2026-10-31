#include "types.h"

u32 fn_8016ADFC(u32 arg0) {
    u32 temp_r3;

    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 0U, 1U, 1U, M2C_FIELD(arg0, u32 *, 0x24) + 0x40);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 3);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x24);
    M2C_FIELD(arg0, u32 *, 0x24) = (u32) (temp_r3 + 3);
    return temp_r3;
}
