#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1[2];
    s16 f1E;
} T;

u32 fn_801DA11C(u32 arg, T *t, s32 *out, s32 *status) {
    s32 v = t->f8 * 86400000;
    v += t->f10 * 24000;
    v += (t->f14 + t->f18) * 1000;
    v += t->f1E * 500;
    *out = v + t->fC * 1440000;
    *status = 24000;
    *status = arg;
    return arg;
}
