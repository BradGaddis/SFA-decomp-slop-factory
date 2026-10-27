#include "types.h"

void fn_80013454();                                 /* extern */
f32 fn_80068C7C();                                  /* extern */

extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;

u32 fn_80068ABC(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    M2C_UNK sp8;
    f32 var_f31;
    f32 var_f1;

    if (arg0 != 0) {
        var_f31 = lbl_80385DD4 * farg0;
        if (farg0 > lbl_80387DE8) {
            var_f31 += lbl_80385DD8;
        }
        if (arg1 != 0) {
            fn_80013454(&sp8, arg0, arg1);
            var_f1 = fn_80068C7C(&sp8, 0, *(f32 *)(arg0 + 0xC) + farg1, var_f31);
        } else {
            var_f1 = fn_80068C7C(arg0, 0, *(f32 *)(arg0 + 0xC) + farg1, var_f31);
        }
        if (var_f1 < lbl_80387DEC) {
            return 0;
        }
        return 1;
    }
    return 1;
}
