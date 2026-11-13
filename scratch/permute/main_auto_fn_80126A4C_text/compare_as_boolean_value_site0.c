#include "types.h"
typedef struct { f32 x; f32 y; f32 z; } Vec;
extern volatile const f32 lbl_8038A8F8;
extern f32 fn_8015ECE4(Vec*);
extern s32 fn_80126A4C(Vec* a, Vec* b, f32 thr, f32 e) {
    Vec d __attribute__((aligned(16)));
    f32 t = e;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    if ((t < lbl_8038A8F8) != 0) t = -t;
    if (d.y < -t) return 10;
    if (d.y > t) return 11;
    d.y = lbl_8038A8F8;
    if (fn_8015ECE4(&d) > thr) return 1;
    return -1;
}
