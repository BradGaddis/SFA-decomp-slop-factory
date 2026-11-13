#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern volatile f32 lbl_80389C00;
extern f32 lbl_80389C04;

u32 fn_800FA77C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u16 s0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    u32 b0;
    f32 temp_f7;

    temp_f6 = farg0 * farg0;
    temp_f3 = lbl_80389C00 - farg0;
    temp_f5 = temp_f3 * temp_f3;
    temp_f8 = temp_f5 * temp_f3;
    temp_f2 = lbl_80389C04 * temp_f3 * temp_f6;
    temp_f7 = lbl_80389C04 * temp_f5 * farg0;
    temp_f1 = temp_f6 * farg0;
    temp_f4 = (temp_f1 * (f32) M2C_FIELD(((u8 *)0), s32 *, 4)) + (((f32) M2C_FIELD(((u8 *)0), s32 *, 4) * temp_f2) + ((temp_f8 * (f32) M2C_FIELD(((u8 *)0), s32 *, 4)) + ((f32) M2C_FIELD(((u8 *)0), s32 *, 4) * temp_f7)));
    *((u8 *)0) = (s32) ((temp_f1 * (f32) *((u8 *)0)) + (((f32) *((u8 *)0) * temp_f2) + ((temp_f8 * (f32) *((u8 *)0)) + ((f32) *((u8 *)0) * temp_f7))));
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) temp_f4;
    M2C_FIELD(((u8 *)0), s32 *, 8) = (s32) ((temp_f1 * (f32) M2C_FIELD(((u8 *)0), s32 *, 8)) + (((f32) M2C_FIELD(((u8 *)0), s32 *, 8) * temp_f2) + ((temp_f8 * (f32) M2C_FIELD(((u8 *)0), s32 *, 8)) + ((f32) M2C_FIELD(((u8 *)0), s32 *, 8) * temp_f7))));
    return (u32) (s32) temp_f4;
}
