#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038ABD0;
extern f32 lbl_8038ABD4;
extern const f32 lbl_8038ABD8;
extern f32 lbl_8038ABDC;
extern const f32 lbl_8038ABE0;
extern f32 lbl_8038ABE4;
extern const f32 lbl_8038ABE8;
extern const f32 lbl_8038ABEC;
extern const f32 lbl_8038ABF0;
extern f64 lbl_8038ABF8;

u32 fn_8015F1BC(f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 var_r0;
    s32 var_r31;

    temp_f3 = fabs(farg0);
    if ((f32) lbl_8038ABF8 == temp_f3) {
        if (farg1 > lbl_8038ABD0) {
            var_r0 = 1;
        } else if (farg1 < lbl_8038ABD0) {
            var_r0 = -1;
        } else {
            var_r0 = 0;
        }
        return (1 - var_r0) << 0xE;
    }
    if (farg0 > lbl_8038ABD0) {
        var_r31 = 1;
    } else if (farg0 < lbl_8038ABD0) {
        var_r31 = -1;
    } else {
        var_r31 = 0;
    }
    var_f1_2 = farg1 / farg0;
    if (var_f1_2 < lbl_8038ABD0) {
        var_f31 = lbl_8038ABD4;
        var_f1_2 *= var_f31;
    } else {
        var_f31 = lbl_8038ABD8;
    }
    if (var_f1_2 < lbl_8038ABDC) {
        var_f1 = M2C_BITWISE(f32, fn_8015F2F0(var_f1_2, farg1, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    } else if (var_f1_2 < lbl_8038ABE0) {
        temp_f2 = lbl_8038ABD8 - var_f1_2;
        var_f1 = lbl_8038ABE4 - M2C_BITWISE(f32, fn_8015F2F0(temp_f2 / (lbl_8038ABD8 + var_f1_2), temp_f2, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    } else {
        var_f1 = lbl_8038ABE8 - M2C_BITWISE(f32, fn_8015F2F0(lbl_8038ABD8 / var_f1_2, farg1, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    }
    return (var_r31 << 0xE) - (s32) ((lbl_8038ABEC * (var_f1 * var_f31)) / lbl_8038ABF0);
}
