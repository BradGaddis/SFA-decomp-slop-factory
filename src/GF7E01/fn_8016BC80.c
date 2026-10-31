#include "types.h"

u32 fn_8016BC80(u32 arg0) {
    u32 temp_r3;

    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0) * 4)), s32 *, 0x94) = 0x3C;
    fn_80182218(M2C_FIELD(arg0, u32 *, 0), 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) + 4, 0U, M2C_FIELD(arg0, u32 *, 0x24) + 0x40);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x24);
    M2C_FIELD(arg0, u32 *, 0x24) = (u32) (temp_r3 + 3);
    return temp_r3;
}
