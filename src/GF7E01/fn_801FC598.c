#include "types.h"

extern f64 fn_801FFFF0(f64);

extern const f64 lbl_8038B128;
extern const f64 lbl_8038B130;
extern const f64 lbl_8038B138;
extern const f64 lbl_8038B140;
extern const f64 lbl_8038B148;
extern const f64 lbl_8038B150;
extern const f64 lbl_8038B158;
extern const f64 lbl_8038B160;
extern const f64 lbl_8038B168;
extern const f64 lbl_8038B170;
extern const f64 lbl_8038B178;
extern const f64 lbl_8038B180;
extern const f64 lbl_8038B188;
extern const f64 lbl_8038B190;
extern const f64 lbl_8038B198;
extern const f64 lbl_8038B1A0;
extern const f64 lbl_8038B1A8;
__declspec(section ".data") extern f32 lbl_80385AA8;

typedef union {
    f64 d;
    u32 w[2];
} Dbl;

f64 fn_801FC598(f64 x) {
    Dbl v;
    Dbl u;
    f64 z;
    f64 s;
    s32 hi;
    s32 hx;
    s32 lx;

    u.d = x;
    hi = u.w[0];
    hx = hi & 0x7FFFFFFF;
    if (hx >= 0x3FF00000) {
        lx = u.w[1];
        if (((hx - 0x3FF00000) | lx) == 0) {
            return (hi > 0) ? lbl_8038B128 : lbl_8038B130;
        }
        return lbl_80385AA8;
    }
    if (hx < 0x3FE00000) {
        if (hx <= 0x3C600000) {
            return lbl_8038B138;
        }
        z = x * x;
        return lbl_8038B138 -
               (x - (lbl_8038B140 -
                     x * ((z * (lbl_8038B148 + z * (lbl_8038B150 + z * (lbl_8038B158 + z * (lbl_8038B160 + z * (lbl_8038B168 + lbl_8038B170 * z)))))) /
                          (lbl_8038B178 + z * (lbl_8038B180 + z * (lbl_8038B188 + z * (lbl_8038B190 + lbl_8038B198 * z)))))));
    }
    if (hi < 0) {
        z = lbl_8038B1A0 * (lbl_8038B178 + x);
        s = fn_801FFFF0(z);
        return lbl_8038B130 -
               lbl_8038B1A8 * (s +
                      ((((z * (lbl_8038B148 + z * (lbl_8038B150 + z * (lbl_8038B158 + z * (lbl_8038B160 + z * (lbl_8038B168 + lbl_8038B170 * z)))))) /
                             (lbl_8038B178 + z * (lbl_8038B180 + z * (lbl_8038B188 + z * (lbl_8038B190 + lbl_8038B198 * z))))) * s) -
                       lbl_8038B140));
    }
    z = lbl_8038B1A0 * (lbl_8038B178 - x);
    s = fn_801FFFF0(z);
    v.d = s;
    v.w[1] = 0;
    s = v.d;
    return lbl_8038B1A8 * (s +
                  (s * ((z * (lbl_8038B148 + z * (lbl_8038B150 + z * (lbl_8038B158 + z * (lbl_8038B160 + z * (lbl_8038B168 + lbl_8038B170 * z)))))) /
                       (lbl_8038B178 + z * (lbl_8038B180 + z * (lbl_8038B188 + z * (lbl_8038B190 + lbl_8038B198 * z))))) +
                  (z - s * s) / (s + s)));
}
