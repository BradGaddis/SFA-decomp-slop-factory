#include "types.h"

s32 fn_801CCA8C(u8* obj, u32 a, u32* out);
s32 fn_801D9AB4(u8* obj, u32 a);

s32 fn_801DBB0C(u8* obj, u32* out) {
    s32 r;
    u32 st = *(u32*) (obj + 0x48);

    if ((u32) (st - 3) > 1) {
        *out = 0;
        return 0;
    }
    r = fn_801CCA8C(obj, *(u32*) (obj + 0x20D0), out);
    if (r != 0) {
        return r;
    }
    if (fn_801D9AB4(obj, *out) == 0) {
        *out = 0;
        return 0;
    }
    return 0;
}
