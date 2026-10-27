#include "types.h"

u32 fn_801A1654(u32 arg0, u32 arg1) {
    if ((s32) arg1 >= 0) {
        M2C_FIELD(arg0, u32 *, 0x30) = arg1;
        return arg0;
    }
    M2C_FIELD(arg0, u32 *, 0x30) = (u32) M2C_FIELD(arg0, u32 *, 0x14);
    return arg0;
}
