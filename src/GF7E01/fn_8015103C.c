#include "types.h"

extern u8 lbl_802F9820[];
extern void fn_80150F60();
extern s32 fn_8014F4F4();

s32 fn_8015103C(u32 idx, u32 a, u32 b, u32 c, u32 d) {
    u8 *p = lbl_802F9820 + idx * 0x110;

    if (*(s32 *)p == 0) {
        return -3;
    }
    *(u32 *)(p + 0xD4) = d;
    *(u32 *)(p + 0xAC) = b >> 9;
    *(u32 *)(p + 0xB0) = a;
    *(u32 *)(p + 0xB4) = c;
    return fn_8014F4F4(idx, fn_80150F60);
}
