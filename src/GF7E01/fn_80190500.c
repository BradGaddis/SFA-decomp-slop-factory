#include "types.h"

u32 fn_80190764(u32);

s32 fn_80190500(u32 arg0) {
    u32 *p = (u32 *) fn_80190764(arg0);

    if (p == 0) {
        return -1;
    }
    return p[9];
}
