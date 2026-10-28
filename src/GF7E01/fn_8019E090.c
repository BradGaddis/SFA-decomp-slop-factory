#include "types.h"

s32 fn_8019E090(u8 *p, s32 len, u16 *out) {
    if (len < 0x12) {
        return -1;
    }
    if (*(u16 *)p != 0x8000) {
        return -2;
    }
    if (*(s16 *)(p + 2) < 0x0E) {
        return -1;
    }
    *out = *(u16 *)(p + 0x10);
    return 0;
}
