#include "types.h"

s32 fn_801A2184(u8 *p, s32 len, u32 *out) {
    if (len < 2) {
        return 0;
    }
    if (*(u16 *)p != 0x8001) {
        return 0;
    }
    *out = len;
    return 1;
}
