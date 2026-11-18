#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f64 lbl_8038B628;
extern const f64 lbl_8038B630;

typedef union {
    f64 __attribute__((aligned(16))) d;
    struct {
        u32 hi;
        u32 lo;
    } w;
} DU;

extern "C" f64 fn_801FF69C(f64 x)
{
    DU u;
    u32 hi;
    u32 lo;
    s32 mask;
    u32 t;
    s32 e;

    u.d = x;
    hi = u.w.hi;
    lo = u.w.lo;
    e = (s32) ((hi >> 20) & 0x7FF) - 0x3FF;

    if (e < 0) {
        if (!(lbl_8038B628 + x > lbl_8038B630)) {
            goto ret_stage;
        }
        if ((s32) hi >= 0) {
            hi = 0;
            lo = 0;
            goto ret_stage;
        }
        if (((hi << 1) | lo) == 0) {
            goto ret_stage;
        }
        hi = 0xBFF00000;
        lo = 0;
        goto ret_stage;
    } else if (e < 0x14) {
        mask = (s32) 0xFFFFF >> e;
        if ((lo | (hi & mask)) == 0) {
            goto ret_x;
        } else {
        }
        if (!(lbl_8038B628 + x > lbl_8038B630)) {
            goto ret_stage;
        }
        if ((s32) hi < 0) {
            hi = hi + ((u32) ((s32) 0x100000 >> e));
        }
        hi &= ~mask;
        lo = 0;
        goto ret_stage;
    } else {
        if (e > 0x33) {
            if (e != 0x400) {
                goto ret_x;
            }
            x = x + x;
            goto ret_x;
        }
        mask = (s32) 0xFFFFFFFFu >> (e - 0x14);
        if ((lo & mask) == 0) {
            goto ret_x;
        } else {
        }
        if (!(lbl_8038B628 + x > lbl_8038B630)) {
            goto ret_stage;
        }
        if ((s32) hi < 0) {
            if (e == 0x14) {
                hi = hi + 1;
            } else {
                t = lo + (1u << (0x34 - e));
                if (t < lo) {
                    hi = hi + 1;
                }
                *((s32 *) &lo) = t;
            }
        }
        lo &= ~mask;
        goto ret_stage;
    }

ret_stage:
    u.w.hi = hi;
    u.w.lo = lo;
    return u.d;

ret_x:
    return x;
}
