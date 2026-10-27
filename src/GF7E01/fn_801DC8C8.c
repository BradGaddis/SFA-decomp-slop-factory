#include "types.h"

u32 fn_801DC8C8(u32 arg0, u32 arg1) {
    if ((s32) arg1 > 0) {
        M2C_FIELD(arg0, u32 *, 0x10) = arg1;
        return arg0;
    }
    return arg0;
}
