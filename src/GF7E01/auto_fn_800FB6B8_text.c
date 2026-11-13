#include "types.h"

extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C48;
extern void fn_8016F89C(f32 *p);

void fn_800FB6B8(f32 * __restrict p, s32 a, s32 n, f32 s) {
    f32 *self = p;
    f32 c;

    c = self[8];
    if (a == -1) {
        while (n > 0) {
            f32 t = lbl_80389C48 * self[6];
            self[4] = t + lbl_80389BE4;
            self[5] = lbl_80389BE4;
            fn_8016F89C(self);
            n -= 1;
            self[0] = self[0] - s * c;
        }
    } else {
        while (n > 0) {
            f32 t = (f32) (a % 10) * self[6];
            self[4] = lbl_80389BE4 + t;
            self[5] = lbl_80389BE4;
            fn_8016F89C(self);
            n -= 1;
            self[0] = self[0] - s * c;
            a /= 10;
        }
    }
}
