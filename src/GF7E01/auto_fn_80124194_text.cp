#define fn_80124194__FP4Vec3P4Vec3P4Vec3Pi fn_80124194
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern "C" {
extern "C" void fn_8001295C(f32 *, s16 *, s32);
extern "C" void fn_800131C4(Vec3 *, Vec3 *, f32 *);
}

void fn_80124194(Vec3 *a0, Vec3 *a1, Vec3 *a2, s32 *a3) {
    s16 hbuf[3];
    Vec3 v;
    f32 rot[9];

    hbuf[0] = (s16)a3[0];
    hbuf[1] = (s16)a3[1];
    hbuf[2] = (s16)a3[2];
    fn_8001295C(rot, hbuf, 4);
    v.x = a1->x;
    v.y = a1->y;
    v.z = a1->z;
    fn_800131C4(&v, &v, rot);
    a0->x = v.x + a2->x;
    a0->y = v.y + a2->y;
    a0->z = v.z + a2->z;
}
