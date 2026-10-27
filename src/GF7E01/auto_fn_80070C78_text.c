#include "types.h"

M2C_UNK fn_80068C7C(void *, s32, f32, f32);          /* extern */
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern const f32 lbl_80387DE8;

void fn_80070C78(void *arg0, f32 farg1, f32 farg2) {
    f32 var_f3;

    var_f3 = lbl_80385DD4 * farg2;
    if (farg2 > lbl_80387DE8) {
        var_f3 += lbl_80385DD8;
    }
    fn_80068C7C(arg0, 0, farg1, var_f3);
}
