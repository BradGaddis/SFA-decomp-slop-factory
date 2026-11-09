#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u32 a, b;
} Pair;

extern f32 lbl_803895A8;
extern f32 lbl_80389628;
extern f32 lbl_80389638;
extern f64 lbl_80389698;

void fn_80089D18(Vec3 *, Vec3 *);
void fn_800D2618(void *, u32, u32, u32);

void fn_800E74B0(u8 *arg0) {
    Vec3 prod;
    Vec3 m;
    Vec3 out;
    Vec3 in;
    Pair local;

    in.x = 0.0f;
    in.y = 60.0f;
    in.z = 0.0f;
    fn_80089D18(&out, &in);
    out.x *= 60.0;
    out.y *= 60.0;
    out.z *= 60.0;
    prod.x = out.x / 2.0f;
    prod.y = out.y / 2.0f;
    prod.z = out.z / 2.0f;
    m = prod;
    local = *(Pair *) (arg0 + 0x3C);
    fn_800D2618(&local, (u32) &m, 1, 0);
}
