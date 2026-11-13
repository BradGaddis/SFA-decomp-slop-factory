#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern const f32 lbl_8038AB70;

void fn_8015EB54(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[60] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f5;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f8;

    fn_8015D25C(&arg_sp10);
    fn_8015CDF8();
    fn_8015CE2C();
    temp_f5 = M2C_FIELD(arg1, f32 *, 4);
    temp_f8 = M2C_FIELD(arg1, f32 *, 0);
    temp_f9 = M2C_FIELD(arg1, f32 *, 8);
    temp_f8_2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) * temp_f9) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) * temp_f8) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) * temp_f5)));
    if (temp_f8_2 != lbl_8038AB70) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f9) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f8) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f5)))) / temp_f8_2);
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f9) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f8) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f5)))) / temp_f8_2);
        M2C_FIELD(arg0, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f9) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f8) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f5)))) / temp_f8_2);
    } else {
        M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_8038AB70;
        M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_8038AB70;
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_8038AB70;
    }
    fn_8015D214((s32) &arg_sp10);
}
