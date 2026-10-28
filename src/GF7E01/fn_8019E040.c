#include "types.h"

s32 fn_8019E040(u8 *p, s32 len, u8 *out1, u8 *out2)
{
    if (len < 0x14) {
        return -1;
    }
    if (*(u16 *)p != 0x8000) {
        return -2;
    }
    if (*(s16 *)(p + 2) < 0x10) {
        return -1;
    }
    *out1 = p[0x12];
    *out2 = p[0x13];
    return 0;
}
