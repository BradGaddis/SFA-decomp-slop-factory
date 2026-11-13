#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD430;
extern const f64 lbl_80388100;
extern const f32 lbl_80388108;
extern f32 lbl_8038810C;
extern f32 lbl_80388110;
extern f32 lbl_80388114;
extern const f64 lbl_80388118;
extern const f32 lbl_80388150;

u32 fn_80076554(u32 arg0, f32 farg0, f32 farg1) {
    u16 s0;
    M2C_UNK sp1C;
    M2C_UNK sp10;
    s16 spC;
    u16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f4;
    f64 var_f0;
    u16 temp_r30;
    u32 b0;

    f32 __m2c_bw1;
    __typeof__(fn_80074BDC(arg0, (u32) &lbl_802A2B60, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    f32 __m2c_bw3;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 7) {
        goto block_8;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) >= 7) {
        goto block_4;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 4) {
        goto block_6;
    }
    goto block_12;
block_4:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) >= 9) {
        goto block_12;
    }
    goto block_7;
block_6:
    return (*( u32 *)(void *)&(lbl_80388150));
block_7:
    __m2c_bw2 = (fn_80074BDC(arg0, (u32) &lbl_802A2B60, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    __m2c_bw1 = ((*( f32 *)(void *)&__m2c_bw2));
    return (*( u32 *)(void *)&__m2c_bw1);
block_8:
    temp_r30 = fn_8015F1BC(farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */));
    temp_f2 = (farg0 * farg0) + (farg1 * farg1);
    if (lbl_80388108 != temp_f2) {
        goto block_10;
    }
    *((s32 *) &var_f0) = lbl_80388100;
    goto block_11;
block_10:
    var_f0 = (f64) temp_f2 * __frsqrte(temp_f2);
block_11:
    temp_f31_2 = (f32) var_f0;
    temp_f4 = (f32) temp_r30 / (f32) M2C_FIELD(&lbl_802BD430, s16 *, 0x432);
    __m2c_bw3 = (fn_80074BDC((u32) &sp10, 0x43300000U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_FIELD(&lbl_802BD430, f32 *, 0) * (temp_f4 - (f32) (s32) temp_f4), -((lbl_8038810C * M2C_FIELD(&lbl_802BD430, f32 *, 4)) - -(((f32) (s32) (temp_f31_2 / M2C_FIELD(&lbl_802BD430, f32 *, 4)) * M2C_FIELD(&lbl_802BD430, f32 *, 4)) - temp_f31_2)), M2C_FIELD(&lbl_802BD430, f32 *, 0), temp_f4, (f32) lbl_80388118, M2C_FIELD(&lbl_802BD430, f32 *, 4), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw3);
    temp_f31_3 = temp_f31_2 * M2C_FIELD(&lbl_802BD430, f32 *, 0x484);
    sp8 = 0;
    *((s32 *) &spA) = temp_r30;
    spC = 0;
    temp_f31 = ((M2C_FIELD(&lbl_802BD430, f32 *, 0x480) - M2C_FIELD(&lbl_802BD430, f32 *, 0x14)) * __fres((temp_f31_3 * temp_f31_3) + lbl_80388110)) + temp_f1;
    fn_8001295C((s32) &sp1C, (s32) &sp8, 0);
    fn_800131C4((void *) arg0, &sp10, &sp1C);
    return (*( u32 *)(void *)&(temp_f31));
block_12:
    return (*( u32 *)(void *)&(lbl_80388114));
}
