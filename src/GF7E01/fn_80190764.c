#include "types.h"

u32 fn_80190764(u32 arg0, u32 arg1) {
    u32 p;
    s32 i;

    p = arg0;
    for (i = 0; i < (s32) M2C_FIELD(arg0, s32 *, 0x1600); i++) {
        if (fn_801FA700(p, arg1) == 0) {
            return arg0 + (i * 0x28);
        }
        p += 0x28;
    }
    return 0U;
}
