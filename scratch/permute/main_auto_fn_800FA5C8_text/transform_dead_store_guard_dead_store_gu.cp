#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ECE4(f32, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_8011A564();

extern "C" const f32 lbl_80389BE4;
extern "C" const f32 lbl_80389C00;
extern "C" const f32 lbl_80389C04;
extern "C" volatile f32 lbl_80389C14;

extern "C" u32 fn_800FA5C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f30;
    f32 var_f29;

    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    var_f30 = lbl_80389BE4;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    if (M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10)) M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x54) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x58) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x5C) = (s32) saved_reg_r29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x60) = (s32) saved_reg_r28;
    var_f29 = var_f30;
    temp_f27 = lbl_80389C00;
    sp20 = M2C_FIELD(arg0, f32 *, 0);
  temp_f31 = lbl_80389C04;
     temp_f28 = lbl_80389C14;
    sp24 = M2C_FIELD(arg0, f32 *, 4);
    sp28 = M2C_FIELD(arg0, f32 *, 8);
loop_1:
    temp_f9 = temp_f27 - var_f29;
    temp_f7 = var_f29 * var_f29;
    temp_f4 = M2C_FIELD(arg2, f32 *, 0);
    temp_f8 = temp_f9 * temp_f9;
    temp_f6 = temp_f7 * var_f29;
    temp_f8_2 = temp_f8 * temp_f9;
    temp_f9_2 = temp_f31 * temp_f9 * temp_f7;
    temp_f7_2 = temp_f31 * temp_f8 * var_f29;
    sp30 = (temp_f6 * M2C_FIELD(arg3, f32 *, 0)) + ((temp_f4 * temp_f9_2) + ((temp_f8_2 * M2C_FIELD(arg0, f32 *, 0)) + (M2C_FIELD(arg1, f32 *, 0) * temp_f7_2)));
    sp34 = (temp_f6 * M2C_FIELD(arg3, f32 *, 4)) + ((M2C_FIELD(arg2, f32 *, 4) * temp_f9_2) + ((temp_f8_2 * M2C_FIELD(arg0, f32 *, 4)) + (M2C_FIELD(arg1, f32 *, 4) * temp_f7_2)));
    temp_f1 = M2C_FIELD(arg0, f32 *, 8);
    temp_f2 = M2C_FIELD(arg2, f32 *, 8);
    temp_f3 = M2C_FIELD(arg3, f32 *, 8);
    temp_f0 = (temp_f6 * temp_f3) + ((temp_f2 * temp_f9_2) + ((temp_f8_2 * temp_f1) + (M2C_FIELD(arg1, f32 *, 8) * temp_f7_2)));
    sp38 = temp_f0;
    var_f30 += M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1, temp_f2, temp_f3, temp_f4)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    sp20 = sp30;
    sp24 = sp34;
    sp28 = temp_f0;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 != temp_f27) {
        var_f29 += temp_f28;
        goto loop_1;
    }
    return M2C_BITWISE(u32, var_f30);
}
