#include "types.h"
typedef struct Vec3 { f32 x, y, z; } Vec3;
extern "C" f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;
extern "C" void fn_800D9760(Vec3 *out, Vec3 *p, f32 t, f32 d) {
    f32 s;
    if (d == lbl_803894F0) { *out = *p; return; }
    if (t <= d) {
        s = t / d;
        Vec3 dlt;
        dlt.x = (f32)(p[1].x - p[0].x);
        dlt.y = (f32)(p[1].y - p[0].y);
        dlt.z = (f32)(p[1].z - p[0].z);
        out->x = p[0].x + dlt.x * s;
        out->y = p[0].y + dlt.y * s;
        out->z = p[0].z + dlt.z * s;
        return;
    }
    s = (t - d) / (lbl_803894F4 - d);
    Vec3 dlt2;
    dlt2.x = (f32)(p[2].x - p[1].x);
    dlt2.y = (f32)(p[2].y - p[1].y);
    dlt2.z = (f32)(p[2].z - p[1].z);
    out->x = p[1].x + dlt2.x * s;
    out->y = p[1].y + dlt2.y * s;
    out->z = p[1].z + dlt2.z * s;
}