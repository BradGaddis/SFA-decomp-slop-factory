#include "types.h"

extern void *lbl_80385190;
extern f32 lbl_80385DD4;
extern const f32 lbl_80385DD8;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387E14;
extern f32 lbl_80387E18;
extern const f32 lbl_80387E48;
extern f64 lbl_80387E50;

u32 fn_80070B80(f32 farg0) {
    f32 var_f0;
    u32 b0;

    var_f0 = lbl_80387DEC;
    if (farg0 < var_f0) {

    } else {
        ((s32)0);
        if (farg0 == lbl_80387DE8) {

        } else {
            ((s32)0);
            if (farg0 == lbl_80387E14) {
                var_f0 = lbl_80387E18 * (lbl_80387DE8 - farg0);
            } else {
                var_f0 = lbl_80387DE8;
            }
        }
    }
    return M2C_BITWISE(u32, var_f0);
}

u32 fn_80070BD0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f3;
    f32 var_f5;
    f64 var_f1;

    var_f3 = lbl_80385DD4 * farg1;
    if (farg1 > lbl_80387DE8) {
        var_f3 += lbl_80385DD8;
    }
    var_f5 = lbl_80387DEC;
    ((s32)0);
    if (var_f3 == var_f5) {

    } else {
        temp_f6 = var_f3 + farg0;
        temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 4) - M2C_FIELD(lbl_80385190, f32 *, 0x54);
        temp_f4 = *((u8 *)0) - M2C_FIELD(lbl_80385190, f32 *, 0x50);
        temp_f2 = M2C_FIELD(((u8 *)0), f32 *, 8) - M2C_FIELD(lbl_80385190, f32 *, 0x58);
        temp_f1 = (temp_f2 * temp_f2) + ((temp_f4 * temp_f4) + (temp_f7 * temp_f7));
        if (temp_f1 > (temp_f6 * temp_f6)) {
            var_f5 = lbl_80387E48;
        } else {
            if (var_f5 == temp_f1) {
                var_f1 = lbl_80387E50;
            } else {
                var_f1 = (f64) temp_f1 * __frsqrte(temp_f1);
            }
            var_f5 = (f32) (__fres(temp_f6) * var_f1);
        }
    }
    return M2C_BITWISE(u32, var_f5);
}
