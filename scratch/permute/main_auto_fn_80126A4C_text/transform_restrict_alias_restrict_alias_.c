#include "types.h"
typedef struct { f32 x; f32 y; f32 z; } Vec;
extern volatile const f32 lbl_8038A8F8;
extern f32 fn_8015ECE4(Vec*);
extern s32 fn_80126A4C(Vec* __restrict a, Vec* __restrict b, f32 thr, f32 e) {
    Vec *self = a;
    Vec d __attribute__((aligned(16)));
    f32 t = e;
    d.x = self->x - b->x;
    d.y = self->y - b->y;
    d.z = self->z - b->z;
    if (t < lbl_8038A8F8) t = -t;
    if (d.y < -t) return 10;
    if (d.y > t) return 11;
    d.y = lbl_8038A8F8;
    if (fn_8015ECE4(&d) > thr) return 1;
    return -1;
}
