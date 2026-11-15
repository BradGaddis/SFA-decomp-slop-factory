#include "types.h"

extern const f32 lbl_8038AB70;
extern const f64 lbl_8038AB78;
extern const f64 lbl_8038AB80;
extern const f64 lbl_8038AB88;
extern const f32 lbl_8038AB90;
extern f32 lbl_80385AA8;

void fn_8015E670(f32 *dst, const f32 *src) {
    f32 sp8;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 mag;
    f32 res;
    f32 inv;
    f64 t;
    s32 cls;
    u32 bits;

    x = src[0] * src[0];
    y = src[1] * src[1];
    z = src[2] * src[2];
    w = src[3] * src[3];
    mag = w + (z + (x + y));
    inv = lbl_8038AB70;
    if (mag != lbl_8038AB70) {
        if (mag > lbl_8038AB70) {
            t = __frsqrte(mag);
            t = lbl_8038AB78 * t * -(((f64) mag * (t * t)) - lbl_8038AB80);
            t = lbl_8038AB78 * t * -(((f64) mag * (t * t)) - lbl_8038AB80);
            res = (f32) ((f64) mag * (lbl_8038AB78 * t * -(((f64) mag * (t * t)) - lbl_8038AB80)));
        } else if (mag < lbl_8038AB88) {
            res = lbl_80385AA8;
        } else {
            sp8 = mag;
            bits = *(u32 *) &sp8;
            switch (bits & 0x7F800000) {
            case 0x7F800000:
                if (bits & 0x7FFFFF) {
                    cls = 1;
                } else {
                    cls = 2;
                }
                break;
            case 0:
                if (bits & 0x7FFFFF) {
                    cls = 5;
                } else {
                    cls = 3;
                }
                break;
            default:
                cls = 4;
                break;
            }
            if (cls == 1) {
                res = lbl_80385AA8;
            } else {
                res = mag;
            }
        }
        inv = lbl_8038AB90 / res;
    }
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
    dst[3] = src[3] * inv;
}
