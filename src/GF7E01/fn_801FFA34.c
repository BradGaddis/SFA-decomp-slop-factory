#include "types.h"

typedef union {
    f64 d;
    struct { u32 hi, lo; } w;
} DU;

f64 fn_801FFA34(f64 x, f64 *iptr)
{
    DU u;
    u32 hi, lo, mask;
    s32 e;

    u.d = x;
    hi = u.w.hi;
    lo = u.w.lo;
    e = ((hi >> 20) & 0x7ff) - 0x3ff;
    if (e < 0x14) {
        if (e < 0) {
            ((DU *) iptr)->w.hi = hi & 0x80000000;
            ((DU *) iptr)->w.lo = 0;
            return x;
        }
        mask = 0xfffff >> e;
        if (((hi & mask) | lo) == 0) {
            u.w.hi = hi & 0x80000000;
            u.w.lo = 0;
            *iptr = x;
            return u.d;
        }
        ((DU *) iptr)->w.hi = hi & ~mask;
        ((DU *) iptr)->w.lo = 0;
        return x - *iptr;
    }
    if (e > 0x33) {
        u.w.hi = hi & 0x80000000;
        u.w.lo = 0;
        *iptr = x;
        return u.d;
    }
    mask = 0xffffffff >> (e - 0x14);
    if ((lo & mask) == 0) {
        u.w.hi = hi & 0x80000000;
        u.w.lo = 0;
        *iptr = x;
        return u.d;
    }
    ((DU *) iptr)->w.hi = hi;
    ((DU *) iptr)->w.lo = lo & ~mask;
    return x - *iptr;
}
