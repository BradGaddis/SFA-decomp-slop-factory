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

void fn_801DA0B8(s32 arg, T *t, s32 *out, volatile s32 *status) {
    s32 v = t->f8 * 108000000;
    v += t->f10 * 30000;
    v += (t->f14 + t->f18) * 1000;
    v += t->f1E * 500;
    *out = v + t->fC * 1800000;
    *status = 30000;
    *status = arg;
}
