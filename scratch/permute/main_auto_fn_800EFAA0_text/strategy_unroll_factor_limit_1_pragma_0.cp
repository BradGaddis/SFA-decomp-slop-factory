#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct { u8 b0; u8 pad[3]; } Elem;

typedef struct {
    u8 pad00[0x34];
    u8 buf34[0x50];
    u8 buf84[0xF0];
    u8 *p174;
    s32 n178;
} Obj;

extern "C" void *memcpy(void *, const void *, u32);

extern "C" u8 *fn_800EFAA0(Obj *o, s32 n, Elem *arr, u8 *src) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        sum += arr[i].b0;
    }
    if (n >= 0x14 || sum >= 0x3C) {
        return 0;
    }
    o->n178 = n;
    memcpy(o->buf34, arr, n * 4);
    if (src != 0) {
        memcpy(o->buf84, src, sum * 0xC);
    }
    o->p174 = o->buf84;
    return o->buf84;
}
