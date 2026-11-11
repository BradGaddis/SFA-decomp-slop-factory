#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

__declspec(section ".data") extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB70;
extern const f64 lbl_8038AB78;
extern const f64 lbl_8038AB80;
extern const f64 lbl_8038AB88;

f32 fn_8015ECE4(const Vec *v) {
    f32 sp8;
    f32 mag;
    f32 res;
    f64 t;
    s32 cls;
    u32 bits;

    mag = v->z * v->z + (v->x * v->x + v->y * v->y);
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
    return res;
}
