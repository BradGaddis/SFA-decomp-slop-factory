#include "types.h"

extern f64 fn_801FFFF0(f64 x);
extern f32 lbl_80385AA8[];
extern f64 lbl_8038B1B0;
extern f64 lbl_8038B1B8;
extern f64 lbl_8038B1C0;
extern f64 lbl_8038B1C8;
extern f64 lbl_8038B1D0;
extern f64 lbl_8038B1D8;
extern f64 lbl_8038B1E0;
extern f64 lbl_8038B1E8;
extern f64 lbl_8038B1F0;
extern f64 lbl_8038B1F8;
extern f64 lbl_8038B200;
extern f64 lbl_8038B208;
extern f64 lbl_8038B210;
extern f64 lbl_8038B218;
extern f64 lbl_8038B220;
extern f64 lbl_8038B228;
extern f64 lbl_8038B230;

#define HIW(v) (((s32 *)&(v))[0])
#define LOW(v) (((s32 *)&(v))[1])

f64 fn_801FC7D4(f64 x)
{
    s32 hx;
    s32 ix;
    f64 t, w, p, q, c, r, s;

    hx = HIW(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) {
        if (((ix - 0x3ff00000) | (u32)LOW(x)) == 0) {
            return lbl_8038B1B0 * x + lbl_8038B1B8 * x;
        }
        return lbl_80385AA8[0];
    }
    if (ix < 0x3fe00000) {
        if (ix < 0x3e400000) {
            if (lbl_8038B1C0 + x > lbl_8038B1C8) {
                return x;
            }
        } else {
            t = x * x;
        }
        p = t * (lbl_8038B1D0 + t * (lbl_8038B1D8 + t * (lbl_8038B1E0 + t * (lbl_8038B1E8 + t * (lbl_8038B1F0 + lbl_8038B1F8 * t)))));
        q = lbl_8038B1C8 + t * (lbl_8038B200 + t * (lbl_8038B208 + t * (lbl_8038B210 + lbl_8038B218 * t)));
        w = p / q;
        return x + x * w;
    }
    w = lbl_8038B1C8 - __fabs(x);
    t = lbl_8038B220 * w;
    p = t * (lbl_8038B1D0 + t * (lbl_8038B1D8 + t * (lbl_8038B1E0 + t * (lbl_8038B1E8 + t * (lbl_8038B1F0 + lbl_8038B1F8 * t)))));
    q = lbl_8038B1C8 + t * (lbl_8038B200 + t * (lbl_8038B208 + t * (lbl_8038B210 + lbl_8038B218 * t)));
    s = fn_801FFFF0(t);
    if (ix >= 0x3fef3333) {
        w = p / q;
        t = lbl_8038B1B0 - (lbl_8038B228 * (s + s * w) - lbl_8038B1B8);
    } else {
        w = s;
        LOW(w) = 0;
        c = (t - w * w) / (s + w);
        r = p / q;
        p = lbl_8038B228 * s * r - (lbl_8038B1B8 - lbl_8038B228 * c);
        q = lbl_8038B230 - lbl_8038B228 * w;
        t = lbl_8038B230 - (p - q);
    }
    if (hx > 0) {
        return t;
    }
    return -t;
}
