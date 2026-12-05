#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    u32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x6];
    s16 f3A;
    u8 pad3C[0x2C];
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s16 f88;
    s16 f8A;
    u8 pad8C[0x426];
    s16 f4B2;
} Ctx;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u8 pad18[0x4];
    u32 f1C;
} Arg;

typedef struct {
    s16 a;
    s16 b;
} Pair;

extern u32 lbl_8021A4D0[];
extern u32 fn_801D2C84(s64 x, u32 a, u32 b, u32 c, void *d);

u32 fn_801D2E60(u8 *self, Arg *a, s64 value, s32 flag) {
    Ctx *p = (Ctx *)(self + 0xD28);
    u32 v10 = a->f10;
    u32 v1c = a->f1C;
    u32 v14 = a->f14;

    if (flag != 0 && value >= 0) {
        return fn_801D2C84(value, v10, v1c, v14, (void *)&p->f1C);
    }
    if (p->f68 == 0) {
        if (*(u32 *)(self + 0x34C8) == 0) {
            p->f1C = v10;
            p->f20 = 0;
            p->f24 = 0;
            p->f28 = 0;
            p->f2C = 0;
            p->f30 = 0;
            return (u32)self;
        }
        return (u32)self;
    }
    if (flag != 0) {
        s32 cur = p->f6C;
        s32 d = p->f88 + p->f8A;
        s32 half = d / 2;
        s32 rem = d % 2;
        s32 denom = lbl_8021A4D0[cur];
        s32 total = p->f80 + p->f84 + 1;
        s32 step = (total + half) / denom;
        s32 sec = p->f7C + step;
        s32 z = sec / 60;
        s32 w = sec % 60;
        s32 min = p->f78 + z;
        s32 u = min / 60;
        s32 v = min % 60;
        s32 y;
        s32 x = (total + half) % denom;

        y = x;
        if (p->f70 != 0) {
            if (w == 0) {
                if (v % 10 != 0) {
                    if (x == 0 || x == 1) {
                        y = 2;
                    }
                }
            }
        }
        p->f1C = cur;
        p->f20 = p->f70;
        p->f24 = p->f74 + u;
        p->f28 = v;
        p->f2C = w;
        p->f30 = y;
        p->f3A = (s16)rem;
        p->f4B2 = p->f3A;
        ((Pair *)((u8 *)p + 0x4B2))[v14].a = p->f3A;
        return (u32)rem;
    }
    p->f1C = p->f6C;
    p->f20 = p->f70;
    p->f24 = p->f74;
    p->f28 = p->f78;
    p->f2C = p->f7C;
    p->f30 = p->f80;
    return (u32)self;
}
