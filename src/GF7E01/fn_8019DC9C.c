#include "types.h"

s32 fn_8019DC9C(u8 *p, s32 len, u16 *out) {
    if (len < 0x10) {
        return -1;
    }
    if (*(u16 *)p != 0x8001) {
        return -2;
    }
    *out = *(s16 *)(p + 2) + 4;
    return 0;
}
