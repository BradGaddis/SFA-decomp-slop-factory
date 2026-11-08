#include "types.h"


extern "C" {
f64 fn_801FFD40(f32, f32);
extern "C" f32 lbl_803874B4;
extern "C" f32 lbl_803874C0;
extern "C" f32 lbl_803874C4;
extern "C" f32 lbl_80385B00;

f32 fn_8003C370(f32 a, f32 b, f32 p, f32 q, f32 x) {
    f32 e0;
    f32 out;
    f32 s;
    f32 range;
    f32 ratio;
    f32 e1;
    f32 res;

    if (x >= 0.0f) {
        s = lbl_803874B4;
    } else {
        s = lbl_803874C4;
        x = -x;
    }
    if (x <= a) {
        return lbl_803874C0;
    }
    if (b < a) {
        b = x;
    }
    range = b - a;
    out = x - a;
    if (range <= 0.0f) {
        return out * s;
    }
    if (p != q) {
        e0 = (f32) fn_801FFD40(lbl_803874B4 - q, lbl_80385B00);
        ratio = out / range;
        if (ratio >= lbl_803874B4) {
            res = out * e0;
        } else {
            e1 = (f32) fn_801FFD40(lbl_803874B4 - p, lbl_80385B00);
            res = out * ((ratio * (e0 - e1)) + e1);
        }
    } else {
        res = out * (f32) fn_801FFD40(lbl_803874B4 - q, lbl_80385B00);
    }
    if (res > range) {
        res = range;
    }
    return s * (out - res);
}
}
