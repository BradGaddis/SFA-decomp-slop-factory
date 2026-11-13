#include "types.h"

extern const f32 one_g;
f32 a_g, b_g, c_g;
f32 k1_g, y2_g, y3_g, y4_g, y5_g;
extern f32 f1_(f32);
extern f32 f2_(f32);

f32 p1(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 y = a_g;
    return k1_g * x * y - s * c_g;
}

f32 p2(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 kx = k1_g * x;
    f32 sz = s * c_g;
    return y2_g * kx - sz;
}

f32 p3(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 kx = k1_g * x;
    return y3_g * kx - s * c_g;
}

f32 p4(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 kx = k1_g * x;
    f32 sz = s * c_g;
    f32 r = y4_g * kx - sz;
    b_g = y4_g * kx + sz;
    return r;
}

f32 p5(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 kx = k1_g * x;
    f32 sz = s * c_g;
    return y5_g * kx + sz;
}

f32 p6(f32 v) {
    f32 x = f1_(v), s = f2_(v);
    f32 kx = k1_g * x;
    f32 sz = s * c_g;
    f32 r = (y5_g * kx) - sz;
    return r + (y5_g*kx);
}
