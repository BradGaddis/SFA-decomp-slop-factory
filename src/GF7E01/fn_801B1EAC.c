#include "types.h"

u32 fn_801B1EAC(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r3;

    temp_r3 = fn_801B23D0(arg0);
    if (temp_r3 == 0) {
        M2C_FIELD(arg0, u32 *, 0xE4) = arg1;
        M2C_FIELD(arg0, u32 *, 0xE8) = arg2;
    }
    return (u32) temp_r3;
}
