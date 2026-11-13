#include "types.h"

extern u8 lbl_21_bss_18[];
extern u8 lbl_21_rodata_E8[];

s32 fn_21_7CC0(s32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u16 s0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;

    temp_f3 = M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x40) * M2C_FIELD(lbl_21_bss_18, f32 *, 0x388);
    temp_f1_2 = (f32) M2C_FIELD(lbl_21_bss_18, s32 *, 0x380);
    M2C_FIELD(lbl_21_bss_18, s32 *, 0x380) = 0;
    M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) = temp_f3;
    temp_f1_3 = temp_f3 + temp_f1_2;
    M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) = temp_f1_3;
    if (temp_f1_3 > M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x44)) {
        M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) = (f32) M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x44);
    }
    if (M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) < M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x48)) {
        M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) = (f32) M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x48);
    }
    temp_f1 = ((M2C_FIELD(lbl_21_bss_18, f32 *, 0x388) - M2C_FIELD(lbl_21_bss_18, f32 *, 0x38C)) * M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x4C)) + M2C_FIELD(lbl_21_bss_18, f32 *, 0x38C);
    M2C_FIELD(lbl_21_bss_18, f32 *, 0x38C) = temp_f1;
    return (s32) (M2C_FIELD(lbl_21_rodata_E8, f32 *, 0x50) * temp_f1);
}
