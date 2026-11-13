#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern const f32 lbl_16_rodata_340;
__declspec(section ".data") extern const f32 lbl_16_rodata_348;
__declspec(section ".data") extern const f32 lbl_16_rodata_34C;
__declspec(section ".data") extern const f32 lbl_16_rodata_350;
__declspec(section ".data") extern f32 lbl_16_rodata_360;
__declspec(section ".data") extern const f32 lbl_16_rodata_364;
extern const f32 lbl_80385B08;

    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp40;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp30;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_sp28;
f32 fn_16_55B8(u8 * __restrict arg0, void * __restrict arg1, f32 farg0, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, s32 arg_sp20, M2C_UNK arg_sp4C, s16 arg_sp50) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f4;
    u32 b0;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xB0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    ((s32)0);
    if (M2C_FIELD(self, f32 *, 0x34) == lbl_16_rodata_340) {
        return lbl_16_rodata_340;
    }
    temp_f1 = M2C_FIELD(arg1, f32 *, 4);
    arg_sp10 = M2C_FIELD(arg1, f32 *, 0);
    arg_sp14 = temp_f1;
    arg_sp18 = M2C_FIELD(arg1, f32 *, 8);
    arg_sp14 = lbl_16_rodata_350 + M2C_BITWISE(f32, fn_80066520((u32) &arg_sp10, (u32) &arg_sp4C, M2C_FIELD(self, u32 *, 0), 1U, temp_f1));
    M2C_FIELD(self, f32 *, 0x50) = arg_sp10;
    M2C_FIELD(self, f32 *, 0x54) = fn_800317AC(0x2F8, (s32) &lbl_16_rodata_350, ((s32)0), ((s32)0));
    M2C_FIELD(self, f32 *, 0x58) = arg_sp18;
    M2C_FIELD(self, s32 *, 0x6C) = (s32) arg_sp50;
    M2C_FIELD(self, f32 *, 0x34) = (f32) ((farg0 * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x34));
    temp_f2 = M2C_FIELD(self, f32 *, 0x34);
    ((s32)0);
    if (temp_f2 == lbl_16_rodata_340) {
        M2C_FIELD(self, f32 *, 0x34) = (f32) lbl_16_rodata_340;
        M2C_FIELD(self, f32 *, 0x20) = (f32) M2C_FIELD(self, f32 *, 0x50);
        M2C_FIELD(self, f32 *, 0x24) = (f32) M2C_FIELD(self, f32 *, 0x54);
        M2C_FIELD(self, f32 *, 0x28) = (f32) M2C_FIELD(self, f32 *, 0x58);
        return lbl_16_rodata_340;
    }
    temp_f31 = (f32) M2C_BITWISE(f64, fn_801FFB30(lbl_16_rodata_360 * temp_f2 * lbl_16_rodata_34C));
    temp_f30 = (f32) M2C_BITWISE(f64, fn_801FFB30(lbl_16_rodata_360 * M2C_FIELD(self, f32 *, 0x34)));
    fn_8015E8A8(&arg_sp10, self + 0x50, self + 0x40);
    temp_f3 = arg_sp10 * temp_f31;
    temp_f5 = arg_sp14 * temp_f31;
    temp_f4 = arg_sp18 * temp_f31;
    arg_sp10 = temp_f3;
    arg_sp14 = temp_f5;
    arg_sp18 = temp_f4;
    temp_f3_2 = temp_f3 + M2C_FIELD(self, f32 *, 0x40);
    arg_sp10 = temp_f3_2;
    temp_f2_2 = temp_f5 + M2C_FIELD(self, f32 *, 0x44);
    arg_sp14 = temp_f2_2;
    arg_sp14 = (lbl_16_rodata_350 * temp_f30) + temp_f2_2;
    arg_sp18 = temp_f4 + M2C_FIELD(self, f32 *, 0x48);
    M2C_FIELD(self, f32 *, 0x20) = temp_f3_2;
    M2C_FIELD(self, f32 *, 0x24) = arg_sp14;
    M2C_FIELD(self, f32 *, 0x28) = arg_sp18;
    arg_sp20 = 0;
    arg_sp44 = 0x50;
    arg_sp48 = 0x63;
    arg_sp48 = 5;
    arg_sp40 = 1;
    arg_sp24 = arg_sp10;
    arg_sp28 = arg_sp14;
    arg_sp2C = arg_sp18;
    arg_sp30 = lbl_16_rodata_364;
    fn_80025494((u32) &arg_sp20, arg_sp18);
    return lbl_16_rodata_348;
}
