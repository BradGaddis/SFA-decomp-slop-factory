#include "types.h"

extern const f32 lbl_80389BE4;
extern f32 lbl_80389C48;
extern void fn_8016F89C(f32 *p);

void fn_800FB6B8(f32 *p, s32 a, s32 n, f32 s)
{
    if (a == -1) {
        f32 d = s * p[8];
        while (n > 0) {
            p[4] = lbl_80389C48 * p[6] + lbl_80389BE4;
            p[5] = lbl_80389BE4;
            fn_8016F89C(p);
            n -= 1;
            p[0] = p[0] - d;
        }
    } else {
        f32 d = s * p[8];
        while (n > 0) {
            p[4] = lbl_80389BE4 + (f32) (a % 10) * p[6];
            p[5] = lbl_80389BE4;
            fn_8016F89C(p);
            n -= 1;
            p[0] = p[0] - d;
            a /= 10;
        }
    }
}
