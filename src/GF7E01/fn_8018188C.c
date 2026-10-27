#include "types.h"

u32 fn_8018188C(u32 arg0, u32 arg1, u32 arg2) {
    M2C_FIELD(arg0, u32 *, 0) = arg1;
    M2C_FIELD(arg0, u32 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg1 + arg2);
    M2C_FIELD(arg0, u32 *, 4) = arg2;
    return arg0;
}
