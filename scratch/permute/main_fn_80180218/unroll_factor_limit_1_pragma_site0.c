#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA230;
extern f32 lbl_803868F8;
extern f32 lbl_803868FC;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern const f32 lbl_8038AE88;
extern f32 lbl_8038AE8C;
extern const f32 lbl_8038AE90;
extern volatile f32 lbl_8038AE94;
extern f32 lbl_8038AE98;

void fn_80180218(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f5;
    s32 temp_r31;
    u32 temp_ret;

    temp_r31 = (s32) ((arg0 >> 0x1FU) + arg0) >> 1;
    lbl_80386904 = farg1;
    lbl_80386900 = farg2;
    lbl_803868F8 = farg0;
    lbl_803868FC = (lbl_8038AE88 * (f32) arg0) / lbl_8038AE8C;
    temp_f29 = fn_8015EFD0(temp_r31);
    temp_f0 = fn_8015F068(temp_r31) / temp_f29;
    temp_f5 = -farg2;
    temp_f2 = temp_f0 * farg0;
    temp_f0_2 = lbl_8038AE90 / temp_f0;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x10) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 4) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x20) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 8) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x30) = (f32) lbl_8038AE94;
    temp_f2_2 = lbl_8038AE90 / temp_f2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0xC) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 4) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x10) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x14) = temp_f0_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x14) = temp_f0_2;
    temp_f29_2 = farg2 - farg1;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0) = temp_f2_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0) = temp_f2_2;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x24) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x18) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x34) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x1C) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 8) = (f32) lbl_8038AE94;
    temp_f28 = (temp_f5 * farg1) / temp_f29_2;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x20) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x18) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x24) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x28) = (f32) (temp_f5 / temp_f29_2);
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x38) = (f32) lbl_8038AE98;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x2C) = (f32) lbl_8038AE98;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0xC) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x30) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x1C) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x34) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x38) = temp_f28;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) = (f32) lbl_8038AE94;
    M2C_FIELD(&lbl_802FA230, f32 *, 0x3C) = (f32) lbl_8038AE94;
    fn_8017508C();
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = temp_f28;
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x28) = (f32) (-farg1 / temp_f29_2);
    temp_ret = fn_80180D0C(farg1, farg2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_80174E28(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    return;
}
