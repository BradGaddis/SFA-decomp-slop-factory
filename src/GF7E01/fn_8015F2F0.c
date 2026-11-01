#include "types.h"

extern f32 lbl_8026A910[5];
extern f32 lbl_8038ABD0;

f32 fn_8015F2F0(f32 x) {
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
