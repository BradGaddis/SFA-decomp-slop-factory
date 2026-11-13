#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_11_data_C0;
__declspec(section ".data") extern f32 lbl_11_rodata_7AC;

    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp14;
void fn_11_78E0(u8 * __restrict arg0, void * __restrict arg1, void * __restrict arg2, s32 arg3, void * __restrict arg_sp0, s16 arg_sp10, u16 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50, M2C_UNK arg_sp90, M2C_UNK arg_spD0) {
    u8 *self = arg0;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    s16 var_r3;
    u16 var_r3_2;
    void *temp_r31;

    u8 *sp;
    u32 saved_reg_f26;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x190 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(sp, f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(sp, f64 *, -0x60) = (f64) saved_reg_f26;
    temp_r31 = (u8 *)&lbl_11_data_C0 + (M2C_FIELD(self, s32 *, 0x114) * 0x50);
    fn_801269FC(NULL, &arg_sp30);
    if ((s32) M2C_FIELD(temp_r31, s32 *, 8) != 0) {
        var_r3 = (s16) M2C_FIELD(arg1, s32 *, 0);
    } else {
        var_r3 = 0;
    }
    arg_sp10 = var_r3;
    arg_sp10 = 0;
    arg_sp14 = 0;
    fn_80014E84((u32) &arg_sp50, (u32) &arg_sp10, 2U, 0U);
    arg_sp18 = 0U;
    var_r3_2 = M2C_FIELD(arg1, s32 *, 4) - M2C_FIELD(arg2, s32 *, 4);
    if ((s32) var_r3_2 >= 0x8000) {
        var_r3_2 += 0xFFFF0000;
    }
    arg_sp18 = var_r3_2;
    arg_sp1C = 0;
    fn_80014E84((u32) &arg_sp90, (u32) &arg_sp18, 2U, 0U);
    arg_sp18 = (u16) M2C_FIELD(arg2, s32 *, 0);
    arg_sp18 = (u16) M2C_FIELD(arg2, s32 *, 4);
    arg_sp1C = (s16) M2C_FIELD(arg2, s32 *, 8);
    fn_80014E84((u32) &arg_spD0, (u32) &arg_sp18, 2U, 0U);
    temp_f4 = M2C_FIELD(temp_r31, f32 *, 0x34) + (M2C_FIELD(temp_r31, f32 *, 0x24) + (M2C_FIELD(self, f32 *, 0x84) + M2C_FIELD(temp_r31, f32 *, 0x14)));
    temp_f2 = arg_sp30 - M2C_FIELD(self, f32 *, 0x80);
    arg_sp48 = arg_sp38 - M2C_FIELD(self, f32 *, 0x88);
    arg_sp40 = temp_f2;
    arg_sp44 = arg_sp34 - temp_f4;
    arg_sp28 = M2C_BITWISE(f32, fn_8015ECE4(arg_sp34, temp_f2, arg_sp30, temp_f4));
    arg_sp20 = lbl_11_rodata_7AC;
    arg_sp24 = lbl_11_rodata_7AC;
    fn_80015884(&arg_sp20, &arg_sp20, &arg_sp50);
    fn_80015884(&arg_sp20, &arg_sp20, &arg_sp90);
    fn_80015884(&arg_sp20, &arg_sp20, &arg_spD0);
    temp_f3 = M2C_FIELD(temp_r31, f32 *, 0x3C);
    temp_f31 = arg_sp20;
    temp_f30 = arg_sp24;
    temp_f29 = arg_sp28;
    arg_sp20 = M2C_FIELD(temp_r31, f32 *, 0x30);
    arg_sp24 = M2C_FIELD(temp_r31, f32 *, 0x34);
    arg_sp28 = M2C_FIELD(temp_r31, f32 *, 0x38);
    if (temp_f3 != lbl_11_rodata_7AC) {
        if (arg3 & 1) {
            arg_sp20 = temp_f3;
        } else {
            arg_sp20 = -temp_f3;
        }
    }
    fn_80015884(&arg_sp20, &arg_sp20, &arg_sp50);
    arg_sp20 += M2C_FIELD(temp_r31, f32 *, 0x20);
    arg_sp24 += M2C_FIELD(temp_r31, f32 *, 0x24);
    arg_sp28 += M2C_FIELD(temp_r31, f32 *, 0x28);
    fn_80015884(&arg_sp20, &arg_sp20, &arg_sp90);
    arg_sp20 += M2C_FIELD(temp_r31, f32 *, 0x10);
    arg_sp24 += M2C_FIELD(temp_r31, f32 *, 0x14);
    arg_sp28 += M2C_FIELD(temp_r31, f32 *, 0x18);
    fn_80015884(&arg_sp20, &arg_sp20, &arg_spD0);
    temp_f28 = arg_sp20 + M2C_FIELD(self, f32 *, 0x80);
    temp_f27 = arg_sp24 + M2C_FIELD(self, f32 *, 0x84);
    temp_f26 = arg_sp28 + M2C_FIELD(self, f32 *, 0x88);
    fn_8015D1C4();
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(self + 0x160);
    M2C_FIELD(self, f32 *, 0x1D0) = temp_f28;
    M2C_FIELD(self, f32 *, 0x1D4) = temp_f27;
    M2C_FIELD(self, f32 *, 0x1D8) = temp_f26;
    M2C_FIELD(self, f32 *, 0x1C0) = temp_f31;
    M2C_FIELD(self, f32 *, 0x1C4) = temp_f30;
    M2C_FIELD(self, f32 *, 0x1C8) = temp_f29;
    M2C_FIELD(self, f32 *, 0x1B0) = arg_sp40;
    M2C_FIELD(self, f32 *, 0x1B4) = arg_sp44;
    M2C_FIELD(self, f32 *, 0x1B8) = arg_sp48;
}
