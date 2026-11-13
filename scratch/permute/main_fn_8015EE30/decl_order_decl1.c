#include "types.h"

__declspec(section ".data") extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB98;
extern const f64 lbl_8038ABA0;
extern const f64 lbl_8038ABA8;
extern f64 lbl_8038ABB0;
extern const f32 lbl_8038ABB8;

void fn_8015EE30(f32 *dst, const f32 *src) {
    f32 sp8;
    f32 x;
    f32 y;
    f32 z;
    f32 mag;
    f32 res;
    f32 inv;
    f64 t;
    u32 bits;
    s32 cls;

    x = src[0] * src[0];
    y = src[1] * src[1];
    z = src[2] * src[2];
    mag = z + (x + y);
    if (mag > lbl_8038AB98) {
        t = __frsqrte(mag);
        t = lbl_8038ABA0 * t * -(((f64) mag * (t * t)) - lbl_8038ABA8);
        t = lbl_8038ABA0 * t * -(((f64) mag * (t * t)) - lbl_8038ABA8);
        res = (f32) ((f64) mag * (lbl_8038ABA0 * t * -(((f64) mag * (t * t)) - lbl_8038ABA8)));
    } else if (mag < lbl_8038ABB0) {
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
    inv = lbl_8038ABB8 / res;
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
    dst[3] = src[3] * inv;
}
