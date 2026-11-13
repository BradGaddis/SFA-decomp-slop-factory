#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021D22C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD430;
extern const f32 lbl_803880F0;
extern const f64 lbl_803880F8;
extern const f64 lbl_80388100;
extern const f32 lbl_80388108;
extern volatile f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_80388114;
extern f64 lbl_80388118;

u32 fn_800748BC(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    u16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f1;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f64 var_f0;
    u16 temp_r27;

    temp_f2 = M2C_FIELD(arg1, f32 *, 4);
    var_f28 = lbl_803880F0;
    if (fabs(temp_f2) > (f32) lbl_803880F8) {
        temp_f3 = M2C_FIELD(arg1, f32 *, 0);
        temp_f4 = (M2C_FIELD(&lbl_802BD430, f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 4)) * __fres(temp_f2);
        var_f30 = (temp_f4 * temp_f3) + M2C_FIELD(arg0, f32 *, 0);
        var_f29 = (temp_f4 * M2C_FIELD(arg1, f32 *, 8)) + M2C_FIELD(arg0, f32 *, 8);
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 8) {
            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) < 8) {
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) < 7) {
                    goto block_10;
                }
                temp_r27 = fn_8015F1BC(var_f30, var_f29, temp_f3);
                temp_f2_2 = (var_f30 * var_f30) + (var_f29 * var_f29);
                if (lbl_80388108 == temp_f2_2) {
                    var_f0 = lbl_80388100;
                } else {
                    var_f0 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
                }
                temp_f31 = (f32) var_f0;
                temp_f4_2 = (f32) temp_r27 / (f32) M2C_FIELD(&lbl_802BD430, s16 *, 0x432);
                temp_f1 = M2C_BITWISE(f32, fn_80074BDC((u32) &sp10, 0x43300000U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_FIELD(&lbl_802BD430, f32 *, 0) * (temp_f4_2 - (f32) (s32) temp_f4_2), -((lbl_8038810C * M2C_FIELD(&lbl_802BD430, f32 *, 4)) - -(((f32) (s32) (temp_f31 / M2C_FIELD(&lbl_802BD430, f32 *, 4)) * M2C_FIELD(&lbl_802BD430, f32 *, 4)) - temp_f31)), M2C_FIELD(&lbl_802BD430, f32 *, 0), temp_f4_2, (f32) lbl_80388118, M2C_FIELD(&lbl_802BD430, f32 *, 4), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                temp_f31_2 = temp_f31 * M2C_FIELD(&lbl_802BD430, f32 *, 0x484);
                sp8 = 0;
                spA = temp_r27;
                spC = 0;
                temp_f31_3 = ((M2C_FIELD(&lbl_802BD430, f32 *, 0x480) - M2C_FIELD(&lbl_802BD430, f32 *, 0x14)) * __fres((temp_f31_2 * temp_f31_2) + lbl_80388110)) + temp_f1;
                fn_8001295C((s32) &sp28, (s32) &sp8, 0);
                fn_800131C4(&sp1C, &sp10, &sp28);
                var_f1 = temp_f31_3;
            } else {
block_10:
                var_f1 = lbl_80388114;
            }
        } else {
            var_f1 = M2C_BITWISE(f32, fn_80074BDC((u32) &sp1C, (u32) &lbl_802BD430, arg2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), var_f30, var_f29, temp_f3, temp_f4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        }
        temp_f2_3 = ((var_f29 - M2C_FIELD(arg0, f32 *, 8)) * M2C_FIELD(arg1, f32 *, 8)) + (((var_f30 - M2C_FIELD(arg0, f32 *, 0)) * M2C_FIELD(arg1, f32 *, 0)) + ((var_f1 - M2C_FIELD(arg0, f32 *, 4)) * M2C_FIELD(arg1, f32 *, 4)));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f2_3 == lbl_80388108) {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f2_3 == farg0) {
                var_f28 = farg0 - temp_f2_3;
            }
        }
    } else {
        var_f30 = M2C_FIELD(arg0, f32 *, 0);
        var_f1 = M2C_FIELD(arg0, f32 *, 4);
        sp1C = M2C_FIELD(&lbl_8021D22C, f32 *, 0);
        var_f29 = M2C_FIELD(arg0, f32 *, 8);
        sp20 = M2C_FIELD(&lbl_8021D22C, f32 *, 4);
        sp24 = M2C_FIELD(&lbl_8021D22C, f32 *, 8);
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = -1;
        M2C_FIELD(arg2, s16 *, 2) = 0;
        M2C_FIELD(arg2, s16 *, 4) = -1;
        M2C_FIELD(arg2, s16 *, 6) = 4;
        M2C_FIELD(arg2, f32 *, 0x14) = sp1C;
        M2C_FIELD(arg2, f32 *, 0x18) = sp20;
        M2C_FIELD(arg2, f32 *, 0x1C) = sp24;
        M2C_FIELD(arg2, f32 *, 0x14) = var_f30;
        M2C_FIELD(arg2, f32 *, 0x18) = var_f1;
        M2C_FIELD(arg2, f32 *, 0x1C) = var_f29;
        M2C_FIELD(arg2, f32 *, 0x20) = (f32) lbl_80388108;
        M2C_FIELD(arg2, f32 *, 0x24) = (f32) lbl_80388108;
        M2C_FIELD(arg2, f32 *, 0x28) = (f32) lbl_80388108;
        M2C_FIELD(arg2, f32 *, 0x2C) = var_f28;
        M2C_FIELD(arg2, s32 *, 0x30) = 0;
    }
    return M2C_BITWISE(u32, var_f28);
}
