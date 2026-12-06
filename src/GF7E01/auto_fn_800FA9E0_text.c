#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

__declspec(section ".data") extern f32 lbl_80385AA8;
extern f32 lbl_80389BE4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;
extern const f32 lbl_80389C18;
extern const f64 lbl_80389C20;
extern const f64 lbl_80389C28;
extern u32 fn_8015F33C(f32);
extern u32 fn_8015F1BC(f32, f32);

s32 fn_800FA9E0(s32 *out, f32 t, const Vec *p1, const Vec *p2, const Vec *p3, const Vec *p4) {
    f32 sp8;
    f32 d1x, d1y, d1z;
    f32 d2x, d2y, d2z;
    f32 d3x, d3y, d3z;
    f32 a2x, a2y, a2z;
    f32 b2x, b2y, b2z;
    f32 sc;
    f32 tt;
    f32 sx, sy, sz;
    f32 x, y, z;
    f32 x3, y3, z3;
    f32 mag;
    f64 g0, g1, g2;
    u32 bits;
    s32 temp;
    s32 cls;

    if (t < lbl_80389BE4) {
        t = lbl_80389BE4;
    }
    if (t > lbl_80389C00) {
        t = lbl_80389C00;
    }

    tt = t * t;
    sc = lbl_80389C18;

    d1y = p2->y - p1->y;
    d2y = p3->y - p2->y;
    d3y = p4->y - p3->y;
    d1x = p2->x - p1->x;
    d2x = p3->x - p2->x;
    d3x = p4->x - p3->x;
    d1z = p2->z - p1->z;
    d2z = p3->z - p2->z;
    d3z = p4->z - p3->z;
    a2y = d2y - d1y;
    a2x = d2x - d1x;
    a2z = d2z - d1z;
    b2y = d3y - d2y;
    b2x = d3x - d2x;
    b2z = d3z - d2z;

    sy = sc * a2y;
    sx = sc * a2x;
    sz = sc * a2z;

    y = d1y + ((b2y - a2y) * tt + sy * t);
    x = d1x + ((b2x - a2x) * tt + sx * t);
    z = d1z + ((b2z - a2z) * tt + sz * t);

    x3 = lbl_80389C04 * x;
    y3 = lbl_80389C04 * y;
    z3 = lbl_80389C04 * z;

    mag = z3 * z3 + (x3 * x3 + y3 * y3);
    if (mag > lbl_80389BE4) {
        g0 = __frsqrte(mag);
        g1 = lbl_80389C20 * g0 * -(((f64) mag * (g0 * g0)) - lbl_80389C28);
        g2 = lbl_80389C20 * g1 * -(((f64) mag * (g1 * g1)) - lbl_80389C28);
        mag = (f32) ((f64) mag * (lbl_80389C20 * g2 * -(((f64) mag * (g2 * g2)) - lbl_80389C28)));
    } else if (mag < lbl_80389BE4) {
        mag = lbl_80385AA8;
    } else {
        sp8 = mag;
        bits = *((u32 *) &sp8);
        switch (bits & 0x7F800000) {
        case 0x7F800000:
            if (bits & 0x7FFFFF) {
                cls = 1;
            } else {
                cls = 2;
            }
            break;
        case 0x0:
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
            mag = lbl_80385AA8;
        }
    }

    out[0] = fn_8015F33C(y3 / mag);
    out[1] = fn_8015F1BC(x3 / mag, z3 / mag);
    temp = out[1];
    out[2] = temp / 2;
    return temp;
}
