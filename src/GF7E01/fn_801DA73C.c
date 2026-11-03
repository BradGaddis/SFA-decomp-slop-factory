#include "types.h"

extern s32 fn_801DF5FC(u32 a, s32 b, u32 c);

u32 fn_801DA73C(u8* arg0, s32* arg1, s32* arg2)
{
    s32* p = (s32*)(arg0 + 0xE40);
    s32 t;

    *arg1 = *(s32*)(arg0 + 0xFB4);
    *arg2 = *(s32*)(arg0 + 0xFB8);
    t = *arg2;
    if (t == 1) {
        return 0;
    }
    if (t == *(s32*)(arg0 + 0xE70)) {
        *arg1 += *(s32*)(arg0 + 0xE6C);
    } else if (p[0] != 0) {
        *arg1 += fn_801DF5FC((u32)p[9], t, (u32)p[10]);
    }
    return 0;
}
