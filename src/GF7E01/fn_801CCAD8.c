#include "types.h"

u32 fn_801CCAD8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = (void *)(arg0 + (arg1 * 0x74));
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x133C);
    if (temp_r0 >= 0) {
        M2C_FIELD(temp_r3, s32 *, 0x133C) = (s32) (temp_r0 + arg2);
        return (u32) temp_r3;
    }
    return (u32) temp_r3;
}
