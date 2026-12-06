#include "types.h"

#define __HI(x) (*(s32*) &x)
#define __LO(x) (*(s32*) ((u8*) &x + 4))

typedef struct {
    f64 hi[4];
    f64 lo[4];
    f64 t[11];
} AtanTab;

extern const AtanTab lbl_8021CE50;
extern const f64 lbl_8038B5E8;
extern const f64 lbl_8038B5F0;
extern const f64 lbl_8038B5F8;
extern const f64 lbl_8038B600;
extern const f64 lbl_8038B608;

f64 fn_801FF244(f64 x) {
    f64 z;
    f64 w;
    f64 s1;
    f64 s2;
    s32 hx;
    s32 ix;
    s32 id;
    const AtanTab *tab;
    const f64 *ph;
    const f64 *pl;
    const f64 *pa;

    tab = &lbl_8021CE50;
    hx = __HI(x);
    ix = hx & 0x7FFFFFFF;
    if (ix >= 0x44100000) {
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && __LO(x) != 0)) {
            return x + x;
        }
        if (hx > 0) {
            ph = tab->hi;
            pl = tab->lo;
            return ph[3] + pl[3];
        } else {
            ph = tab->hi;
            pl = tab->lo;
            return -ph[3] - pl[3];
        }
    }
    if (ix < 0x3FDC0000) {
        if (ix < 0x3E200000) {
            if (lbl_8038B5E8 + x > lbl_8038B5F0) {
                return x;
            }
        }
        id = -1;
    } else {
        x = __fabs(x);
        if (ix < 0x3FF30000) {
            if (ix < 0x3FE60000) {
                id = 0;
                x = (lbl_8038B5F8 * x - lbl_8038B5F0) / (lbl_8038B5F8 + x);
            } else {
                id = 1;
                x = (x - lbl_8038B5F0) / (x + lbl_8038B5F0);
            }
        } else {
            if (ix < 0x40038000) {
                id = 2;
                x = (x - lbl_8038B600) / (lbl_8038B5F0 + lbl_8038B600 * x);
            } else {
                id = 3;
                x = lbl_8038B608 / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    pa = tab->t;
    s1 = z * (pa[0] + w * (pa[2] + w * (pa[4] + w * (pa[6] + w * (pa[8] + w * pa[10])))));
    s2 = w * (pa[1] + w * (pa[3] + w * (pa[5] + w * (pa[7] + w * pa[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    }
    ph = tab->hi;
    pl = tab->lo;
    z = ph[id] - ((x * (s1 + s2) - pl[id]) - x);
    return (hx < 0) ? -z : z;
}
