#include "types.h"

extern f64 fn_801FF030(f64, f64, s32);
extern s32 fn_801FDCA8(f64 *);
extern const f64 lbl_8038B670;

typedef union {
    f64 d;
    u32 w[2];
} Dbl;

f64 fn_801FFC08(f64 x) {
    Dbl u;
    f64 y[2];
    s32 hx;
    s32 n;

    u.d = x;
    hx = u.w[0] & 0x7FFFFFFF;
    if (hx <= 0x3FE921FB) {
        return fn_801FF030(x, lbl_8038B670, 1);
    }
    if (hx >= 0x7FF00000) {
        return x - x;
    }
    n = fn_801FDCA8(y);
    return fn_801FF030(y[0], y[1], 1 - ((n & 1) << 1));
}
