#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8016255C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801625C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80162610(M2C_UNK);

extern "C" const f32 lbl_8038A804;
extern "C" f32 lbl_8038A80C;

extern "C" void fn_8012427C(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    u32 var_r4;
    u32 b0;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x40 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    fn_80162610(1);
    temp_f31 = (lbl_8038A804 * M2C_FIELD(arg0, M2C_UNK *, 0)) + lbl_8038A804;
    fn_8001DA20(0U, (u32) &arg_sp10);
    arg_sp10 = M2C_FIELD(arg1, f32 *, 0) - arg_sp10;
    temp_f2 = M2C_FIELD(arg1, f32 *, 4);
    arg_sp14 = temp_f2 - arg_sp14;
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    arg_sp18 = temp_f1 - arg_sp18;
    temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, ((s32)0), ((s32)0)));
    if (temp_f1_2 < lbl_8038A80C) {
        var_r4 = (u32) (u64) fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0));
    } else {
        var_r4 = (u32) (u64) fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0));
    }
    fn_8016255C(0, (s32) var_r4, ((s32)0));
    fn_801625C0(((s32)0), ((s32)0), ((s32)0));
}
