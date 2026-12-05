#include "types.h"

#define FP_NAN       1
#define FP_INFINITE  2
#define FP_ZERO      3
#define FP_NORMAL    4
#define FP_SUBNORMAL 5

extern f64 copysign(f64 x, f64 y);

typedef union {
    f64 value;
    struct {
        u32 msw;
        u32 lsw;
    } parts;
} ieee_double_shape_type;

extern const f64 lbl_8038B640;
extern const f64 lbl_8038B648;
extern const f64 lbl_8038B650;
extern const f64 lbl_8038B658;
extern const f64 lbl_8038B660;

f64 fn_801FF870(f64 x, s32 n) {
    s32 k, hx, lx, cls;
    ieee_double_shape_type cu, u;

    u.value = x;
    cu.value = x;
    switch (cu.parts.msw & 0x7FF00000) {
    case 0x7FF00000:
        if ((cu.parts.msw & 0xFFFFF) != 0 || (s32) cu.parts.lsw != 0) {
            cls = FP_NAN;
        } else {
            cls = FP_INFINITE;
        }
        break;
    case 0:
        if ((cu.parts.msw & 0xFFFFF) != 0 || (s32) cu.parts.lsw != 0) {
            cls = FP_SUBNORMAL;
        } else {
            cls = FP_ZERO;
        }
        break;
    default:
        cls = FP_NORMAL;
        break;
    }
    if (cls > FP_INFINITE) {
    if (lbl_8038B640 == x) {
        return x;
    }

    hx = u.parts.msw;
    lx = u.parts.lsw;
    k = (hx & 0x7FF00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7FFFFFFF)) == 0) {
            return x;
        }
        u.value = u.value * lbl_8038B648;
        hx = u.parts.msw;
        k = ((hx & 0x7FF00000) >> 20) - 54;
        if (n < -50000) {
            return lbl_8038B650 * u.value;
        }
    }
    if (k == 0x7FF) {
        return u.value + u.value;
    }
    k = k + n;
    if (k > 0x7FE) {
        return lbl_8038B658 * copysign(lbl_8038B658, u.value);
    }
    if (k > 0) {
        u.parts.msw = (hx & 0x800FFFFF) | (k << 20);
        return u.value;
    }
    if (k <= -54) {
        if (n > 50000) {
            return lbl_8038B658 * copysign(lbl_8038B658, u.value);
        } else {
            return lbl_8038B650 * copysign(lbl_8038B650, u.value);
        }
    }
    k += 54;
    u.parts.msw = (hx & 0x800FFFFF) | (k << 20);
    return lbl_8038B660 * u.value;
} else {
        return x;
    }
}
