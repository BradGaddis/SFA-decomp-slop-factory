#include "types.h"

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
