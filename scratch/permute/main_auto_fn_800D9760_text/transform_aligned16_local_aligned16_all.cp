#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct { f32 x; f32 y; f32 z; } Vec3;

extern "C" f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;

extern "C" void fn_800D9760(Vec3 *out, Vec3 *pts, f32 a, f32 b) {
    if (lbl_803894F0 == b) {
        *(u32 *)out = *(u32 *)pts;
        *(u32 *)((u8 *)out + 4) = *(u32 *)((u8 *)pts + 4);
        *(u32 *)((u8 *)out + 8) = *(u32 *)((u8 *)pts + 8);
        return;
    }
    if ((a <= b) != 0) {
        f32 t = a / b;
        Vec3 __attribute__((aligned(16))) d;
        d.x = pts[1].x - pts[0].x;
        d.y = pts[1].y - pts[0].y;
        d.z = pts[1].z - pts[0].z;
        out->x = pts[0].x + d.x * t;
        out->y = pts[0].y + d.y * t;
        out->z = pts[0].z + d.z * t;
    } else {
        f32 t = (a - b) / (lbl_803894F4 - b);
        Vec3 __attribute__((aligned(16))) d;
        d.x = pts[2].x - pts[1].x;
        d.y = pts[2].y - pts[1].y;
        d.z = pts[2].z - pts[1].z;
        out->x = pts[1].x + d.x * t;
        out->y = pts[1].y + d.y * t;
        out->z = pts[1].z + d.z * t;
    }
}
