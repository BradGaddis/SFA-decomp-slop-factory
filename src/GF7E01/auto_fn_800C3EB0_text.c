#include "types.h"

u32 fn_800C3EB0(u32 arg0, u32 arg1, u32 arg2) {
    M2C_FIELD(arg0, u32 *, 0x3C) = arg1;
    M2C_FIELD(arg0, u32 *, 0x40) = arg2;
    fn_8018CF2C(arg1, arg2, arg0 + 0x44);
    return 0U;
}
