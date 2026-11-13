#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223480;
extern const f32 lbl_803871E8;

u32 fn_8002AAE8(u32 arg0, u32 arg1, f32 farg0, void * __restrict arg_sp0, s32 arg_sp10, M2C_UNK arg_sp14, M2C_UNK arg_sp20, M2C_UNK arg_sp30, s16 arg_sp34, s32 * __restrict arg_sp60) {
    void *self = arg_sp0;
    f32 temp_f1;
    f32 temp_f1_2;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x90 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    temp_f1 = M2C_BITWISE(f32, fn_80066520(arg1, (u32) &arg_sp30, ((s32)0), 0x40CU, farg0));
    if (temp_f1 < (M2C_FIELD(arg1, f32 *, 4) - farg0)) {
        M2C_FIELD(arg0, s32 **, 0) = NULL;
        if ((arg_sp34 == 0x1F) && ((M2C_FIELD(arg1, f32 *, 4) - temp_f1) < lbl_803871E8)) {
            return 0x1FU;
        }
        return 0U;
    }
    if (arg_sp60 == NULL) {
        M2C_FIELD(arg0, s32 **, 0) = NULL;
        return (u32) arg_sp34;
    }
    fn_8015D214(arg_sp60 + 0x40);
    fn_8015EAE8(&arg_sp20, &lbl_80223480);
    temp_f1_2 = M2C_BITWISE(f32, fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_sp20, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    M2C_FIELD(arg0, s32 *, 0x1C) = arg_sp10;
    fn_8015DE64(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EA1C(arg0 + 0x10, (void *) arg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 **, 0) = arg_sp60;
    if (arg_sp60 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) *arg_sp60;
    }
    return (u32) arg_sp34;
}
