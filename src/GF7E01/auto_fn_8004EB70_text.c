#include "types.h"
typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { f32 unk0; f32 unk4; f32 unk8; f32 unkC; f32 unk10; } Unk8005751C;
extern Unk8005751C* fn_8005751C(void);
extern s32 fn_8006F280(Vec3*, s32);
s32 fn_8004EB70(Vec3* p) {
    f32 t = fn_8005751C()->unk8;
    u32 hit;
    if (p->x * p->x + p->z * p->z > fn_8005751C()->unk8 * t || fn_8006F280(p, 0) < 0) hit = 1;
    else hit = 0;
    if (hit || p->y > fn_8005751C()->unkC || p->y < fn_8005751C()->unk10) return 1;
    return 0;
}
