#include "types.h"


s32 fn_800D8DAC(u8 *arg0) {
    u8 *a;
    u8 *b;
    u8 z;

    if (*(s16 *)(arg0 + 0x22) >= 0) {
        return 0;
    }
    a = *(u8 **)(arg0 + 0x10);
    b = *(u8 **)(a + 0x64);
    z = *(s32 *)(b + 0x2C) == 0;
    z = z & 0xFF;
    if (z) {
        return *(u16 *)(a + 0xEC);
    }
    return *(u16 *)(a + 0xEC) + *(s32 *)(b + 0x38);
}
