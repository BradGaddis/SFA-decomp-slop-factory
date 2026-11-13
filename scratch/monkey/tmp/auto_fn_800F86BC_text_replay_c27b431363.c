#include "types.h"

extern const f32 lbl_80389BA8;
extern f32 lbl_80389BB4;
extern const f32 lbl_80389BD4;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
u32 fn_800F86BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, void *arg_sp0, M2C_UNK arg_sp10, f32 arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38) {
    f32 temp_f0;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f28;
    f32 var_f29;
    u32 var_r31;

    u8 *sp;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xA0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    temp_f0 = M2C_FIELD(arg4, f32 *, 0x234);
    var_f28 = temp_f0;
    if (lbl_80389BA8 == temp_f0) {
        var_f29 = lbl_80389BA8;
        var_r31 = 1U;
        arg_sp20 = M2C_FIELD(arg0, f32 *, 0);
        arg_sp24 = M2C_FIELD(arg0, f32 *, 4);
        arg_sp28 = M2C_FIELD(arg0, f32 *, 8);
    } else {
        var_r31 = 0U;
        arg_sp20 = M2C_FIELD(arg4, f32 *, 0x80);
        arg_sp24 = M2C_FIELD(arg4, f32 *, 0x84);
        arg_sp28 = M2C_FIELD(arg4, f32 *, 0x88);
        var_f29 = M2C_FIELD(arg4, f32 *, 0x230);
    }
    temp_f30 = lbl_80389BD4;
    temp_f31 = lbl_80389BB4;
loop_8:
    if (var_f28 < temp_f31) {
        var_f28 += temp_f30;
        fn_800FA944(&arg_sp30, (void *) arg0, (void *) arg1, (void *) arg2, (void *) arg3, ((s32)0));
        fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
        var_f29 += M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        arg_sp20 = arg_sp30;
        arg_sp24 = arg_sp34;
        arg_sp28 = arg_sp38;
        if (var_r31 != 0U) {
            ((s32)0);
            if (var_f29 != M2C_FIELD(arg4, f32 *, 0x230)) {
                goto loop_8;
            }
        } else {
            ((s32)0);
            if (var_f29 != (M2C_FIELD(arg4, f32 *, 0x230) + M2C_FIELD(arg4, f32 *, 0x228))) {
                goto loop_8;
            }
        }
    }
    M2C_FIELD(arg4, f32 *, 0x230) = var_f29;
    return M2C_BITWISE(u32, var_f28);
}
