#define fn_800F9780__FP3VecPC3VecPC3VecPC3Vecff fn_800F9780
#define fn_800F9780__FP3VecPC3VecPC3VecPC3Vecff fn_800F9780
#define fn_800F9780__FP3VecPC3VecPC3VecPC3Vecff fn_800F9780
#include "types.h"
typedef struct { f32 x, y, z; } Vec;
extern const f32 lbl_80389BF0;
extern const f32 lbl_80389BF4;
extern f32 lbl_80385AF8;
extern const f64 lbl_80389BE8;
extern void fn_8015E8A8(Vec *, const Vec *, const Vec *);
extern f32 fn_8015ECE4(const Vec *);
extern void fn_8015E874(Vec *, const Vec *, const Vec *);
extern f32 fn_8015E8DC(Vec *, const Vec *, f32);
extern void fn_8015E904(Vec *, const Vec *);
f32 fn_800F9780(Vec *out, const Vec *a1, const Vec *a2, const Vec *a3, f32 f0, f32 f1)
{
    Vec d __attribute__((aligned(16)));
    Vec t;
    f32 len;
    s32 n;
    fn_8015E8A8(&d, a2, a1);
    len = (f32)(s32)fn_8015ECE4(&d);
    n = (s32)(len / ((lbl_80389BF0 * f0) / (lbl_80389BF4 * lbl_80385AF8)));
    if (n == 0) { n = 1; }
    fn_8015E8DC(&d, a3, (f32)n);
    fn_8015E874(&t, a2, &d);
    fn_8015E8A8(&d, &t, a1);
    fn_8015E904(out, &d);
    return fn_8015E8DC(out, out, (lbl_80389BF0 * f1) / (lbl_80389BF4 * lbl_80385AF8));
}
