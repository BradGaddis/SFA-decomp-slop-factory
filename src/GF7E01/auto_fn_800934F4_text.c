#include "types.h"

void fn_800134B4(u32, u32, u32);
void fn_8001475C(u32, u32);

u32 fn_800934F4(u32 arg0, u32 arg1, u32 arg2) {
    u8 *p;
    s32 i;
    s8 c;
    u8 *base;

    base = (u8 *) arg0;
    if (base == 0) {
        return -1U;
    }
    p = base;
    for (i = 0; i < *(s16 *) (base + 4); i++) {
        c = base[i + 0x24];
        if (c >= 0) {
            fn_800134B4((u32) p + 0x708, (u32) p + 0xDC8,
                        (u32) base + (c * 0x30) + 0x708);
        } else {
            fn_8001475C((u32) p + 0x708, (u32) p + 0xDC8);
        }
        p += 0x30;
    }
    return 0U;
}
