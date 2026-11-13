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
    u16 s0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 var_r0;
    s32 var_r31;

    if ((f32) lbl_8038ABF8 != fabs(farg0)) {
        goto block_7;
    }
    if (!(farg1 > lbl_8038ABD0)) {
        goto block_3;
    }
    var_r0 = 1;
    goto block_6;
block_3:
    if (!(farg1 < lbl_8038ABD0)) {
        goto block_5;
    }
    var_r0 = -1;
    goto block_6;
block_5:
    var_r0 = 0;
block_6:
    return (1 - var_r0) << 0xE;
block_7:
    if (!(farg0 > lbl_8038ABD0)) {
        goto block_9;
    }
    var_r31 = 1;
    goto block_12;
block_9:
    if (!(farg0 < lbl_8038ABD0)) {
        goto block_11;
    }
    var_r31 = -1;
    goto block_12;
block_11:
    var_r31 = 0;
block_12:
    var_f1_2 = farg1 / farg0;
    if (!(var_f1_2 < lbl_8038ABD0)) {
        goto block_14;
    }
    var_f31 = lbl_8038ABD4;
    var_f1_2 *= var_f31;
    goto block_15;
block_14:
    var_f31 = lbl_8038ABD8;
block_15:
    if (!(var_f1_2 < lbl_8038ABDC)) {
        goto block_17;
    }
    var_f1 = fn_8015F2F0(M2C_ERROR(/* Read from unset register $r3 */));
    goto block_20;
block_17:
    if (!(var_f1_2 < lbl_8038ABE0)) {
        goto block_19;
    }
    var_f1 = lbl_8038ABE4 - fn_8015F2F0(M2C_ERROR(/* Read from unset register $r3 */));
    goto block_20;
block_19:
    var_f1 = lbl_8038ABE8 - fn_8015F2F0(M2C_ERROR(/* Read from unset register $r3 */));
block_20:
    return (var_r31 << 0xE) - (s32) ((lbl_8038ABEC * (var_f1 * var_f31)) / lbl_8038ABF0);
}