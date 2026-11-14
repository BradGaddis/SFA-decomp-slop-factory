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
        u32* p = (u32*)((void*)0);
for (i = 0; i < n; i++) {
(?P<body>)(?P<tail>})
            off += 0x28;
        }
        return 0x80000000U;
    }
    return 0x80000000U;
}
