#define fn_800F98F0__FP4Vec3P3Out fn_800F98F0
#define fn_800F98F0__FP4Vec3P3Out fn_800F98F0
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Out;

extern f32 lbl_80389BE4;
extern f32 lbl_80389BF8;
extern f32 lbl_80389BFC;
extern u8 lbl_802158D8[];
extern void OSReport(const char *fmt, ...);
extern f32 fn_8015ECE4(Vec3 *v);
extern void fn_8015E904(Vec3 *a, Vec3 *b);
extern s32 fn_8015F1BC(f32 x, f32 z);
extern s32 fn_8015F33C(f32 y);

void fn_800F98F0(Vec3 *v, Out *o) {
    Vec3 t __attribute__((aligned(16)));
    u32 n;

    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    if (fn_8015ECE4(&t) == 0.0f) {
        OSReport((const char *) lbl_802158D8);
        return;
    }
    fn_8015E904(&t, &t);
    n = (u16) fn_8015F1BC(t.x, t.z);
    if (-0.000015f < t.x && t.x < 0.000015f && t.z >= 0.0f) {
        n = 0;
    } else if (-0.000015f < t.x && t.x < 0.000015f && t.z < 0.0f) {
        n = 0x8000;
    } else if (-0.000015f < t.z && t.z < 0.000015f && t.x >= 0.0f) {
        n = 0x4000;
    } else if (-0.000015f < t.z && t.z < 0.000015f && t.x < 0.0f) {
        n = 0xC000;
    }
    o->unk4 = n;
    o->unk8 = 0;
    o->unk0 = (u16) fn_8015F33C(t.y);
}
