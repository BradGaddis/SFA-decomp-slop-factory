#include "types.h"

extern const double lbl_8038B4F0;
extern const double lbl_8038B4F8;
extern const double lbl_8038B500;
extern const double lbl_8038B508;
extern const double lbl_8038B510;
extern const double lbl_8038B518;
extern const double lbl_8038B520;
extern const double lbl_8038B528;
extern const double lbl_8038B530;

#define __HI(x) (*(int*)&x)
#define __LO(x) (*((int*)&x + 1))

double fn_801FE048(double x, double y)
{
    double a, hz, z, r, qx;
    int ix;

    ix = __HI(x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if (((int)x) == 0)
            return lbl_8038B4F0;
    }
    z = x * x;
    r = z * (lbl_8038B4F8 + z * (lbl_8038B500 + z * (lbl_8038B508 +
        z * (lbl_8038B510 + z * (lbl_8038B518 + lbl_8038B520 * z)))));
    if (ix < 0x3FD33333) {
        return lbl_8038B4F0 - (lbl_8038B528 * z - (z * r - x * y));
    } else {
        if (ix > 0x3fe90000) {
            qx = lbl_8038B530;
        } else {
            __HI(qx) = ix - 0x00200000;
            __LO(qx) = 0;
        }
        hz = lbl_8038B528 * z - qx;
        a = lbl_8038B4F0 - qx;
        return a - (hz - (z * r - x * y));
    }
}
