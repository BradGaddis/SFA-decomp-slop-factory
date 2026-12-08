#include "types.h"

typedef struct {
    s64 a;
    s64 b;
} Pair;

s32 fn_801CAD3C(u8 *arg0, s32 arg1) {
    u8 *base;
    s32 spC;
    s32 sp8;
    Pair pair;
    void *p30;
    void *p29;
    void *q;
    u32 a;
    s32 st;
    s32 t;
    s32 v;
    s32 r28;
    s32 r31;
    s32 s;

    p30 = *(void **)(arg0 + 0x1FFC);
    p29 = *(void **)p30;
    switch (arg1) {
    case 0: {
        base = arg0 + 0x1018;
        *(s32 *)((u8 *)p30 + 0x30) = 0;
        q = *(void **)(arg0 + 0x1FFC);
        st = *(s32 *)((u8 *)q + 0x2C);
        a = *(u32 *)q;
        if (st != 1) {
            fn_801A2408(a, 0);
            fn_801DC8C0(base, 0);
        }
        break;
    }
    case 1:
        fn_801A2408((u32)p29, 1);
        fn_801DC8C0(arg0 + 0x1018, 1);
        break;
    case 2:
        t = fn_801A2E28(p29);
        if (t == 0 || t == 1) {
            v = 0;
        } else {
            v = 1;
        }
        if (v != 0) {
            r28 = fn_801A2884(p29);
            fn_801D9D84(arg0, &sp8, &spC);
            r31 = fn_801DF5FC(r28, sp8, spC);
            s = r31 + *(s32 *)((u8 *)p30 + 0x30);
            *(s32 *)((u8 *)p30 + 0x30) = s - fn_801A2280((u32)p29, s);
            pair.a = r31;
            pair.b = r28;
            fn_801DC838(arg0 + 0x1018, &pair);
        }
        break;
    }
    return 0;
}
