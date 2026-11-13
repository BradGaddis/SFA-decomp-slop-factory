#include "types.h"

extern const f32 lbl_80389BE0;
extern f32 lbl_80389BE4;
extern const f64 lbl_80389BE8;

s32 fn_80015AB8(u32);
void fn_8001295C(void *, void *, u32);
u32 fn_800131C4(void *, void *, void *);

u32 fn_800F964C(f32 * __restrict arg0, f32 * __restrict arg1, f32 farg0, f32 farg1) {
    f32 *self = arg0;
    s16 sp[4];
    f32 v[3];
    f32 out[3];
    u8 buf[0x28];
    u32 ret;
    s32 t;
    f32 q;

    t = fn_80015AB8(0);
    q = (f32) (t % 100 + 1) / lbl_80389BE0;
    v[2] = (farg1 - farg0) * q + farg0;
    v[0] = v[1] = lbl_80389BE4;
    sp[1] = fn_80015AB8(0);
    sp[0] = fn_80015AB8(0);
    sp[2] = 0;
    fn_8001295C(buf, sp, 4);
    ret = fn_800131C4(out, v, buf);
    arg1[0] = self[0] + out[0];
    arg1[1] = self[1] + out[1];
    arg1[2] = self[2] + out[2];
    return ret;
}
