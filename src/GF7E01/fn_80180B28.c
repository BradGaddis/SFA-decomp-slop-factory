#include "types.h"

typedef struct S_fn_80180B28_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
} S_fn_80180B28_0;
extern f32 fn_8015EFD0(s32 v);
extern f32 fn_8015F068(u32 x);
extern u8 lbl_802FA2B0[];

void fn_80180B28(S_fn_80180B28_0 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12, f32 arg13, f32 arg14, f32 arg15, f32 arg16, f32 arg17, f32 arg18, f32 arg19, f32 arg20, f32 arg21, f32 arg22, f32 arg23, f32 arg24, f32 arg25, f32 arg26, f32 arg27, f32 arg28, f32 arg29, f32 arg30, f32 arg31) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;

    temp_f31 = fn_8015F068((u32) arg0);
    temp_f1 = fn_8015EFD0((s32) arg0);
    temp_f4 = M2C_FIELD(lbl_802FA2B0, f32 *, 0) * temp_f31;
    temp_f10 = -((M2C_FIELD(lbl_802FA2B0, f32 *, 0x18) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 8) * temp_f1));
    temp_f11 = -((M2C_FIELD(lbl_802FA2B0, f32 *, 0x1C) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 0x10) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 0) * temp_f1));
    temp_f3 = (M2C_FIELD(lbl_802FA2B0, f32 *, 0x14) * temp_f1) + (M2C_FIELD(lbl_802FA2B0, f32 *, 4) * temp_f31);
    M2C_FIELD(lbl_802FA2B0, f32 *, 4) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 0x14) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 4) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x10) = (f32) ((M2C_FIELD(lbl_802FA2B0, f32 *, 0x10) * temp_f1) + temp_f4);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x14) = temp_f3;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x18) = (f32) ((M2C_FIELD(lbl_802FA2B0, f32 *, 0x18) * temp_f1) + (M2C_FIELD(lbl_802FA2B0, f32 *, 8) * temp_f31));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x1C) = (f32) ((M2C_FIELD(lbl_802FA2B0, f32 *, 0x1C) * temp_f1) + (M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) * temp_f31));
    M2C_FIELD(lbl_802FA2B0, f32 *, 8) = temp_f10;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) = temp_f11;
}
