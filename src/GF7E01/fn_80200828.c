#include "types.h"

u32 fn_80200828(u8 *data, s32 n, s32 mode) {
    volatile u32 *gx = (volatile u32 *)0xCC006800;
    u32 w;
    s32 i;

    if (mode != 0) {
        w = 0;
        for (i = 0; i < n; i++) {
            w |= (u32)data[i] << ((3 - i) * 8);
        }
        gx[0xE] = w;
    }
    gx[0xD] = (u32)(((n - 1) << 4) | (mode * 4 + 1));
    while (gx[0xD] & 1) {
    }
    if (mode == 0) {
        w = gx[0xE];
        for (i = 0; i < n; i++) {
            data[i] = (u8)(w >> ((3 - i) * 8));
        }
    }
    return 1;
}
