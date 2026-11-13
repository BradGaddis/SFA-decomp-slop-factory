#include "types.h"

extern const f32 lbl_80388C38;
extern f32 lbl_80388DC4;

    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp38;
u32 fn_800A4CB4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp40) {
    u8 *sp;
    f32 var_f1;

    f32 temp_f0;
    u32 saved_reg_lr;
    u32 saved_reg_r31;
    *(sp + (-0x60 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    fn_8003D75C((void *) arg0);
    fn_8015D214(arg0 + 0x40);
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    fn_8015D484(0x4000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(arg0 + 0xF0);
    fn_8015D214(arg0 + 0x40);
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(arg0 + 0x130);
    var_f1 = lbl_80388C38;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    *((s32 *) &arg_sp40) = var_f1;
    M2C_FIELD(arg0, f32 *, 0x170) = var_f1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xD0);
    *((s32 *) &arg_sp30) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x174) = temp_f0;
    arg_sp38 = var_f1;
    arg_sp34 = var_f1;
    arg_sp48 = var_f1;
    arg_sp44 = var_f1;
    if ((u32) M2C_FIELD(arg0, u32 *, 0xC0) != 0U) {
        fn_8015E974(&arg_sp20, &arg_sp40);
        fn_8015E974(&arg_sp10, &arg_sp30);
        var_f1 = M2C_BITWISE(f32, fn_80061EE4(lbl_80388DC4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        ((s32)0);
        if (var_f1 == lbl_80388C38) {
            M2C_FIELD(arg0, f32 *, 0x174) = (f32) (M2C_FIELD(arg0, f32 *, 0x174) - var_f1);
            M2C_FIELD(arg0, s32 *, 0xC4) = 1;
        }
    }
    return M2C_BITWISE(u32, var_f1);
}
