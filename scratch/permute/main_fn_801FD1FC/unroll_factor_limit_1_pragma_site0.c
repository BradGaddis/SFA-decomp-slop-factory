#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 lbl_80386BE0;
extern f64 lbl_80386BF0;
extern const f64 lbl_8038B308;
extern f64 lbl_8038B310;
extern const f64 lbl_8038B318;
extern f64 lbl_8038B320;
extern const f64 lbl_8038B328;
extern f64 lbl_8038B330;
extern const f64 lbl_8038B338;
extern const f64 lbl_8038B340;
extern const f64 lbl_8038B348;
extern f64 lbl_8038B350;
extern f64 lbl_8038B358;
extern const f64 lbl_8038B360;
extern const f64 lbl_8038B368;
extern f64 lbl_8038B370;
extern const f64 lbl_8038B378;

typedef union {
    f64 value;
    struct {
        u32 msw;
        u32 lsw;
    } parts;
} ieee_double_shape_type;

f64 fn_801FD1FC(f64 x) {
    f64 hfsq, f, s, z, R, w, t1, t2, dk;
    ieee_double_shape_type u;
    s32 k, hx, i, j;
    u32 lx;

    u.value = x;
    hx = u.parts.msw;
    lx = u.parts.lsw;

    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7FFFFFFF) | lx) == 0) {
            return lbl_8038B308 / lbl_80386BF0;
        }
        if (hx < 0) {
            lbl_80386BE0 = 0x21;
            return (x - x) / lbl_80386BF0;
        }
        k -= 54;
        u.value *= lbl_8038B310;
        hx = u.parts.msw;
    }
    if (hx >= 0x7FF00000) {
        return u.value + u.value;
    }
    k += (hx >> 20) - 0x3FF;
    hx &= 0x000FFFFF;
    i = (hx + 0x95F64) & 0x100000;
    u.parts.msw = hx | (i ^ 0x3FF00000);
    k += i >> 20;
    f = u.value - lbl_8038B318;
    if ((0x000FFFFF & (2 + hx)) < 3) {
        if (f == lbl_80386BF0) {
            if (k == 0) {
                return lbl_80386BF0;
            }
            dk = (f64) k;
            return (dk * lbl_8038B320) + (dk * lbl_8038B328);
        }
        R = (lbl_8038B330 - (lbl_8038B338 * f)) * (f * f);
        if (k == 0) {
            return f - R;
        }
        dk = (f64) k;
        return (dk * lbl_8038B320) - ((R - (dk * lbl_8038B328)) - f);
    }
    s = f / (lbl_8038B340 + f);
    dk = (f64) k;
    z = s * s;
    i = hx - 0x6147A;
    w = z * z;
    j = 0x6B851 - hx;
    t1 = w * (lbl_8038B368 + (w * (lbl_8038B370 + (w * lbl_8038B378))));
    t2 = z * (lbl_8038B348 + (w * (lbl_8038B350 + (w * (lbl_8038B358 + (w * lbl_8038B360))))));
    R = t2 + t1;
    i |= j;
    if (i > 0) {
        hfsq = (lbl_8038B330 * f) * f;
        if (k == 0) {
            return f - (hfsq - (s * (hfsq + R)));
        }
        return (dk * lbl_8038B320) - ((hfsq - ((s * (hfsq + R)) + (dk * lbl_8038B328))) - f);
    }
    if (k == 0) {
        return f - (s * (f - R));
    }
    return (dk * lbl_8038B320) - (((s * (f - R)) - (dk * lbl_8038B328)) - f);
}
