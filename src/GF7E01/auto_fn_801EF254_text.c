#include "types.h"

typedef struct {
    u8 *base;
    s32 step;
    u32 n;
    void (*back)(u8 *, s32);
    u32 i;
} Range;

void fn_801EF254(u8 *p0, void (*fn)(u8 *, s32), void (*back)(u8 *, s32), s32 step, u32 n) {
    Range r;
    Range *rp;
    u8 *p;

    rp = &r;
    rp->base = p0;
    rp->step = step;
    rp->n = n;
    rp->back = back;
    rp->i = n;
    rp->i = 0;
    p = p0;
    while (rp->i < n) {
        fn(p, 1);
        p += step;
        rp->i++;
    }
    if (rp->i < rp->n) {
        if (rp->back != 0) {
            p = rp->base + rp->step * rp->i;
            while (rp->i != 0) {
                p -= rp->step;
                rp->back(p, -1);
                rp->i--;
            }
        }
    }
}
