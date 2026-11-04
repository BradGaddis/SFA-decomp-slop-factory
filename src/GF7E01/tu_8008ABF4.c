#include "types.h"

M2C_UNK fn_8016255C(s16, f32, f32);
M2C_UNK fn_801625C0(f32, f32, f32);
M2C_UNK fn_80013454(u8 *, M2C_UNK, u8 *);
extern s16 lbl_80385EDC;
extern f32 lbl_803884B8;
extern f32 lbl_803884BC;
extern u32 lbl_80385190;

void fn_8008ABF4(M2C_UNK arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 buf[0x18];
    f32 t;

    fn_80013454(buf, arg0, (u8 *) lbl_80385190 + 0x5C);
    if (farg3 > lbl_803884B8) {
        t = -*(f32 *) (buf + 8) * __fres(farg3);
        if (t < lbl_803884B8) {
            t = lbl_803884B8;
        }
    } else {
        t = lbl_803884B8;
    }
    fn_8016255C(0, lbl_803884B8, t);
    fn_801625C0(farg0, farg1, farg2);
}

void fn_8008ACC0(f32 farg0, f32 farg1, f32 farg2) {
    fn_8016255C(lbl_80385EDC, lbl_803884B8, lbl_803884BC);
    fn_801625C0(farg0, farg1, farg2);
}
