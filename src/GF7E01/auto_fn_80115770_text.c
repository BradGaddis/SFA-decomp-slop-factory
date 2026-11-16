#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern f32 lbl_8038A580;
extern f32 lbl_8038A584;
extern f32 lbl_8038A588;
extern f32 lbl_8038A58C;
extern f32 lbl_8038A590;
extern s32 fn_8015F430(void);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32 x, f32 y, f32 z);
extern void fn_8015D484(s32 a);
extern void fn_8015D2A4(s32 a);
extern void fn_8015EAE8(Vec3 *out, Vec3 *in);

static inline s32 scale_angle(s32 t)
{
    f32 x;

    t = t >> 12;
    x = (f32)t;
    if (x > lbl_8038A588) {
        x = x - lbl_8038A584;
    }
    return (s32)(lbl_8038A58C * (x / lbl_8038A590));
}

void fn_80115770(Vec3 *out, Vec3 *in, f32 f)
{
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;

    if (f <= lbl_8038A580) {
        out->x = in->x;
        out->y = in->y;
        out->z = in->z;
        return;
    }
    a1 = scale_angle(fn_8015F430());
    a2 = scale_angle(fn_8015F430());
    b1 = (s32)((f32)a1 * f);
    b2 = (s32)((f32)a2 * f);
    fn_8015D1C4();
    fn_8015D840(in->x, in->y, in->z);
    fn_8015D484(b1);
    fn_8015D2A4(b2);
    fn_8015EAE8(out, in);
}
