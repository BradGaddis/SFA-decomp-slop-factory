#include "types.h"

extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern f32 lbl_80387308;
extern f64 lbl_80387328;
extern f32 lbl_8038734C;
extern f64 __fabs(f64);

f32 fn_800317AC(s32 n, f32 a, f32 b, f32 r) {
    f32 d = b - a;
    f32 tol = r * lbl_80385B08;
    s32 neg = d < 0.0f;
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
