#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern void fn_8013B2EC(const Vec *src, Vec *dst);
extern f32 PSQUATDotProduct(const Vec *a, const Vec *b);
extern const f32 lbl_8038A9B0;

void fn_8013B38C(const Vec *arg0, const Vec *arg1, Vec *arg2) {
    Vec neg;
    Vec unit;
    f32 dot;

    neg.x = -arg0->x;
    neg.y = -arg0->y;
    neg.z = -arg0->z;
    fn_8013B2EC(&neg, &neg);
    fn_8013B2EC(arg1, &unit);
    dot = PSQUATDotProduct(&neg, &unit);
    arg2->x = lbl_8038A9B0 * unit.x * dot - neg.x;
    arg2->y = lbl_8038A9B0 * unit.y * dot - neg.y;
    arg2->z = lbl_8038A9B0 * unit.z * dot - neg.z;
    fn_8013B2EC(arg2, arg2);
}
