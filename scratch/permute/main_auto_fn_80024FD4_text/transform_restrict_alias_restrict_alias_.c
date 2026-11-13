#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_8038709C;

    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
u32 fn_80024FD4(u32 arg0, u32 arg1, f32 farg0, void * __restrict arg_sp0, f32 arg_sp10, M2C_UNK arg_sp20) {
    void *self = arg_sp0;
    f32 temp_f1;
    f32 temp_f1_2;
    u8 *var_r31;
    f32 var_f28;
    s16 temp_r29;
    s32 var_r30;
    void *temp_r4;
    f32 temp_f31;
    void *var_r28;

    u8 *sp;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x90 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    var_r28 = NULL;
    fn_8015E8A8(&arg_sp20, arg0 + 0x10, arg0 + 4);
    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    ((s32)0);
    if (temp_f1 == lbl_8038709C) {
        return 0U;
    }
    var_r31 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    temp_f31 = fn_8015EFD0((s32) arg1);
    var_r30 = 0;
    var_f28 = temp_f1;
    temp_r29 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
loop_11:
    if (var_r30 < temp_r29) {
        temp_r4 = M2C_FIELD(var_r31, void **, 0);
        if (((u32) temp_r4 != 0) && ((u32) M2C_FIELD((u32) temp_r4, u32 *, 0) == (u32) M2C_FIELD((u32) var_r31, u32 *, 4)) && ((u32) M2C_FIELD(arg0, u32 *, 0) != (u32) temp_r4) && (M2C_FIELD(arg0, s32 *, 0x24) & M2C_FIELD((u32) temp_r4, u16 *, 0xC8))) {
            arg_sp10 = M2C_FIELD(var_r31, f32 *, 0x40);
            arg_sp14 = M2C_FIELD(var_r31, f32 *, 0x44);
            arg_sp18 = M2C_FIELD(var_r31, f32 *, 0x48);
            fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 4);
            temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (temp_f1_2 < var_f28) {
                ((s32)0);
                if ((fn_8015ECBC(&arg_sp20, &arg_sp10) / (temp_f1 * temp_f1_2)) == temp_f31) {
                    var_f28 = temp_f1_2;
                    var_r28 = M2C_FIELD(var_r31, void **, 0);
                }
            }
        }
        var_r30 += 1;
        var_r31 += 0xA0;
        goto loop_11;
    }
    if (var_f28 < temp_f1) {
        return (u32) var_r28;
    }
    return 0U;
}
