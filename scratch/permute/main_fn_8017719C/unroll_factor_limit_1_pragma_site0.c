#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA130;
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *lbl_803869E0;
extern const f32 lbl_8038AE00;
extern const f32 lbl_8038AE04;
extern f32 lbl_8038AE08;

void fn_8017719C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f5;
    u32 temp_ret;

    M2C_FIELD(&lbl_802FA130, f32 *, 4) = (f32) lbl_8038AE04;
    temp_f5 = lbl_8038AE00 * farg2;
    M2C_FIELD(&lbl_802FA130, f32 *, 8) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0xC) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0) = temp_f5;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x10) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x14) = (f32) (lbl_8038AE00 * -farg3);
    M2C_FIELD(&lbl_802FA130, f32 *, 0x18) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x1C) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x20) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x24) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x28) = (f32) (farg5 - farg4);
    M2C_FIELD(&lbl_802FA130, f32 *, 0x2C) = (f32) lbl_8038AE04;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x30) = (f32) (temp_f5 + farg0);
    M2C_FIELD(&lbl_802FA130, f32 *, 0x34) = (f32) ((lbl_8038AE00 * farg3) + farg1);
    M2C_FIELD(&lbl_802FA130, f32 *, 0x38) = farg4;
    M2C_FIELD(&lbl_802FA130, f32 *, 0x3C) = (f32) lbl_8038AE08;
    fn_8017508C();
    lbl_8038691C = farg0;
    lbl_80386918 = farg1;
    lbl_80386914 = farg2;
    lbl_80386910 = farg3;
    lbl_8038690C = farg4;
    lbl_80386908 = farg5;
    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) == 0) {
        goto block_2;
    }
    fn_801772FC(fn_80141898() == 0);
    goto block_3;
block_2:
    fn_801772FC(1);
block_3:
    temp_ret = fn_8017745C(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_80174E28(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    return;
}
