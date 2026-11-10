#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u32 a, b;
} Pair;

extern const f32 lbl_803895A8;
extern const f32 lbl_80389638;
extern const f32 lbl_80389670;
extern f64 lbl_80389698;

void fn_80089D18(Vec3 *, Vec3 *);
void fn_800D2618(void *, u32, u32, u32);

void fn_800E5D70(u8 *arg0) {
    Vec3 prod;
    Vec3 m;
    Vec3 out;
    Vec3 in;
    Pair local2;
    Pair local;

    if (*(u32 *)(arg0 + 0x3C) == 0) {
        return;
    }
    in.x = lbl_803895A8;
    in.y = lbl_80389638;
    in.z = lbl_803895A8;
    fn_80089D18(&out, &in);
    out.x *= lbl_80389698;
    out.y *= lbl_80389698;
    out.z *= lbl_80389698;
    prod.x = out.x * lbl_80389670;
    prod.y = out.y * lbl_80389670;
    prod.z = out.z * lbl_80389670;
    m = prod;
    local = *(Pair *)(arg0 + 0x40);
    fn_800D2618(&local, (u32)&m, 1, 0);
    local2 = *(Pair *)(arg0 + 0x48);
    fn_800D2618(&local2, (u32)(void *)&m, 1, 0);
}
