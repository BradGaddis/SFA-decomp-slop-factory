#include "types.h"
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;

s32 fn_800E1184(u8 *arg0, f32 farg0, f32 farg1) {
    f32 a;
    f32 b;
    if (lbl_803894F0 == farg1) {
        return arg0[0];
    }
    if (farg0 <= farg1) {
        a = (f32)(arg0[1] - arg0[0]);
        b = (f32)arg0[0];
        return (s32)((farg0 / farg1) * a + b);
    }
    a = (f32)(arg0[2] - arg0[1]);
    b = (f32)arg0[1];
    return (s32)(((farg0 - farg1) / (lbl_803894F4 - farg1)) * a + b);
}
