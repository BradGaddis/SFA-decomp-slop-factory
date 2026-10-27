#include "types.h"

u32 fn_801A4B38(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_FIELD(arg0, s16 *, 0x34) = (s16) arg1;
    M2C_FIELD(arg0, s16 *, 0x36) = (s16) arg2;
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) arg3;
    return arg0;
}
