#include "types.h"

/* ---- main:fn_8015F100  188 B  matched ---- */
extern const f32 lbl_8038ABD0;
extern f32 lbl_8038ABD4;
extern const f32 lbl_8038ABD8;
extern f32 lbl_8038ABDC;
extern const f32 lbl_8038ABE0;
extern f32 lbl_8038ABE4;
extern const f32 lbl_8038ABE8;
extern const f32 lbl_8038ABEC;
extern const f32 lbl_8038ABF0;

extern f32 fn_8015F2F0(f32, f32);

s32 fn_8015F100(f32 x, f32 y) {
    f32 s;
    f32 r;
    s32 rv;
    f32 t;

    if (x < lbl_8038ABD0) {
        s = lbl_8038ABD4;
        x = x * s;
    } else {
        s = lbl_8038ABD8;
    }
    if (x < lbl_8038ABDC) {
        r = fn_8015F2F0(x, y);
    } else if (x < lbl_8038ABE0) {
        t = lbl_8038ABD8 - x;
        r = lbl_8038ABE4 - fn_8015F2F0(t / (lbl_8038ABD8 + x), t);
    } else {
        r = lbl_8038ABE8 - fn_8015F2F0(lbl_8038ABD8 / x, y);
    }
    r *= s;
    r = lbl_8038ABEC * r;
    rv = (s32) (r / lbl_8038ABF0);
    return rv;
}

/* ---- main:fn_8015F1BC  addr 0x8015F1BC  308 B  OPEN ---- */
extern f64 __fabs(f64);

extern f32 fn_8015F2F0(f32, f32);

s32 fn_8015F1BC(f32 x, f32 y) {
    f32 s;
    f32 r;
    s32 sign;
    s32 rv;
    f32 t;
    f64 ax;

    ax = __fabs(x);
    if (0.0 == ax) {
        s32 sg;

        if (y > lbl_8038ABD0) {
            sg = 1;
        } else if (y < lbl_8038ABD0) {
            sg = -1;
        } else {
            sg = 0;
        }
        return (1 - sg) << 14;
    }
    if (x > lbl_8038ABD0) {
        sign = 1;
    } else if (x < lbl_8038ABD0) {
        sign = -1;
    } else {
        sign = 0;
    }
    x = y / x;
    if (x < lbl_8038ABD0) {
        s = lbl_8038ABD4;
        x = x * s;
    } else {
        s = lbl_8038ABD8;
    }
    if (x < lbl_8038ABDC) {
        r = fn_8015F2F0(x, y);
    } else if (x < lbl_8038ABE0) {
        t = lbl_8038ABD8 - x;
        r = lbl_8038ABE4 - fn_8015F2F0(t / (lbl_8038ABD8 + x), t);
    } else {
        r = lbl_8038ABE8 - fn_8015F2F0(lbl_8038ABD8 / x, y);
    }
    r *= s;
    r = lbl_8038ABEC * r;
    rv = (s32) (r / lbl_8038ABF0);
    return (sign << 14) - rv;
}

/* ---- main:fn_8015F2F0  76 B  matched ---- */
extern f32 lbl_8026A910[5];

f32 fn_8015F2F0(f32 x, f32 y) {
    f32 x2 = x * x;
    f32 r = lbl_8038ABD0;
    f32 xp;
    f32 c1;

    r += lbl_8026A910[0] * x;
    xp = x * x2;
    c1 = lbl_8026A910[1];
    r += c1 * xp;
    xp *= x2;
    r += lbl_8026A910[2] * xp;
    xp *= x2;
    r += lbl_8026A910[3] * xp;
    xp *= x2;
    r += lbl_8026A910[4] * xp;
    return r;
}
