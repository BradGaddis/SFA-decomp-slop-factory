#include "types.h"
extern u32 sp1A;
extern u32 sp40;
extern u32 sp24;
extern u32 sp20;
extern u32 sp1C;
extern u32 sp30;
extern u32 sp2C;
extern u32 sp28;
extern u32 sp44;

extern const f32 lbl_80387088;

u32 fn_80025774(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    M2C_UNK sp14;
    M2C_UNK sp8;
    M2C_UNK (*temp_r12)(u32, u32);
    M2C_UNK (*temp_r12_2)(u32, u32);
    f32 var_f31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r31;

    var_f31 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(farg0, farg1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    var_r31 = fn_800259EC(arg0, arg1, M2C_BITWISE(f32, fn_8015E904(&sp8, &sp8)));
    if (var_r31 != 0) {
        var_f31 *= M2C_FIELD(arg1, f32 *, 4);
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_BITWISE(f32, fn_80061F84(arg0 + 4, (u32) &sp8, (u32) &sp14, M2C_FIELD(arg0, u32 *, 0), 0x2810U, M2C_FIELD(arg0, f32 *, 0x1C), var_f31, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) == lbl_80387088) {
        var_r31 = (u32) sp44;
        M2C_FIELD(arg1, u32 *, 0) = var_r31;
        M2C_FIELD(arg1, f32 *, 8) = sp28;
        M2C_FIELD(arg1, f32 *, 0xC) = sp2C;
        M2C_FIELD(arg1, f32 *, 0x10) = sp30;
        M2C_FIELD(arg1, f32 *, 0x14) = sp1C;
        M2C_FIELD(arg1, f32 *, 0x18) = sp20;
        M2C_FIELD(arg1, f32 *, 0x1C) = sp24;
        M2C_FIELD(arg1, f32 *, 4) = (f32) ((var_f31 - sp40) / var_f31);
        M2C_FIELD(arg1, s8 *, 0x20) = (s8) sp1A;
        if ((var_r31 == 0) || !(M2C_FIELD(var_r31, u8 *, 5) & 2)) {
            var_r31 = -1;
        } else {
            temp_r3 = M2C_FIELD(arg1, u32 *, 0);
            if ((temp_r3 != 0) && (M2C_FIELD(temp_r3, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) != -1)) {
                temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(u32, u32), 0xC4);
                if ((temp_r12 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U)) {
                    temp_r12(arg0, arg1);
                }
            }
        }
    } else if (var_r31 != 0) {
        temp_r3_2 = M2C_FIELD(arg1, u32 *, 0);
        if ((temp_r3_2 != 0) && (M2C_FIELD(temp_r3_2, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3_2, s32 *, 0) + 0x10000) != -1)) {
            temp_r12_2 = M2C_FIELD(temp_r3_2, M2C_UNK (**)(u32, u32), 0xC4);
            if ((temp_r12_2 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U)) {
                temp_r12_2(arg0, arg1);
            }
        }
    } else {
        var_r31 = 0;
    }
    return var_r31 != 0;
}
