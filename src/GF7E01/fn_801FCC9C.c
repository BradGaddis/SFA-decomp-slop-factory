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
    s32 hw;
    const ExpTab *tab;
    const f64 *ph;
    const f64 *pl;
    const f64 *pf;

    tab = &lbl_8021CBA0;
    hw = __HI(x);
    hx = hw & 0x7fffffff;
    xsb = (hw >> 31) & 1;

    if (hx >= 0x40862E42) {
        if (hx >= 0x7ff00000) {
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
        if ((hx < 0x3FF0A2B2) != 0) {
            ph = tab->ln2HI;
            pl = tab->ln2LO;
            hi = x - ph[xsb];
            lo = pl[xsb];
            k = 1 - xsb - xsb;
        } else {
            pf = tab->halF;
            k = (s32) (lbl_8038B2B0 * x + pf[xsb]);
            t = k;
            hi = x - t * tab->ln2HI[0];
            lo = t * tab->ln2LO[0];
        }
        x = hi - lo;
    } else if (hx < 0x3e300000) {
        if (lbl_8038B2B8 + x > lbl_8038B2C0) {
            return lbl_8038B2C0 + x;
        }
    } else {
        k = 0;
    }

    t = x * x;
    c = x - t * (lbl_8038B2C8 + t * (lbl_8038B2D0 + t * (lbl_8038B2D8 + t * (lbl_8038B2E0 + lbl_8038B2E8 * t))));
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
        return lbl_8038B2F8 * y;
    }
}
