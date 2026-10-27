#include "types.h"

u32 fn_80190450(u32 arg0, u32 arg1, u32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x1600) = 0;
    if ((arg1 != 0) && (arg2 != 0)) {
        fn_801906C8(arg0, arg1, arg2);
    }
    return arg0;
}
