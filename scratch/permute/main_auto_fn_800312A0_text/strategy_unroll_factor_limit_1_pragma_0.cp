#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80066520(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(void *);
extern "C" M2C_UNK fn_8015DE64(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015E8DC(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8015EA1C(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
extern "C" u32 fn_800312A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, void *arg_sp0, f32 arg_sp10, f32 arg_sp20, M2C_UNK arg_sp30, u32 *arg_sp60) {
    f32 temp_f1;
    u32 *temp_r7;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xA0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x2C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x30) = (s32) saved_reg_r28;
    temp_r7 = M2C_FIELD(arg0, u32 **, 0);
    if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        arg_sp20 = M2C_FIELD(arg1, f32 *, 0);
        arg_sp24 = M2C_FIELD(arg1, f32 *, 4);
        arg_sp28 = M2C_FIELD(arg1, f32 *, 8);
        fn_8015D214( (void *)(M2C_UNK)((s32) (temp_r7 + 0x40)) );
        fn_8015EA1C((void *) arg1, (void *)(M2C_UNK)(arg0 + 0x10) , ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015E8A8((void *) arg2, (void *) arg1, &arg_sp20);
        fn_8015E8DC((void *) arg2, (void *) arg2, ((s32)0));
    } else {
        M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
    }
    arg_sp10 = M2C_FIELD(arg1, f32 *, 0);
    arg_sp14 = M2C_FIELD(arg1, f32 *, 4) - farg1;
    arg_sp18 = M2C_FIELD(arg1, f32 *, 8);
    temp_f1 = M2C_BITWISE(f32, fn_80066520((u32) &arg_sp10, (u32) &arg_sp30, arg3, 0x7FFU, ((s32)0)));
    if (temp_f1 < (M2C_FIELD(arg1, f32 *, 4) - farg0)) {
        M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
        return 0U;
    }
    if (!arg_sp60) {
        M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
        M2C_FIELD(arg1, f32 *, 4) = (f32) (farg0 + temp_f1);
        return 1U;
    }
    if ((u32 *) M2C_FIELD(arg0, u32 **, 0) == arg_sp60) {
        fn_8015D214( (void *)(M2C_UNK)(arg_sp60 + 0x40) );
        fn_8015EA1C((void *) arg1, (void *)(M2C_UNK)(arg0 + 0x10) , ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + farg0);
        return 1U;
    }
    M2C_FIELD(arg1, f32 *, 4) = temp_f1;
    fn_8015D214( (void *)(M2C_UNK)(arg_sp60 + 0x40) );
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C( (void *)(M2C_UNK)(arg0 + 0x10) , (void *) arg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, u32 **, 0) = arg_sp60;
    M2C_FIELD(arg0, u32 *, 4) = (u32) *arg_sp60;
    M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + farg0);
    return 1U;
}
