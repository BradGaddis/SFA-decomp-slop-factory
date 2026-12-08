#include "types.h"

#define __HI(x) (*(s32*) &x)
#define __LO(x) (*(s32*) ((u8*) &x + 4))

extern f64 atan(f64 x);

extern const f64 lbl_8038B238;
extern const f64 lbl_8038B240;
extern const f64 lbl_8038B248;
extern const f64 lbl_8038B250;
extern const f64 lbl_8038B258;
extern const f64 lbl_8038B260;
extern const f64 lbl_8038B268;
extern const f64 lbl_8038B270;
extern const f64 lbl_8038B278;
extern const f64 lbl_8038B280;
extern const f64 lbl_8038B288;

f64 fn_801FCA0C(f64 y, f64 x) {
    s32 hx;
    s32 hy;
    u32 ix;
    u32 iy;
    u32 lx;
    u32 ly;
    s32 k;
    s32 m;
    f64 z;

    hx = __HI(x);
    lx = __LO(x);
    hy = __HI(y);
    ly = __LO(y);
    ix = hx & 0x7FFFFFFF;
    iy = hy & 0x7FFFFFFF;

    if (((ix | ((lx | -lx) >> 31)) > 0x7FF00000)
        || ((iy | ((ly | -ly) >> 31)) > 0x7FF00000)) {
        return x + y;
    }
    if (((hx - 0x3FF00000) | (s32) lx) == 0) {
        return atan(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return lbl_8038B238;
        case 3:
            return lbl_8038B240;
        }
    }
    if ((ix | lx) == 0) {
        return (hy < 0) ? lbl_8038B248 : lbl_8038B250;
    }
    if (ix == 0x7FF00000) {
        if (iy == 0x7FF00000) {
            switch (m) {
            case 0:
                return lbl_8038B258;
            case 1:
                return lbl_8038B260;
            case 2:
                return lbl_8038B268;
            case 3:
                return lbl_8038B270;
            }
        } else {
            switch (m) {
            case 0:
                return lbl_8038B278;
            case 1:
                return lbl_8038B280;
            case 2:
                return lbl_8038B238;
            case 3:
                return lbl_8038B240;
            }
        }
    }
    if (iy == 0x7FF00000) {
        return (hy < 0) ? lbl_8038B248 : lbl_8038B250;
    }
    k = ((s32) (iy - ix)) >> 20;
    if (k > 60) {
        z = lbl_8038B250;
    } else if (hx < 0 && k < -60) {
        z = lbl_8038B278;
    } else {
        z = atan(__fabs(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        __HI(z) ^= 0x80000000;
        return z;
    case 2:
        return lbl_8038B238 - (z - lbl_8038B288);
    default:
        return (z - lbl_8038B288) - lbl_8038B238;
    }
}
