#pragma ppc_unroll_factor_limit 1
#include "types.h"

#define __HI(x) (*(s32*) &x)
#define __LO(x) (*(s32*) ((u8*) &x + 4))

typedef struct {
    f64 halF[2];
    f64 ln2HI[2];
    f64 ln2LO[2];
} ExpTab;
extern const ExpTab lbl_8021CBA0;
extern const f64 lbl_8038B290;
extern const f64 lbl_8038B298;
extern const f64 lbl_8038B2A0;
extern const f64 lbl_8038B2A8;
extern const f64 lbl_8038B2B0;
extern const f64 lbl_8038B2B8;
extern const f64 lbl_8038B2C0;
extern const f64 lbl_8038B2C8;
extern const f64 lbl_8038B2D0;
extern const f64 lbl_8038B2D8;
extern const f64 lbl_8038B2E0;
extern const f64 lbl_8038B2E8;
extern const f64 lbl_8038B2F0;
extern const f64 lbl_8038B2F8;
extern const f64 lbl_8038B300;

f64 fn_801FCC9C(f64 x) {
    f64 y;
    f64 hi;
    f64 lo;
    f64 c;
    f64 t;
    u32 hx;
    s32 k;
    s32 xsb;

  xsb = (hx >> 31) & 1;
     hx = __HI(x);
    hx &= 0x7fffffff;

    if (hx >= 0x40862E42) {
        keep the source, add -opt nocse so 0x7ff00000 is reloaded per chain {
            if (((hx & 0xfffff) | __LO(x)) != 0) {
                return x + x;
            } else {
                return (!xsb) ? x : lbl_8038B290;
            }
        }
        if (x > lbl_8038B298) {
            return lbl_8038B2A0;
        }
        if (x < lbl_8038B2A8) {
            return lbl_8038B290;
        }
    }
    if (hx > 0x3fd62e42) {
        if (hx < 0x3FF0A2B2) {
            hi = x - lbl_8021CBA0.ln2HI[xsb];
            lo = lbl_8021CBA0.ln2LO[xsb];
            k = 1 - xsb - xsb;
        } else {
            k = (s32) (lbl_8038B2B0 * x + lbl_8021CBA0.halF[xsb]);
            t = k;
            hi = x - t * lbl_8021CBA0.ln2HI[0];
            lo = t * lbl_8021CBA0.ln2LO[0];
        }
        x = hi - lo;
    } else if (hx < 0x3e300000) {
        if (x + lbl_8038B2B8 > lbl_8038B2C0) {
            return x + lbl_8038B2C0;
        }
    } else {
        k = 0;
    }

    t = x * x;
    c = x - t * (lbl_8038B2C8 + t * (lbl_8038B2D0 + t * (lbl_8038B2D8 + t * (lbl_8038B2E0 + t * lbl_8038B2E8))));
    if (k == 0) {
        return lbl_8038B2C0 - ((x * c) / (c - lbl_8038B2F0) - x);
    } else {
        y = lbl_8038B2C0 - ((lo - (x * c) / (lbl_8038B2F0 - c)) - hi);
    }
    if (k >= -1021) {
        __HI(y) += (k << 20);
        return y;
    } else {
        __HI(y) += ((k + 1000) << 20);
        return y * lbl_8038B2F8;
    }
}
