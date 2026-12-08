#include "types.h"

s32 fn_801B48A8(u8 *p) {
    s32 id = (p[0] << 8) | p[1];

    id <<= 8;
    id |= p[2];
    id <<= 8;
    id |= p[3];
    if (id == 0x100) return 4;
    if (id == 0x101) return 3;
    if (id > 0x101 && id <= 0x1AF) return 1;
    if (id == 0x1B2) return 0x20;
    if (id == 0x1B3) return 0x40;
    if (id == 0x1B5) return 0x10;
    if (id == 0x1B7) return 0x80;
    if (id != 0x1B8) goto zero;
    return 8;
zero:
    return 0;
}
