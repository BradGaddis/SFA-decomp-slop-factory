#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern s32 lbl_80385B58;
extern s32 lbl_80385B5C;
extern s32 lbl_80385B60;
extern f32 lbl_80385B64;
extern f32 lbl_80385B68;
extern f32 lbl_80385B6C;
extern const f32 lbl_80386C24;
extern const f32 lbl_80386C30;
extern f64 lbl_80386C40;

void fn_8000E72C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    s8 temp_r31;

    if ((s32) lbl_80385B58 != 0) {
        goto block_3;
    }
    if ((s32) lbl_80385B5C != 0) {
        goto block_3;
    }
    if ((s32) !lbl_80385B60) {
        goto block_28;
    }
block_3:
    /* add `extern f32 fn_800A16AC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r31 = fn_800A16AC();
    fn_800A16B4(1);
    if ((s32) lbl_80385B58 == 0) {
        goto block_13;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_6;
    }
    lbl_80385B64 -= lbl_80385B00;
block_6:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (lbl_80385B64 >= lbl_80386C24) {
        goto block_12;
    }
    lbl_80385B6C = lbl_80386C30;
    fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30, M2C_ERROR(/* Read from unset register $f5 */));
    lbl_80385B58 = 0;
    if ((s32) lbl_80385B5C == 0) {
        goto block_9;
    }
    lbl_80385B64 = (f32) lbl_80385B5C;
    goto block_27;
block_9:
    if ((s32) lbl_80385B60 == 0) {
        goto block_11;
    }
    lbl_80385B64 = (f32) lbl_80385B60;
    goto block_27;
block_11:
    lbl_80385B6C = lbl_80386C24;
    goto block_27;
block_12:
    temp_f5 = (lbl_80386C30 - lbl_80385B68) * lbl_80385B64;
    temp_f4 = lbl_80386C30 - (lbl_80385B68 + (temp_f5 / (f32) lbl_80385B58));
    lbl_80385B6C = temp_f4;
    fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, temp_f4, temp_f5);
    goto block_27;
block_13:
    if ((s32) lbl_80385B5C == 0) {
        goto block_21;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_16;
    }
    lbl_80385B64 -= lbl_80385B00;
block_16:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (lbl_80385B64 != lbl_80386C24) {
        goto block_20;
    }
    lbl_80385B5C = 0;
    if ((s32) lbl_80385B60 == 0) {
        goto block_19;
    }
    lbl_80385B68 = lbl_80386C30;
    lbl_80385B64 = (f32) lbl_80385B60;
    fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30, (f32) lbl_80386C40);
    goto block_27;
block_19:
    lbl_80385B6C = lbl_80386C24;
    goto block_27;
block_20:
    fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30, M2C_ERROR(/* Read from unset register $f5 */));
    goto block_27;
block_21:
    if ((s32) lbl_80385B60 == 0) {
        goto block_27;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_24;
    }
    lbl_80385B64 -= lbl_80385B00;
block_24:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (lbl_80385B64 != lbl_80386C24) {
        goto block_26;
    }
    lbl_80385B6C = lbl_80386C24;
    lbl_80385B60 = 0;
    goto block_27;
block_26:
    temp_f5_2 = lbl_80385B68 * lbl_80385B64;
    temp_f4_2 = temp_f5_2 / (f32) lbl_80385B60;
    lbl_80385B6C = temp_f4_2;
    fn_800A0EEC(0U, 0U, 0x280U, 0x1C0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80386C24, lbl_80386C24, lbl_80386C24, temp_f4_2, temp_f5_2);
block_27:
    fn_800A16B4((s32) temp_r31);
block_28:
    return;
}
