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
    s32 s = t->f14 + t->f18;
    *out = t->fC * 1440000 + t->f8 * 86400000 + t->f10 * 24000 + s * 1000 + t->f1E * 500;
    *status = 24000;
    *status = arg;
    return arg;
}
