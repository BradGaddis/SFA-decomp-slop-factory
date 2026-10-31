#include "types.h"

extern s32 fn_801CEA44(u8* o);
extern u32 fn_801CEB3C(s32 a, s32 b);

u32 fn_801D93E0(u8* arg0, s32 arg1, u32* arg2)
{
    u32* p;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFEE9);
    }
    p = ((u32**)((u32*)arg0 + 0x7CC))[arg1 * 0x11];
    if (p == NULL) {
        *arg2 = 0;
    } else {
        *arg2 = *p;
    }
    return 0;
}
