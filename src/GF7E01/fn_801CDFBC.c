#include "types.h"

s32 fn_801CDFBC(u8 *base) {
    u8 *p = base + 0xd4;

    if (*(s32 *) (base + 0x78) == 0) {
        return -1;
    }
    if (*(s32 *) (p + 0x14) != 0) {
        return *(s32 *) (p + 0x18);
    }
    return -1;
}
