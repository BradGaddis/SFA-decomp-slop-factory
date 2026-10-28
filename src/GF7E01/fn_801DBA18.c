#include "types.h"
typedef struct { u8 pad0[0x2150]; u8 *f2150; u8 pad1[4]; s32 f2158; } Obj;
typedef struct { u32 a, b, c, d; } E;
u32 fn_801DBA18(Obj *p, u32 arg1, u32 arg2, u32 arg3) {
    s32 kind;
    u32 base;
    u8 *slot;
    u32 off;
    if (fn_801CEA44(p) != 0) return fn_801CEB3C(0U, 0xFF000191U);
    kind = p->f2158;
    base = (u32) p->f2150;
    if (kind == 8) return fn_801CEB3C((u32) p, 0xFF000602U);
    off = arg1 * 16;
    slot = (u8 *) base + off;
    *(u32 *) (slot + 4) = arg2;
    *(u32 *) (slot + 8) = arg3;
    *(s32 *) (slot + 0xC) = 0;
    *(s32 *) (slot + 0x10) = 0;
    fn_801CD30C((u32) p, (u32) kind, arg1, (u32) (base + off + 4), (u32) slot);
    return 0U;
}
