#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 x, y, z;
} IVec3;

extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;

extern "C" void fn_800FA77C(IVec3 *out, IVec3 *p0, IVec3 *p1, IVec3 *p2, IVec3 *p3, f32 t)
{
    f32 one = lbl_80389C00;
    f32 three = lbl_80389C04;
    f32 u = one - t;
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 tu = three * u;
    f32 tu2 = three * u2;
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    s32 ax = p0->x;
    s32 ay = p0->y;
    s32 az = p0->z;
    s32 bx = p1->x;
    s32 by = p1->y;
    s32 bz = p1->z;
    s32 cx = p2->x;
    s32 cy = p2->y;
    s32 cz = p2->z;
    s32 dx = p3->x;
    s32 dy = p3->y;
    s32 dz = p3->z;
    f32 fax = (f32)ax;
    f32 fay = (f32)ay;
    f32 faz = (f32)az;
    f32 fbx = (f32)bx;
    f32 fby = (f32)by;
    f32 fbz = (f32)bz;
    f32 fcx = (f32)cx;
    f32 fcy = (f32)cy;
    f32 fcz = (f32)cz;
    f32 fdx = (f32)dx;
    f32 fdy = (f32)dy;
    f32 fdz = (f32)dz;

    out->x = (s32)(u3 * fax + tu2 * t * fbx + tu * t2 * fcx + t3 * fdx);
    out->y = (s32)(u3 * fay + tu2 * t * fby + tu * t2 * fcy + t3 * fdy);
    out->z = (s32)(u3 * faz + tu2 * t * fbz + tu * t2 * fcz + t3 * fdz);
}
