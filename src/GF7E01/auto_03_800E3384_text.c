#include "types.h"
typedef struct Vec3 { f32 x; f32 y; f32 z; } Vec3;
extern const f32 lbl_803894F0;


void fn_800E3384(Vec3 *out, const Vec3 *in) {
          f32 oy;
    f32 oz;
    f32 ox;
    f32 xx = in->x * in->x;
    f32 yy = in->y * in->y;
    f32 zz = in->z * in->z;
    f32 len = xx + yy + zz;
    f32 s = lbl_803894F0;
    if (len != lbl_803894F0) { s = (f32)__frsqrte(len); }
    oz = in->z * s;
    oy = in->y * s;
    ox = in->x * s;
    out->x = ox;
    out->y = oy;
    out->z = oz;
}

