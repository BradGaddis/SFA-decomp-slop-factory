#include "types.h"

typedef struct S_fn_801DACBC {
    u8 pad_000[0x294];
    s32 f_294;
    s32 f_298;
    s32 f_29C;
    s32 f_2A0;
} S_fn_801DACBC;

void fn_801DACBC(S_fn_801DACBC *arg0, s32 arg1) {
    s32 d;
    s32 m;
    s32 t;
    s32 q;
    s32 tmp;

    if (arg0->f_294 == -5) {
        arg0->f_294 = arg1;
        return;
    }

    d = arg1 - arg0->f_294;
    if (d == 0) {
        return;
    }

    arg0->f_294 = arg1;

    m = d;
    tmp = arg0->f_29C;
    if (tmp > d) {
        m = tmp;
    }
    arg0->f_29C = m;

    m = d;
    tmp = arg0->f_2A0;
    if (tmp < d) {
        m = tmp;
    }
    arg0->f_2A0 = m;

    t = arg0->f_298;
    if (t == 0x7FFFFFFF) {
        arg0->f_298 = d;
        return;
    }
    if (t <= d) {
        arg0->f_298 = d;
        return;
    }

    q = (t - d) / 8;
    if (q != 0) {
        arg0->f_298 = t - q;
        return;
    }
    arg0->f_298 = d;
}
