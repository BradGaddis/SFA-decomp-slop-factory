#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern const f32 lbl_8038AB58;
extern const f32 lbl_8038AB5C;

void fn_8015DD34(f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;

    temp_f1 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * M2C_FIELD(&lbl_802FA0B0, f32 *, 4)));
    if (temp_f1 != lbl_8038AB5C) {
        temp_f0 = lbl_8038AB58 / temp_f1;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * temp_f0);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * temp_f0);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * temp_f0);
    }
    temp_f1_2 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14)));
    if (temp_f1_2 != lbl_8038AB5C) {
        temp_f0_2 = lbl_8038AB58 / temp_f1_2;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * temp_f0_2);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * temp_f0_2);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * temp_f0_2);
    }
    temp_f1_3 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)));
    if (temp_f1_3 != lbl_8038AB5C) {
        temp_f0_3 = lbl_8038AB58 / temp_f1_3;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f0_3);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f0_3);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f0_3);
    }
    temp_f3 = M2C_FIELD(&lbl_802FA0B0, f32 *, 4);
    temp_f5 = M2C_FIELD(&lbl_802FA0B0, f32 *, 8);
    temp_f4 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = temp_f3;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = temp_f5;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = temp_f4;
}
