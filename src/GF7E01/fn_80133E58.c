#include "types.h"

typedef struct {
    u32 a;
    u32 b;
} ENTRY;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u32 f34;
    u32 f38;
    u32 f3C;
} OBJ;

extern void fn_80133C20();
extern void fn_8013365C();

#define G30C8 (*(u32 *) 0x800030C8)
#define G30CC (*(u32 *) 0x800030CC)
#define G30D0 (*(u32 *) 0x800030D0)

s32 fn_80133E58(OBJ *arg0) {
    u32 q;
    u32 p;
    u32 n;
    u32 i;
    u32 t;
    ENTRY *e;

    q = arg0->f4;
    p = arg0->f8;
    if (q == 0) {
        G30CC = p;
    } else {
        *(u32 *) (q + 8) = p;
    }
    if (p == 0) {
        G30C8 = q;
    } else {
        *(u32 *) (p + 4) = q;
    }
    n = G30C8;
    while (n != 0) {
        fn_80133C20(arg0, (u8 *) n);
        n = *(u32 *) (n + 4);
    }
    fn_8013365C(arg0);
    n = G30D0;
    if (n != 0) {
        arg0->f14 -= n;
    }
    if (arg0->f30 != 0) {
        t = ((ENTRY *) arg0->f10)[arg0->f30].a & ~1u;
        arg0->f34 -= t;
    }
    if (arg0->f31 != 0) {
        t = ((ENTRY *) arg0->f10)[arg0->f31].a & ~1u;
        arg0->f38 -= t;
    }
    if (arg0->f32 != 0) {
        t = ((ENTRY *) arg0->f10)[arg0->f32].a & ~1u;
        arg0->f3C -= t;
    }
    e = (ENTRY *) arg0->f28;
    while ((u32) e < arg0->f28 + arg0->f2C) {
        e->b -= (u32) arg0;
        e++;
    }
    for (i = 1; i < arg0->fC; i++) {
        e = &((ENTRY *) arg0->f10)[i];
        if (i == arg0->f33) {
            arg0->f33 = 0;
            e->a = 0;
        } else if (e->a != 0) {
            e->a -= (u32) arg0;
        }
    }
    arg0->f24 -= (u32) arg0;
    arg0->f28 -= (u32) arg0;
    arg0->f10 -= (u32) arg0;
    return 1;
}
