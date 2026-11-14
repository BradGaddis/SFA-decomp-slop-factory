#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern "C" f32 lbl_80388448;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_8038844C;
extern "C" f32 lbl_80388450;

typedef struct {
    u8 pad00[0x38];
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x10];
    s16 s5C;
    u8 pad5E[0x126];
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
} Obj;

extern "C" void fn_80089A30(Obj *o) {
    f32 zero = lbl_80388448;
    if (o->f194 > zero) {
        f32 k = lbl_80385B00;
        if (o->f194 > k) {
            f32 inv = k * __fres(o->f194);
            f32 a = o->f190;
f32 c = o->f184;
             f32 b = o->f188;
            f32 d = o->f18C;
            f32 e = o->f48;
            f32 f = o->f3C;
            f32 g = o->f38;
            f32 h = o->f40;
            f32 t0 = e * f;
            f32 t1 = e * g;
            f32 t2 = e * h;
            f32 v0 = b * a;
            f32 v1 = c * a;
            f32 v2 = d * a;
            v0 = v0 - t0;
            v1 = v1 - t1;
            v2 = v2 - t2;
            f32 n0 = v0 * inv + t0;
            f32 n1 = v1 * inv + t1;
            f32 n2 = v2 * inv + t2;
            f32 len = n2 * n2 + (n1 * n1 + n0 * n0);
            if (len > zero) {
                f32 s = __frsqrte(len);
                len = len * s;
                n1 = n1 * s;
                n0 = n0 * s;
                n2 = n2 * s;
            } else {
                n1 = zero;
                n2 = lbl_8038844C;
                n0 = zero;
            }
            o->f38 = n1;
            o->f3C = n0;
            o->f40 = n2;
            o->f48 = len;
            o->f194 = o->f194 - lbl_80385B00;
        } else {
            o->f38 = o->f184;
            o->f3C = o->f188;
            o->f40 = o->f18C;
            o->f48 = o->f190;
            o->f194 = zero;
        }
    }
    o->s5C = (s16)(s32)((f32)o->s5C + lbl_80388450 * lbl_80385B00);
}
