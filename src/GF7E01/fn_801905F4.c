#include "types.h"

u32 fn_80190764(s32, s32);
void fn_8019094C(u32, u32, u32, u32);
s32 fn_801FBB0C(s32);

s32 fn_801905F4(u32 arg0, u32 arg1, u32 arg2)
{
    u32 r;
    u8 *dst;
    s8 *src;

    r = fn_80190764((s32) arg0, (s32) arg1);
    if (r == 0) {
        return 0;
    }
    if ((s32) arg2 == -1) {
        src = *(s8 **) (r + 0x20);
        dst = (u8 *) (arg0 + 0x1400);
        while (*src != 0x3D) {
            src++;
        }
        src++;
        while ((*src != 0xD) && (*src != 0xA)) {
            *dst++ = *src++;
        }
        *dst = 0;
    } else {
        fn_8019094C(arg0, *(u32 *) (r + 0x20), arg2 + 2, arg0 + 0x1400);
    }
    if ((u8 *) (arg0 + 0x1400) == 0) {
        return 0;
    }
    return fn_801FBB0C((s32) (arg0 + 0x1400));
}
