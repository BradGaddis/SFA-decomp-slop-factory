#include "types.h"

extern f32 lbl_80385AF8;
extern void fn_8015E8A8(void *, s32, void *);
extern f32 fn_80020510(void *, void *);

typedef struct VEC { f32 x; f32 y; f32 z; } VEC;

void fn_13_4CE0(VEC *p, s32 a1, f32 scale) {
    VEC v __attribute__((aligned(16)));
    f32 s = scale / lbl_80385AF8;
    f32 d;
    fn_8015E8A8(&v, a1, p);
    d = fn_80020510(&v, &v);
    if (d > s) {
        d = s;
    }
    v.x *= d;
    v.y *= d;
    v.z *= d;
    p->x = p->x + v.x;
    p->y = p->y + v.y;
    p->z = p->z + v.z;
}
