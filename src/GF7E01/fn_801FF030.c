#include "types.h"
extern f64 __fabs(f64);

extern const f64 lbl_8021CDE8[];
extern const f64 lbl_8038B5B0;
extern const f64 lbl_8038B5B8;
extern const f64 lbl_8038B5C0;
extern const f64 lbl_8038B5C8;
extern const f64 lbl_8038B5D0;
extern const f64 lbl_8038B5D8;

#define __HI(x) (*(s32 *)&(x))
#define __LO(x) (*(s32 *)((u8 *)&(x) + 4))

f64 fn_801FF030(f64 x, f64 y, s32 iy) {
    f64 z;
    f64 r;
    f64 v;
    f64 w;
    f64 s;
    s32 ix;
    s32 hx;
    f64 a;
    f64 t;

    hx = __HI(x);
    ix = hx & 0x7FFFFFFF;
    if (ix < 0x3E300000) {
        if ((s32) x == 0) {
            if (((ix | __LO(x)) | (iy + 1)) == 0) {
                { f64 ax = __fabs(x); return lbl_8038B5B0 / ax; }
            } else {
                if (iy == 1) {
                    return x;
                } else {
                    return lbl_8038B5B8 / x;
                }
            }
        }
    }
    if (ix >= 0x3FE59428) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = lbl_8038B5C0 - x;
        w = lbl_8038B5C8 - y;
        x = z + w;
        y = lbl_8038B5D0;
    }
    z = x * x;
    w = z * z;
    r = lbl_8021CDE8[1] + w * (lbl_8021CDE8[3] + w * (lbl_8021CDE8[5] + w * (lbl_8021CDE8[7] + w * (lbl_8021CDE8[9] + w * lbl_8021CDE8[11]))));
    v = z * (lbl_8021CDE8[2] + w * (lbl_8021CDE8[4] + w * (lbl_8021CDE8[6] + w * (lbl_8021CDE8[8] + w * (lbl_8021CDE8[10] + w * lbl_8021CDE8[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += lbl_8021CDE8[0] * s;
    w = x + r;
    if (ix >= 0x3FE59428) {
        v = (f64) iy;
        return (f64) (1 - ((hx >> 30) & 2)) * (v - lbl_8038B5D8 * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) {
        return w;
    } else {
        z = w;
        __LO(z) = 0;
        v = r - (z - x);
        t = a = lbl_8038B5B8 / w;
        __LO(t) = 0;
        s = lbl_8038B5B0 + t * z;
        return t + a * (s + t * v);
    }
}
