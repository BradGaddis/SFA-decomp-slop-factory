#include "types.h"

u32 fn_801D65C0(u32 arg0, u32 arg1) {
    s32 i;
    u32 base;
    u8 *p;

    base = *(u32 *)(arg0 + 0x1FB8) + 0x180;
    p = (u8 *)arg0 + 0x16A8;
    i = 0;
    while (i < 16) {
        if ((u32)(p + 8) == arg1) {
            return base + i * 0xE0;
        }
        i++;
        p += 0x88;
    }
    return 0;
}
