#include "types.h"

u32 fn_80198DC0(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8019C22C(M2C_FIELD(arg0, u32 *, 4));
    M2C_FIELD(arg0, s8 *, 1) = 0;
    return temp_r3;
}
