#include "types.h"

__declspec(section ".data") extern f64 lbl_11_rodata_1678;
__declspec(section ".data") extern f32 lbl_11_rodata_1680;
__declspec(section ".data") extern f32 lbl_11_rodata_1684;
__declspec(section ".data") extern f32 lbl_11_rodata_1688;

void fn_11_416FC(void const *arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f1;
    f64 var_f0;
    s32 temp_r3_2;
    s32 temp_r3;

    if (lbl_11_rodata_1680 == farg0) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_11_rodata_1680;
        M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_11_rodata_1680;
        M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_11_rodata_1680;
        return;
    }
    temp_f1 = M2C_FIELD(arg1, f32 *, 0);
    temp_f0 = M2C_FIELD(arg1, f32 *, 8);
    temp_f1_2 = (temp_f1 * temp_f1) + (temp_f0 * temp_f0);
    if (lbl_11_rodata_1680 == temp_f1_2) {
        var_f0 = lbl_11_rodata_1678;
    } else {
        var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
    }
    temp_f5 = (f32) var_f0;
    temp_f5_2 = -temp_f5;
    temp_f3 = (temp_f5 * (farg1 * temp_f5)) / (lbl_11_rodata_1684 * farg0 * farg0);
    var_f1 = (temp_f5_2 * temp_f5_2) - (lbl_11_rodata_1688 * temp_f3 * (temp_f3 + M2C_FIELD(arg1, f32 *, 4)));
    if (lbl_11_rodata_1680 == temp_f3) {

    }
    if (var_f1 < lbl_11_rodata_1680) {
        var_f1 = lbl_11_rodata_1680;
    }
    if (lbl_11_rodata_1680 == var_f1) {

    }
    /* add `extern f32 fn_8015F100(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8015F100((s32) &lbl_11_rodata_1684, (s32) &lbl_11_rodata_1688);
    temp_f30 = farg0 * fn_8015EFD0(temp_r3);
    temp_f31 = farg0 * fn_8015F068(temp_r3);
    temp_r3_2 = fn_8015F1BC(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg1, f32 *, 8), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * fn_8015F068(temp_r3_2));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f30 * fn_8015EFD0(temp_r3_2));
    M2C_FIELD(arg0, f32 *, 4) = temp_f31;
}
