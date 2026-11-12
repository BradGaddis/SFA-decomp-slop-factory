#include "types.h"

extern const f32 lbl_80387340;
extern s32 fn_8015F3B0(f32);
extern f64 __fabs(f64);

s32 fn_80031490(s32 *arg0, s32 *arg1, f32 fa, f32 fb, f32 fc) {
    f32 aa;
    f32 bb;
    f32 cc;

    if (fa + fb <= fc) {
        *arg0 = 0;
        *arg1 = 0;
        return -1;
    }
    if ((f32) __fabs(fa - fb) <= fc) {
        *arg0 = 0;
        *arg1 = 0x8000;
        return -1;
    }
    aa = fa * fa;
    bb = fb * fb;
    cc = fc * fc;
    *arg0 = fn_8015F3B0((cc + aa - bb) / (lbl_80387340 * fc * fa));
    *arg1 = fn_8015F3B0((bb + aa - cc) / (lbl_80387340 * fa * fb));
    *arg1 = (u16) (*arg1 + 0x8000);
    return 0;
}
