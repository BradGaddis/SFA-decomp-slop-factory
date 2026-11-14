#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u32 f00;
    u16 f04;
    u16 f06;
    s32 f08;
    s32 f0C;
    f32 f10;
    s16 f14;
    u32 f18;
    s16 f1C;
    s16 f1E;
    s32 f20;
} Blk;

typedef struct {
    Blk *arr;
    s32 count;
} Ctx;

extern Ctx *lbl_80386B48;

u32 fn_80194294(Blk *src) {
    s32 i;
    s32 off;
    s32 n;
    Ctx *c;
    Blk *d;

    if (src->f18 != 0) {
        c = lbl_80386B48;
        i = 0;
        off = i;
        n = c->count;
        for (i = 0; i < n; i++) {
            if (*(s32 *)((u8 *)c->arr + off) == -1) {
                d = (Blk *)((u8 *)c->arr + i * 0x28);
                d->f00 = src->f00;
                d->f04 = src->f04;
                d->f06 = src->f06;
                d->f08 = src->f08;
                d->f0C = src->f0C;
                d->f10 = src->f10;
                d->f14 = src->f14;
                d->f18 = src->f18;
                d->f1C = src->f1C;
                d->f1E = src->f1E;
                d->f20 = src->f20;
                *(s32 *)((u8 *)c->arr + i * 0x28) = 0;
                *(s32 *)((u8 *)c->arr + i * 0x28 + 0x24) = src->f08;
                return 0U;
            }
            off += 0x28;
        }
        return 0x80000000U;
    }
    return 0x80000000U;
}
