#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1680;
__declspec(section ".data") extern f32 lbl_11_rodata_168C;
__declspec(section ".data") extern f32 lbl_11_rodata_1690;
__declspec(section ".data") extern f32 lbl_11_rodata_1694;

    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
f32 fn_11_418AC(void * __restrict arg0, void const * __restrict arg1, u32 arg3, f32 farg0, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp20, f32 arg_sp28, M2C_UNK arg_sp30) {
    void *self = arg0;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r3_3;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 var_r29;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xA0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x2C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x30) = (s32) saved_reg_r28;
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 == 0) {
        return lbl_11_rodata_1690;
    }
    fn_8015E8A8(&arg_sp20, temp_r3 + 0x80, self);
    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (lbl_11_rodata_1680 == temp_f1) {
        return lbl_11_rodata_1680;
    }
    temp_r3_2 = fn_8015F1BC(arg_sp20, arg_sp28, ((s32)0)) - M2C_FIELD(arg1, s32 *, 4);
    if (((s32) temp_r3_2 < (s32) ((s32) ((arg3 >> 0x1FU) + arg3) >> 1)) || (temp_r3_3 = -(s32) arg3, (((s32) temp_r3_2 > (s32) (u16) ((s32) (((u32) temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1)) != 0))) {
        var_r29 = 1U;
        arg_sp10 = M2C_FIELD(temp_r3, f32 *, 0x80);
        temp_f1_2 = M2C_FIELD(temp_r3, f32 *, 0x84);
        arg_sp14 = temp_f1_2;
        arg_sp18 = M2C_FIELD(temp_r3, f32 *, 0x88);
        if ((M2C_FIELD & 0xFF)(temp_r3, u8 *, 4) == 7) {
            arg_sp14 = temp_f1_2 + lbl_11_rodata_1694;
        } else {
            arg_sp14 = temp_f1_2 + lbl_11_rodata_168C;
        }
        fn_8015E8A8(&arg_sp20, &arg_sp10, self);
        if (lbl_11_rodata_1680 == M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)))) {
            return lbl_11_rodata_1680;
        }
        fn_8015E904(&arg_sp20, &arg_sp20);
        arg_sp10 = M2C_FIELD(self, f32 *, 0);
        temp_f0 = M2C_FIELD(self, f32 *, 4);
        arg_sp14 = temp_f0;
        arg_sp18 = M2C_FIELD(self, f32 *, 8);
        arg_sp14 = lbl_11_rodata_168C + temp_f0;
        if (temp_f1 > farg0) {
            return lbl_11_rodata_1690;
        }
        if (M2C_BITWISE(f32, fn_80061F84((u32) &arg_sp10, (u32) &arg_sp20, (u32) &arg_sp30, 0U, 0x20U, lbl_11_rodata_168C, temp_f1, ((s32)0), ((s32)0), ((s32)0))) > lbl_11_rodata_1680) {
            var_r29 = 0U;
        }
        if (var_r29 == 1U) {
            return temp_f1;
        }
        return lbl_11_rodata_1690;
    }
    return lbl_11_rodata_1690;
}
