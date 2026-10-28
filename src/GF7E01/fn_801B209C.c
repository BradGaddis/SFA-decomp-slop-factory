#include "types.h"
typedef struct { s32 v[8]; } V8;
typedef struct { u8 pad0[0x48]; V8 f48; } Obj;
s32 fn_801B23D0(u32);
u32 fn_801B24B4(u32, u32);

u32 fn_801B209C(u32 arg0, V8 *out, u32 arg2) {
    u8 *p;
    if (fn_801B23D0(arg0) != 0) return fn_801B24B4(0U, 0xFF020202U);
    p = (u8 *) arg0 + (arg2 << 5);
    *out = *(V8 *) (p + 0x48);
    return 0U;
}
