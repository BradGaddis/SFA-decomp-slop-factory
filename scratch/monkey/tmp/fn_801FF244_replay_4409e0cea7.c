#include "types.h"
extern u32 unkspC;

__declspec(section ".data") extern M2C_UNK lbl_8021CE50;
extern const f64 lbl_8038B5E8;
extern const f64 lbl_8038B5F0;
extern f64 lbl_8038B5F8;
extern f64 lbl_8038B600;
extern const f64 lbl_8038B608;

u32 fn_801FF244(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f64 sp8;
    f64 temp_f0;
    f64 temp_f10;
    f64 temp_f11;
    f64 temp_f2;
    f64 temp_f3;
    f64 var_f1;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_r0;
    void *__restrict temp_r3;

    sp8 = (f64) farg0;
    temp_r6 = M2C_BITWISE(s32, sp8);
    temp_r4 = temp_r6 & 0x7FFFFFFF;
    if (temp_r4 >= 0x44100000) {
        if ((temp_r4 > 0x7FF00000) || (((u32) (temp_r4 + 0x80100000) == 0U) && (unkspC != 0))) {
            return M2C_BITWISE(u32, (2.0 * sp8));
        }
        if (temp_r6 > 0) {
            return M2C_BITWISE(u32, (M2C_FIELD(&lbl_8021CE50, f64 *, 0x18) + M2C_FIELD(((u8 *)&lbl_8021CE50 + 0x20), f64 *, 0x18)));
        }
        return M2C_BITWISE(u32, (-M2C_FIELD(&lbl_8021CE50, f64 *, 0x18) - M2C_FIELD(((u8 *)&lbl_8021CE50 + 0x20), f64 *, 0x18)));
    }
    if (temp_r4 < 0x3FDC0000) {
        if ((temp_r4 < 0x3E200000) && ((f32) (lbl_8038B5E8 + (f64) farg0) > (f32) lbl_8038B5F0)) {
            return M2C_BITWISE(u32, farg0);
        }
        var_r0 = -1;
        goto block_20;
    }
    temp_f3 = fabs(farg0);
    sp8 = temp_f3;
    if (temp_r4 < 0x3FF30000) {
        if (temp_r4 < 0x3FE60000) {
            var_r0 = 0;
            sp8 = ((lbl_8038B5F8 * temp_f3) - lbl_8038B5F0) / (lbl_8038B5F8 + temp_f3);
        } else {
            var_r0 = 1;
            sp8 = (temp_f3 - lbl_8038B5F0) / (lbl_8038B5F0 + temp_f3);
        }
    } else if (temp_r4 < 0x40038000) {
        var_r0 = 2;
        sp8 = (temp_f3 - lbl_8038B600) / ((lbl_8038B600 * temp_f3) + lbl_8038B5F0);
    } else {
        var_r0 = 3;
        sp8 = lbl_8038B608 / temp_f3;
    }
block_20:
    temp_r3 = (u8 *)&lbl_8021CE50 + 0x40;
    temp_f11 = sp8 * sp8;
    temp_f10 = temp_f11 * temp_f11;
    temp_f2 = temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * M2C_FIELD(temp_r3, f64 *, 0x48)) + M2C_FIELD(temp_r3, f64 *, 0x38))) + M2C_FIELD(temp_r3, f64 *, 0x28))) + M2C_FIELD(temp_r3, f64 *, 0x18))) + M2C_FIELD(temp_r3, f64 *, 8));
    temp_f0 = temp_f11 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * ((temp_f10 * M2C_FIELD(temp_r3, f64 *, 0x50)) + M2C_FIELD(temp_r3, f64 *, 0x40))) + M2C_FIELD(temp_r3, f64 *, 0x30))) + M2C_FIELD(temp_r3, f64 *, 0x20))) + M2C_FIELD(temp_r3, f64 *, 0x10))) + M2C_FIELD(&lbl_8021CE50, f64 *, 0x40));
    if (var_r0 < 0) {
        return M2C_BITWISE(u32, -((sp8 * (temp_f0 + temp_f2)) - sp8));
    }
    temp_r0 = var_r0 * 8;
    var_f1 = *((u8 *)&lbl_8021CE50 + temp_r0) - (((sp8 * (temp_f0 + temp_f2)) - *((u8 *)&lbl_8021CE50 + 0x20 + temp_r0)) - sp8);
    if (temp_r6 < 0) {
        var_f1 = -var_f1;
    }
    return M2C_BITWISE(u32, var_f1);
}
