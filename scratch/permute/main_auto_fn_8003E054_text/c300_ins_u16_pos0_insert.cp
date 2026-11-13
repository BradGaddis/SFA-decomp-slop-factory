#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_auto_fn_8003E054_text_0 {
    u16 s0;
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x4];
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
    f32 f_024;
    s32 f_028;
    s32 f_02C;
    f32 f_030;
    f32 f_034;
    f32 f_038;
    f32 f_03C;
    s32 f_040;
    s32 f_044;
} S_auto_fn_8003E054_text_0;
extern "C" s32 fn_8016F89C(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" const f32 lbl_80387520;
extern "C" const f32 lbl_80387524;
extern "C" const f32 lbl_80387528;
extern "C" const f32 lbl_80387534;
extern "C" const f64 lbl_80387538;
extern "C" u8 lbl_802B2AB0[];

extern "C" s32 fn_8003E054(S_auto_fn_8003E054_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11) {
    f32 temp_f1;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    u8 temp_r6;

    temp_r6 = (u8) ((u32) arg0 >> 8U);
    temp_f7 = (f32) ((u32) arg0 >> 0x18U) / lbl_80387534;
    temp_f6 = (f32) (u8) ((u32) arg0 >> 0x10U) / lbl_80387534;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0) = farg0;
    M2C_FIELD(lbl_802B2AB0, s32 *, 0x44) = 0x10000002;
    M2C_FIELD(lbl_802B2AB0, f32 *, 4) = farg1;
    temp_f5 = (f32) temp_r6;
    M2C_FIELD(lbl_802B2AB0, f32 *, 8) = (f32) lbl_80387524;
    temp_f1 = temp_f5 / lbl_80387534;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x10) = (f32) lbl_80387520;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x14) = (f32) lbl_80387520;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x18) = (f32) lbl_80387528;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x1C) = (f32) lbl_80387528;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x20) = farg2;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x24) = farg3;
    M2C_FIELD(lbl_802B2AB0, s32 *, 0x28) = 0;
    M2C_FIELD(lbl_802B2AB0, s32 *, 0x2C) = 0;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x30) = temp_f7;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x34) = temp_f6;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x38) = temp_f1;
    M2C_FIELD(lbl_802B2AB0, f32 *, 0x3C) = (f32) ((f32) (u8) arg0 / lbl_80387534);
    M2C_FIELD(lbl_802B2AB0, s32 *, 0x40) = 0x01020004;
    return fn_8016F89C((s32) lbl_802B2AB0, 0x01020000, (s32) (u8) arg0, (s32) temp_r6, 0x43300000, 0, 0x10000002, temp_f1, farg1, farg2, farg3, temp_f5, temp_f6, temp_f7, lbl_80387534);
}
