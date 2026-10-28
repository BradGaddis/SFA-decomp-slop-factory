#include "types.h"

extern void *__GXData;
u32 fn_80159F1C(u32, u32, u32);

u32 fn_8015A098(u32 arg0, u32 arg1) {
    u32 t;

    t = M2C_FIELD(__GXData, u32 (**)(void), 0x4C8)();
    return fn_80159F1C(arg0, t, arg1);
}
