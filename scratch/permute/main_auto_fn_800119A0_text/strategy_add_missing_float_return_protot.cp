#include "types.h"

typedef struct VEC_800119A0 {
    f32 x;
    f32 y;
    f32 z;
} VEC_800119A0;

typedef struct MTX_800119A0 {
    f32 m[9];
} MTX_800119A0;

extern "C" void fn_8001295C(f32 *, void *, void *);
extern "C" f32 fn_8015F068(s32);
extern "C" f32 fn_8015EFD0(s32);
extern "C" f32 lbl_80386CA8;

extern "C" f32 fn_800119A0(VEC_800119A0 *arg0, VEC_800119A0 *arg1, void *arg2, void *arg3, s32 arg4) {
    MTX_800119A0 mtx;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 t0;
    f32 t1;
    f32 s;
    s32 h;

    arg0->x = arg0->x - arg1->x;
    arg0->y = arg0->y - arg1->y;
    arg0->z = arg0->z - arg1->z;
    fn_8001295C(mtx.m, arg2, arg3);
    h = arg4 >> 1;
    f30 = arg0->x * mtx.m[8] + arg0->y * mtx.m[1] + arg0->z * mtx.m[2];
    f29 = arg0->x * mtx.m[3] + arg0->y * mtx.m[4] + arg0->z * mtx.m[5];
    f28 = arg0->x * mtx.m[6] + arg0->y * mtx.m[7] + arg0->z * mtx.m[8];
    t0 = fn_8015F068(h);
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    t1 = fn_8015EFD0(h);
    s = (lbl_80386CA8 * t1) / (t0 * -f28);
    arg0->x = f30 * s;
    arg0->y = f29 * s;
    arg0->z = f28;
    return t1;
}
