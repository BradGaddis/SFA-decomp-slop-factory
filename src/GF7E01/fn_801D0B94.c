#include "types.h"

s32 fn_801CEA44(u32);
s32 fn_801CEB3C(s32, s32);

s32 fn_801D0B94(u32 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 *p;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0, 0xFF000171);
    }
    if (arg1 < 0xBC || arg1 > 0xFF) {
        return 0;
    }
    p = *(u8 **)(arg0 + 0x1F74);
    *(u32 *)(p + 0x150) = arg3;
    *(u32 *)(p + 0x154) = arg4;
    *(u32 *)(p + arg1 * 4 - 0x2B0) = arg2;
    return 0;
}
