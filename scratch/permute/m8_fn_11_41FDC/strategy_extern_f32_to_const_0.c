#include "types.h"

__declspec(section ".data") extern const f32 lbl_11_rodata_1680;
__declspec(section ".data") extern const f32 lbl_11_rodata_168C;

void fn_11_41FDC(void *arg0, void *arg1, s32 arg2) {
    u16 s0;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f9;

    temp_f31 = fn_8015EFD0(arg2);
    temp_f1 = fn_8015F068(arg2);
    temp_f11 = M2C_FIELD(arg1, f32 *, 8);
    temp_f6 = M2C_FIELD(arg1, f32 *, 4);
    temp_f4 = temp_f11 * temp_f1;
    temp_f0 = lbl_11_rodata_168C - temp_f31;
    temp_f30 = M2C_FIELD(arg1, f32 *, 0);
    temp_f9 = temp_f6 * temp_f1;
    temp_f1_2 = temp_f30 * temp_f1;
    temp_f12 = temp_f0 * temp_f30;
    temp_f5 = temp_f0 * temp_f6;
    temp_f10 = temp_f0 * temp_f11;
    temp_f3 = (temp_f6 * temp_f12) + temp_f4;
    temp_f6_2 = (temp_f6 * temp_f12) - temp_f4;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f31 + (temp_f30 * temp_f12));
    M2C_FIELD(arg0, f32 *, 4) = temp_f3;
    M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f30 * temp_f10) - temp_f9);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f6_2;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f31 + (temp_f6 * temp_f5));
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((temp_f11 * temp_f5) + temp_f1_2);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) ((temp_f30 * temp_f10) + temp_f9);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) ((temp_f11 * temp_f5) - temp_f1_2);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f31 + (temp_f11 * temp_f10));
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_11_rodata_1680;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_11_rodata_168C;
}
