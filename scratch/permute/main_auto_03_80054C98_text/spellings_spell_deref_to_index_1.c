#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227AC8;
extern f32 lbl_80385B00;
extern s32 lbl_80385D60;
extern const f32 lbl_80387918;
extern const f32 lbl_80387944;
extern const f32 lbl_80387968;
extern f32 lbl_80387974;
extern const f32 lbl_803879C8;

u32 fn_80054C98(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    f32 var_f5;
    s32 temp_r5;
    s32 temp_r5_2;
    void *__restrict temp_r4;
    void __restrict[0] temp_r4_2;

    var_f1 = farg0;
    var_f2 = farg1;
    temp_r5 = lbl_80385D60 * 0x58;
    temp_f3 = (M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5), f32 *, 0x30) * var_f2) / lbl_803879C8;
    if (var_f2 < lbl_80387918) {
        var_f2 = -var_f2;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f2 == lbl_80387968) {
        temp_r4 = (u8 *)&lbl_80227AC8 + temp_r5;
        var_f5 = M2C_FIELD(temp_r4, f32 *, 0x34) / lbl_803879C8;
        temp_f0 = ((temp_f3 - M2C_FIELD(arg0, f32 *, 0x2D8)) * M2C_FIELD(temp_r4, f32 *, 0x3C)) / lbl_80387974;
        temp_f3_2 = -var_f5;
        if (temp_f3_2 > temp_f0) {
            var_f2_2 = temp_f3_2;
        } else {
            var_f2_2 = temp_f0;
        }
        if (var_f2_2 > var_f5) {

        } else if (temp_f0 < temp_f3_2) {
            var_f5 = temp_f3_2;
        } else {
            var_f5 = temp_f0;
        }
    } else {
        var_f5 = ((temp_f3 - M2C_FIELD(arg0, f32 *, 0x2D8)) * M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5), f32 *, 0x40)) / lbl_80387974;
    }
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) ((lbl_80385B00 * var_f5) + M2C_FIELD(arg0, f32 *, 0x2D8));
    temp_r5_2 = lbl_80385D60 * 0x58;
    temp_f2 = (M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5_2), f32 *, 0x44) * var_f1) / lbl_803879C8;
    if (var_f1 < lbl_80387918) {
        var_f1 = -var_f1;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f1 == lbl_80387968) {
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x2E4);
        temp_f2_2 = ((temp_f2 - M2C_FIELD(arg0, f32 *, 0x2DC)) * M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5_2), f32 *, 0x50)) / lbl_80387974;
        if ((temp_f3_3 > lbl_80387918) && (((temp_f2_2 > lbl_80387918) && (M2C_FIELD(arg0, f32 *, 0x2E0) > lbl_80387918)) || ((temp_f2_2 < lbl_80387918) && (M2C_FIELD(arg0, f32 *, 0x2E0) < lbl_80387918)))) {
            temp_r4_2 = (u8 *)&lbl_80227AC8 + temp_r5_2;
            temp_f4 = M2C_FIELD(temp_r4_2, f32 *, 0x48);
            var_f3 = ((temp_f3_3 * (M2C_FIELD(temp_r4_2, f32 *, 0x4C) - temp_f4)) + temp_f4) / lbl_803879C8;
        } else {
            var_f3 = M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5_2), f32 *, 0x48) / lbl_803879C8;
        }
        temp_f1 = -var_f3;
        if (temp_f1 > temp_f2_2) {
            var_f0 = temp_f1;
        } else {
            var_f0 = temp_f2_2;
        }
        if (var_f0 > var_f3) {

        } else if (temp_f1 > temp_f2_2) {
            var_f3 = temp_f1;
        } else {
            var_f3 = temp_f2_2;
        }
    } else {
        var_f3 = ((temp_f2 - M2C_FIELD(arg0, f32 *, 0x2DC)) * M2C_FIELD(((u8 *)&lbl_80227AC8 + temp_r5_2), f32 *, 0x54)) / lbl_80387974;
    }
    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) ((lbl_80385B00 * var_f3) + M2C_FIELD(arg0, f32 *, 0x2DC));
    return M2C_BITWISE(u32, (lbl_80387944 * M2C_FIELD(arg0, f32 *, 0x2DC)));
}
