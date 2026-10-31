#include "types.h"

extern s32 fn_801B73DC(u8* o);
extern u32 fn_801B4FC4(s32 a, s32 b);

u32 fn_801B53A4(u8* arg0, u32* arg1, u32* arg2, s32* arg3)
{
    s32 t;

    if (fn_801B73DC(arg0) != 0) {
        return fn_801B4FC4(0, -0xFCFDF1);
    }
    *arg1 = *(s32*)(arg0 + 0x2AC) << 11;
    *arg2 = *(s32*)(arg0 + 0x2BC);
    t = *(s32*)(arg0 + 0x2A8);
    if ((u32)(t - 0x30000) == 0xFFFF) {
        *arg3 = -1;
    } else {
        *arg3 = (*(s32*)(arg0 + 0x2BC) * t) / 1800;
    }
    return 0;
}
