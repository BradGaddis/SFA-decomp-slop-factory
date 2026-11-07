#define fn_800F9A6C__FP4Vec3PUcPvi fn_800F9A6C
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern "C" {
extern "C" void fn_80011C68(f32 *, void *);
extern "C" void fn_80013454(Vec3 *, const Vec3 *, const f32 *);
}

void fn_800F9A6C(Vec3 *a0, u8 *a1, void *a2, s32 a3) {
    f32 v20[12];
    Vec3 res;
    Vec3 in;

    in = *a0;
    fn_80011C68(v20, a2);
    fn_80013454(&res, &in, (const f32 *)(a1 + a3 * 0x30 + 0x708));
    fn_80013454(&res, &res, v20);
    *a0 = res;
}
