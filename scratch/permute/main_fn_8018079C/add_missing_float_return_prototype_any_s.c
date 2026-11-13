#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA230;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern const f32 lbl_8038AEB8;
extern const f32 lbl_8038AEBC;
extern const f32 lbl_8038AEC0;
extern f32 lbl_8038AEC4;

void fn_8018079C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f2;
    u32 temp_ret;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f31;

    temp_f10 = farg1 - farg0;
    temp_f11 = farg3 - farg2;
    temp_f31 = farg5 - farg4;
    temp_f1 = lbl_8038AEB8 / temp_f10;
    lbl_80386904 = farg4;
    lbl_80386900 = farg5;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x10) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 4) = (f32) lbl_8038AEBC;
    temp_f4 = lbl_8038AEB8 / temp_f11;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0) = temp_f1;
    M2C_FIELD(&lbl_802FA230, f32 *, 0) = temp_f1;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x20) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 8) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x30) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 0xC) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 4) = (f32) lbl_8038AEBC;
    temp_f3 = -(farg1 + farg0) / temp_f10;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x10) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x14) = temp_f4;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x14) = temp_f4;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x24) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x18) = (f32) lbl_8038AEBC;
    temp_f2 = -(farg3 + farg2) / temp_f11;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x34) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x1C) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 8) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x20) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x18) = (f32) lbl_8038AEBC;
    temp_f28 = lbl_8038AEC0 / temp_f31;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x24) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x38) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x2C) = (f32) lbl_8038AEBC;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0xC) = temp_f3;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x30) = temp_f3;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x28) = temp_f28;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x1C) = temp_f2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x34) = temp_f2;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) = (f32) lbl_8038AEC4;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x3C) = (f32) lbl_8038AEC4;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x38) = (f32) (-farg4 / temp_f31);
    fn_8017508C();
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x28) = temp_f28;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = (f32) (-farg5 / temp_f31);
    /* add `extern f32 fn_80180F0C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80180F0C(farg4, farg5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_80174E28(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    return;
}
