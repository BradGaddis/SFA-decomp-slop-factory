#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern const f32 lbl_11_rodata_14A0;
__declspec(section ".data") extern const f32 lbl_11_rodata_14A4;
__declspec(section ".data") extern f32 lbl_11_rodata_14A8;
__declspec(section ".data") extern f32 lbl_11_rodata_14AC;

f32 fn_11_35898(s32 arg0, void *arg1, f32 farg0, f32 farg1, void *arg_sp0, M2C_UNK arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp4C, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, f32 arg_sp5C, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68, f32 arg_sp6C) {
    f32 *var_r31;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f28;
    f32 var_f29;
    s32 var_r29;
    s32 var_r30;
    s32 var_r4;

    u32 sp;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    M2C_FIELD(sp + (-0xE0 - ((s32) sp & ~0xFFFFFFF0)), M2C_UNK *, 0) = sp;
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(sp, f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(sp, f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(sp, s32 *, -0x64) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x68) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x6C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x70) = (s32) saved_reg_r28;
    var_f29 = farg0;
    var_r29 = arg0;
    var_r31 = &arg_sp40;
    var_r30 = 0;
    do {
        var_r4 = var_r29;
        if (var_r29 < 0) {
            var_r4 = -var_r29;
        }
        if (var_r4 < 0x2710) {
            if (fn_80127440((u32) var_r31, (u32) var_r4) == 0) {
                M2C_FIELD(var_r31, f32 *, 0) = lbl_11_rodata_14A0;
                M2C_FIELD(var_r31, f32 *, 4) = (f32) lbl_11_rodata_14A0;
                M2C_FIELD(var_r31, f32 *, 8) = (f32) lbl_11_rodata_14A0;
            }
        } else {
            fn_801267D8((u32) var_r31, 0U, 0U, (u32) var_r4);
        }
        var_r30 += 1;
        var_r29 += 1;
        var_r31 += 0xC;
    } while (var_r30 < 4);
    temp_f30 = lbl_11_rodata_14A4;
    temp_f2 = temp_f30 - var_f29;
    temp_f3 = var_f29 * var_f29;
    temp_f26 = temp_f2 * temp_f2;
    var_f28 = lbl_11_rodata_14A0;
    temp_f31 = lbl_11_rodata_14A8;
    arg_sp20 = (temp_f3 * (arg_sp64 * var_f29)) + ((temp_f3 * (arg_sp58 * temp_f2)) + ((temp_f2 * (arg_sp40 * temp_f26)) + (var_f29 * (arg_sp4C * temp_f26))));
    arg_sp24 = (temp_f3 * (arg_sp68 * var_f29)) + ((temp_f3 * (arg_sp5C * temp_f2)) + ((temp_f2 * (arg_sp44 * temp_f26)) + (var_f29 * (arg_sp50 * temp_f26))));
    arg_sp28 = (temp_f3 * (arg_sp6C * var_f29)) + ((temp_f3 * (arg_sp60 * temp_f2)) + ((temp_f2 * (arg_sp48 * temp_f26)) + (var_f29 * (arg_sp54 * temp_f26))));
loop_10:
    if (var_f28 < farg1) {
block_9:
        var_f29 += temp_f31;
        temp_f1 = temp_f30 - var_f29;
        temp_f2_2 = var_f29 * var_f29;
        temp_f26_2 = temp_f1 * temp_f1;
        arg_sp2C = (temp_f2_2 * (arg_sp64 * var_f29)) + ((temp_f2_2 * (arg_sp58 * temp_f1)) + ((temp_f1 * (arg_sp40 * temp_f26_2)) + (var_f29 * (arg_sp4C * temp_f26_2))));
        arg_sp30 = (temp_f2_2 * (arg_sp68 * var_f29)) + ((temp_f2_2 * (arg_sp5C * temp_f1)) + ((temp_f1 * (arg_sp44 * temp_f26_2)) + (var_f29 * (arg_sp50 * temp_f26_2))));
        arg_sp34 = (temp_f2_2 * (arg_sp6C * var_f29)) + ((temp_f2_2 * (arg_sp60 * temp_f1)) + ((temp_f1 * (arg_sp48 * temp_f26_2)) + (var_f29 * (arg_sp54 * temp_f26_2))));
        fn_8015E8A8(&arg_sp10, &arg_sp2C, &arg_sp20);
        var_f28 += M2C_BITWISE(f32, fn_8015ECE4(((u8 *)0), ((u8 *)0), ((u8 *)0), ((u8 *)0)));
        arg_sp20 = arg_sp2C;
        arg_sp24 = arg_sp30;
        arg_sp28 = arg_sp34;
        goto loop_10;
    }
    ((u8 *)0);
    if (var_f29 == lbl_11_rodata_14AC) {
        goto block_9;
    }
    M2C_FIELD(arg1, f32 *, 0) = arg_sp20;
    M2C_FIELD(arg1, f32 *, 4) = arg_sp24;
    M2C_FIELD(arg1, f32 *, 8) = arg_sp28;
    return var_f29;
}
