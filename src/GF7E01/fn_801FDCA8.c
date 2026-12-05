#include "types.h"

extern s32 fn_801FE13C(f64 *tx, f64 *y, s32 e0, s32 nx, s32 prec, const s32 *ipio2);
extern const s32 lbl_8021CD18[];
extern const s32 lbl_8021CC10[];

extern const f64 lbl_8038B498;
extern const f64 lbl_8038B4A0;
extern const f64 lbl_8038B4A8;
extern const f64 lbl_8038B4B0;
extern const f64 lbl_8038B4B8;
extern const f64 lbl_8038B4C0;
extern const f64 lbl_8038B4C8;
extern const f64 lbl_8038B4D0;
extern const f64 lbl_8038B4D8;
extern const f64 lbl_8038B4E0;

#define __HI(x) (*(s32 *)&(x))
#define __LO(x) (*((s32 *)&(x) + 1))

s32 fn_801FDCA8(f64 x, f64 *y) {
    f64 z, w, t, r, fn;
    f64 tx[3];
    s32 e0, i, j, n, ix, hx;
    s32 low;

    hx = __HI(x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        y[0] = x;
        y[1] = lbl_8038B498;
        return 0;
    }
    if (ix < 0x4002d97c) {
        if (hx > 0) {
            z = x - lbl_8038B4A0;
            if (ix != 0x3ff921fb) {
                y[0] = z - lbl_8038B4A8;
                y[1] = (z - y[0]) - lbl_8038B4A8;
            } else {
                z -= lbl_8038B4B0;
                y[0] = z - lbl_8038B4B8;
                y[1] = (z - y[0]) - lbl_8038B4B8;
            }
            return 1;
        } else {
            z = lbl_8038B4A0 + x;
            if (ix != 0x3ff921fb) {
                y[0] = lbl_8038B4A8 + z;
                y[1] = lbl_8038B4A8 + (z - y[0]);
            } else {
                z += lbl_8038B4B0;
                y[0] = lbl_8038B4B8 + z;
                y[1] = lbl_8038B4B8 + (z - y[0]);
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) {
        t = __fabs(x);
        n = (s32)(lbl_8038B4C8 * t + lbl_8038B4C0);
        fn = (f64)n;
        r = t - lbl_8038B4A0 * fn;
        w = lbl_8038B4A8 * fn;
        if (n < 32 && ix != lbl_8021CD18[n - 1]) {
            y[0] = r - w;
        } else {
            j = ix >> 20;
            y[0] = r - w;
            i = j - ((__HI(y[0]) >> 20) & 0x7ff);
            if (i > 16) {
                t = r;
                w = lbl_8038B4B0 * fn;
                r = t - w;
                w = lbl_8038B4B8 * fn - ((t - r) - w);
                y[0] = r - w;
                i = j - ((__HI(y[0]) >> 20) & 0x7ff);
                if (i > 49) {
                    t = r;
                    w = lbl_8038B4D0 * fn;
                    r = t - w;
                    w = lbl_8038B4D8 * fn - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else {
            return n;
        }
    }
    if (ix >= 0x7ff00000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    low = __LO(x);
    __LO(z) = low;
    e0 = (ix >> 20) - 1046;
    __HI(z) = ix - (e0 << 20);
    tx[0] = (f64)((s32)(z));
    z = lbl_8038B4E0 * (z - tx[0]);
    tx[1] = (f64)((s32)(z));
    z = lbl_8038B4E0 * (z - tx[1]);
    tx[2] = z;
    n = 3;
    while (lbl_8038B498 == tx[n - 1]) {
        n--;
    }
    i = fn_801FE13C(tx, y, e0, n, 2, lbl_8021CC10);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -i;
    }
    return i;
}
