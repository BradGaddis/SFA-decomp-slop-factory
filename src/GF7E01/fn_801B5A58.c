#include "types.h"

typedef struct Buf8 {
    u32 a;
    s32 b;
} Buf8;

typedef struct Vtbl {
    u8 _00[0x18];
    s32 (*f18)(void *, s32, u32, Buf8 *);
    s32 (*f1C)(void *, s32, Buf8 *, void *);
    s32 (*f20)(void *, s32, Buf8 *, void *);
} Vtbl;

typedef struct Obj {
    Vtbl *vtbl;
} Obj;

s32 fn_801B46BC(u32, u32, u32);
void fn_801AA83C(Buf8 *, u32, Buf8 *, Buf8 *);
u32 fn_801B48A8(void);

u32 fn_801B5A58(Obj *arg0, u32 arg1, u32 arg2)
{
    Buf8 sp10;
    Buf8 sp8;
    u32 ret;
    s32 n;

loop:
    arg0->vtbl->f18(arg0, 1, 0x7FFFFFFF, &sp10);
    if (sp10.b < 4) {
        arg0->vtbl->f1C(arg0, 1, &sp10, arg0->vtbl);
        ret = 0;
    } else {
        n = fn_801B46BC(sp10.a, sp10.b, -1U);
        if (n == 0) {
            fn_801AA83C(&sp10, sp10.b - 3, &sp10, &sp8);
            arg0->vtbl->f20(arg0, 0, &sp10, arg0->vtbl);
            arg0->vtbl->f1C(arg0, 1, &sp8, arg0->vtbl);
            goto loop;
        }
        ret = fn_801B48A8();
        fn_801AA83C(&sp10, n - sp10.a, &sp10, &sp8);
        arg0->vtbl->f20(arg0, 0, &sp10, arg0->vtbl);
        arg0->vtbl->f1C(arg0, 1, &sp8, arg0->vtbl);
    }
    return ret;
}
