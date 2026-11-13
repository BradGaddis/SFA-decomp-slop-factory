#include "types.h"

extern const f32 lbl_80389BE4;
extern f32 lbl_80389C00;
extern const f32 lbl_80389C04;
extern f32 lbl_80389C14;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
u32 fn_800FA5C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg_sp0, M2C_UNK arg_sp10, f32 arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38) {
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f31;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f29;
    f32 var_f30;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    u32 saved_reg_r28;
    *(sp + (-0xA0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(sp, f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(sp, s32 *, -0x54) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x58) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x5C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x60) = (s32) saved_reg_r28;
    var_f30 = lbl_80389BE4;
    var_f29 = var_f30;
    temp_f27 = lbl_80389C00;
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0);
    temp_f28 = lbl_80389C14;
    temp_f31 = lbl_80389C04;
    arg_sp24 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 8);
loop_1:
    temp_f9 = temp_f27 - var_f29;
    temp_f7 = var_f29 * var_f29;
    temp_f8 = temp_f9 * temp_f9;
    temp_f6 = temp_f7 * var_f29;
    temp_f8_2 = temp_f8 * temp_f9;
    temp_f9_2 = temp_f31 * temp_f9 * temp_f7;
    temp_f7_2 = temp_f31 * temp_f8 * var_f29;
    arg_sp30 = (temp_f6 * M2C_FIELD(arg3, f32 *, 0)) + ((M2C_FIELD(arg2, f32 *, 0) * temp_f9_2) + ((temp_f8_2 * M2C_FIELD(arg0, f32 *, 0)) + (M2C_FIELD(arg1, f32 *, 0) * temp_f7_2)));
    arg_sp34 = (temp_f6 * M2C_FIELD(arg3, f32 *, 4)) + ((M2C_FIELD(arg2, f32 *, 4) * temp_f9_2) + ((temp_f8_2 * M2C_FIELD(arg0, f32 *, 4)) + (M2C_FIELD(arg1, f32 *, 4) * temp_f7_2)));
    arg_sp38 = (temp_f6 * M2C_FIELD(arg3, f32 *, 8)) + ((M2C_FIELD(arg2, f32 *, 8) * temp_f9_2) + ((temp_f8_2 * M2C_FIELD(arg0, f32 *, 8)) + (M2C_FIELD(arg1, f32 *, 8) * temp_f7_2)));
    fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
    var_f30 += M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    arg_sp20 = arg_sp30;
    arg_sp24 = arg_sp34;
    arg_sp28 = arg_sp38;
    ((s32)0);
    if (var_f29 != temp_f27) {
        var_f29 += temp_f28;
        goto loop_1;
    }
    return M2C_BITWISE(u32, var_f30);
}
