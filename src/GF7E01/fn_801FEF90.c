#include "types.h"

extern const f64 lbl_8038B578;
extern const f64 lbl_8038B580;
extern const f64 lbl_8038B588;
extern const f64 lbl_8038B590;
extern const f64 lbl_8038B598;
extern const f64 lbl_8038B5A0;
extern const f64 lbl_8038B5A8;

double fn_801FEF90(f64 x, f64 y, s32 iy) {
    f64 z;
    f64 v;
    f64 r;
    s32 ix;

    ix = *(s32 *)&x & 0x7FFFFFFF;
    if (ix < 0x3E400000) {
        if ((s32)x == 0) {
            return x;
        }
    }
    z = x * x;
    v = z * x;
    r = lbl_8038B578 + z * (lbl_8038B580 + z * (lbl_8038B588 + z * (lbl_8038B590 + lbl_8038B598 * z)));
    if (iy == 0) {
        return x + v * (lbl_8038B5A0 + z * r);
    }
    return x - ((z * (lbl_8038B5A8 * y - v * r) - y) - lbl_8038B5A0 * v);
}
