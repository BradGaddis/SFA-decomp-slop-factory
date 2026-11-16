#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern f32 lbl_80387308;
extern f32 lbl_8038734C;
extern f64 __fabs(f64);

static inline f32 approach(s32 n, f32 a, f32 b, f32 r)
{
    f32 d = b - a;
    f32 tol = r * lbl_80385B08;
    s32 neg = d < lbl_80387308;
    f32 t;

    if ((f32)__fabs(d) <= tol) {
        return b;
    }
    t = d * (f32)n / lbl_80385AF8 / lbl_8038734C;
    if ((f32)__fabs(t) < tol) {
        t = neg ? -tol : tol;
    }
    return a + t;
}

void fn_800315D8(Vec3 *out, Vec3 *p, f32 speed, s32 n)
{
    out->x = approach(n, out->x, p->x, speed);
    out->y = approach(n, out->y, p->y, speed);
    out->z = approach(n, out->z, p->z, speed);
}
