#include "types.h"

u32 fn_801B72C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 *p;

    p = (u32 *) (arg0 + (arg1 * 0xC) + 0x1338);
    p[0] = arg2;
    p[1] = arg3;
    p[2] = arg4;
    return arg0;
}
