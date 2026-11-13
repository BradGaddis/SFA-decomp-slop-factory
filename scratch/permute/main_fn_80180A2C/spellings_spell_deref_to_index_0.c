#include "types.h"

typedef struct S_fn_80180A2C_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    u8 pad_010[0x10];
    f32 f_020;
    f32 f_024;
    f32 f_028;
    f32 f_02C;
} S_fn_80180A2C_0;
extern f32 fn_8015EFD0(s32 v);
extern f32 fn_8015F068(u32 x);
extern u8 lbl_802FA2B0[];

void fn_80180A2C(S_fn_80180A2C_0 arg0[0], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12, f32 arg13, f32 arg14, f32 arg15, f32 arg16, f32 arg17, f32 arg18, f32 arg19, f32 arg20, f32 arg21, f32 arg22, f32 arg23, f32 arg24, f32 arg25, f32 arg26, f32 arg27, f32 arg28, f32 arg29, f32 arg30, f32 arg31) {
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f31;
    f32 temp_f9;

    temp_f31 = fn_8015F068((u32) arg0);
    temp_f1 = fn_8015EFD0((s32) arg0);
    temp_f28 = M2C_FIELD(lbl_802FA2B0, f32 *, 0x20);
    temp_f12 = M2C_FIELD(lbl_802FA2B0, f32 *, 0x24);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x20) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 0) * temp_f31) - (temp_f28 * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x24) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 4) * temp_f31) - (temp_f12 * temp_f1));
    temp_f9 = (M2C_FIELD(lbl_802FA2B0, f32 *, 0x28) * temp_f31) + (M2C_FIELD(lbl_802FA2B0, f32 *, 8) * temp_f1);
    temp_f10 = (M2C_FIELD(lbl_802FA2B0, f32 *, 0x2C) * temp_f31) + (M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) * temp_f1);
    M2C_FIELD(lbl_802FA2B0, f32 *, 0) = (f32) ((temp_f28 * temp_f31) + (M2C_FIELD(lbl_802FA2B0, f32 *, 0) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 4) = (f32) ((temp_f12 * temp_f31) + (M2C_FIELD(lbl_802FA2B0, f32 *, 4) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x28) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 8) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 0x28) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 0x2C) = (f32) -((M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) * temp_f31) - (M2C_FIELD(lbl_802FA2B0, f32 *, 0x2C) * temp_f1));
    M2C_FIELD(lbl_802FA2B0, f32 *, 8) = temp_f9;
    M2C_FIELD(lbl_802FA2B0, f32 *, 0xC) = temp_f10;
}
