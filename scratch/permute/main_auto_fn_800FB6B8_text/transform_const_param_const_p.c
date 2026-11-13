#include "types.h"

extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C48;
extern void fn_8016F89C(f32 *p);

void fn_800FB6B8(f32 const *p, s32 a, s32 n, f32 s)
{
    f32 d;
    f32 c;

    c = p[8];
    if (a == -1) {
        d = s * c;
        while (n > 0) {
            f32 t = lbl_80389C48 * p[6];
            p[4] = t + lbl_80389BE4;
            p[5] = lbl_80389BE4;
            fn_8016F89C(p);
            n -= 1;
            p[0] = p[0] - d;
        }
    } else {
        d = s * c;
        while (n > 0) {
            f32 t = (f32) (a % 10) * p[6];
            p[4] = lbl_80389BE4 + t;
            p[5] = lbl_80389BE4;
            fn_8016F89C(p);
            n -= 1;
            p[0] = p[0] - d;
            a /= 10;
        }
    }
}
