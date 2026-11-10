#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

extern const f32 lbl_8038A804;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A7E8;
extern void fn_80162610(s32);
extern void fn_8001DA20(s32, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8016255C(s32, f32, f32);
extern void fn_801625C0(f32, f32, f32);

void fn_8012427C(f32 *arg0, Vec *arg1) {
    Vec v __attribute__((aligned(16)));
    f32 t;
    f32 d;

    fn_80162610(1);
    t = (lbl_8038A804 * *arg0) + lbl_8038A804;
    fn_8001DA20(0, &v);
    v.x = arg1->x - v.x;
    v.y = arg1->y - v.y;
    v.z = arg1->z - v.z;
    if (fn_8015ECE4(&v) < lbl_8038A80C) {
        d = -fn_8015ECE4(&v);
    } else {
        d = fn_8015ECE4(&v);
    }
    fn_8016255C(0, lbl_8038A80C, lbl_8038A7E8 * d);
    fn_801625C0(t, t, t);
}
