#include "types.h"

extern const f64 lbl_8038B638;

typedef union {
    f64 d;
    struct { u32 hi, lo; } w;
} DU;

f64 fn_801FF7E4(f64 x, s32 *e) {
    DU u;
    u32 hi, lo;
    s32 n;
    u.d = x;
    *e = 0;
    hi = u.w.hi;
    lo = u.w.lo;
    n = hi & 0x7fffffff;
    if (n >= 0x7ff00000 || (n | lo) == 0) {
        return u.d;
    }
    if (n < 0x100000) {
        *e = -54;
        u.d = x * lbl_8038B638;
        hi = u.w.hi;
        n = hi & 0x7fffffff;
    }
    u.w.hi = (hi & 0x800fffff) | 0x3fe00000;
    *e = *e + (n >> 20) - 1022;
    return u.d;
}
