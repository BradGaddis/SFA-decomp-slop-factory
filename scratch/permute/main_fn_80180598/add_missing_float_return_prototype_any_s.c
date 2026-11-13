#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA230;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern const f32 lbl_8038AE90;
extern const f32 lbl_8038AE94;
extern const f32 lbl_8038AE98;
extern f32 lbl_8038AEAC;

u32 fn_80180598(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f7;
    s32 temp_r31;
    u32 temp_ret;

    temp_r31 = (s32) ((arg0 >> 0x1FU) + arg0) >> 1;
    lbl_80386904 = farg5;
    lbl_80386900 = farg6;
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015EFD0((u32) temp_r31, M2C_ERROR(/* Read from unset register $r4 */), farg0);
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    temp_f2 = M2C_BITWISE(f32, fn_8015F068((u32) temp_r31, (u32) (u64) temp_ret, temp_f1)) / temp_f1;
    temp_f0 = temp_f2 / farg0;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x10) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 4) = (f32) lbl_8038AE94;
    temp_f7 = -farg6;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x20) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 8) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x30) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0xC) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 4) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x10) = (f32) lbl_8038AE94;
    temp_f2_2 = (lbl_8038AE90 / temp_f2) * farg1;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x24) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x18) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0) = temp_f2_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0) = temp_f2_2;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x34) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x1C) = (f32) lbl_8038AE94;
    temp_f4 = (lbl_8038AE90 / temp_f0) * farg3;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x38) = (f32) lbl_8038AE98;
    temp_f31 = farg6 - farg5;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x2C) = (f32) lbl_8038AE98;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x14) = temp_f4;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x14) = temp_f4;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0xC) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x30) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x1C) = (f32) lbl_8038AE94;
    temp_f30 = (temp_f7 * farg5) / temp_f31;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x28) = (f32) (temp_f7 / temp_f31);
    M2C_FIELD(&lbl_802FA230, f32 *, 0x34) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x3C) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x38) = temp_f30;
    temp_f1_2 = lbl_8038AE90 + ((lbl_8038AEAC * farg2) + -farg1);
    temp_f0_2 = -((lbl_8038AEAC * farg4) - farg3) - lbl_8038AE90;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 8) = temp_f1_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x20) = temp_f1_2;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x18) = temp_f0_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x24) = temp_f0_2;
    fn_8017508C();
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = temp_f30;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x28) = (f32) (-farg5 / temp_f31);
    fn_80180D0C(farg5, farg6, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    return fn_80174EF8(farg1, farg2, farg3, farg4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
}
