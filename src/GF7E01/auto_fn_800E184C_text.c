#include "types.h"

typedef struct { f32 x, y, z; } Vec;
extern u8 *lbl_803861DC;
extern const f32 lbl_803894F0;
extern const f64 lbl_80389518;

void fn_800E184C(Vec *dst, Vec *src, f32 arg2) {
    Vec n;
    f32 *np;
    Vec *p;
    u8 idx;
    f32 var_f1;
    f32 var_f3;
    f32 sq;
    f32 inv;
    f64 d;

    np = (f32 *)&n;
    idx = ((u8 *)lbl_803861DC)[0x50];
    if (idx == 0) {
        return;
    }
    var_f1 = arg2;
    var_f3 = lbl_803894F0;
    if (var_f1 < var_f3) {
        p = (Vec *)((u8 *)dst + idx);
        sq = p->z * p->z + (p->x * p->x + p->y * p->y);
        if (sq != var_f3) {
            d = (var_f3 == sq) ? lbl_80389518 : (f64)sq * __frsqrte(sq);
            var_f3 = (f32)d;
        }
        var_f1 = var_f3;
    }
    sq = src->z * src->z + (src->x * src->x + src->y * src->y);
    inv = lbl_803894F0;
    if (sq != lbl_803894F0) {
        inv = (f32)__frsqrte(sq);
    }
    np[0] = src->x * inv;
    np[1] = src->y * inv;
    np[2] = src->z * inv;
    p = (Vec *)((u8 *)dst + ((u8 *)lbl_803861DC)[0x50]);
    p->x = (f32)(f64)np[0] * var_f1;
    p->y = (f32)(f64)np[1] * var_f1;
    p->z = (f32)(f64)np[2] * var_f1;
}
