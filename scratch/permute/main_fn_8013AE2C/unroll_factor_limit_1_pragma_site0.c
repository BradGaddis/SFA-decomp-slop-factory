#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_8013AE2C(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp24;
    s32 temp_r3;
    f32 sp18;
    u32 b0;

    u8 *sp20;
    u8 *sp1C;
    u8 *sp2C;
    u8 *sp28;
    sp30 = M2C_FIELD(arg1, f32 *, 0) - *((u8 *)0);
    sp34 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(((u8 *)0), f32 *, 4);
    sp38 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(((u8 *)0), f32 *, 8);
    fn_8013B2EC(&sp30, &sp30);
    PSVECCrossProduct((void *) arg2, &sp30, &sp24);
    fn_8013B2EC(&sp24, &sp24);
    temp_r3 = PSVECCrossProduct(&sp30, &sp24, &sp18);
    M2C_FIELD(arg0, f32 *, 0) = sp24;
    M2C_FIELD(arg0, f32 *, 4) = (float)(u32) (sp28);
    M2C_FIELD(arg0, f32 *, 8) = (float)(u32) (sp2C);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) -((M2C_FIELD(arg1, f32 *, 8) * (u32) sp2C) + ((M2C_FIELD(arg1, f32 *, 0) * sp24) + (M2C_FIELD(arg1, f32 *, 4) * (u32) sp28)));
    M2C_FIELD(arg0, f32 *, 0x10) = sp18;
    M2C_FIELD(arg0, f32 *, 0x14) = (float)(u32) (sp1C);
    M2C_FIELD(arg0, f32 *, 0x18) = (float)(u32) (sp20);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) -((M2C_FIELD(arg1, f32 *, 8) * (u32) sp20) + ((M2C_FIELD(arg1, f32 *, 0) * sp18) + (M2C_FIELD(arg1, f32 *, 4) * (u32) sp1C)));
    M2C_FIELD(arg0, f32 *, 0x20) = sp30;
    M2C_FIELD(arg0, f32 *, 0x24) = sp34;
    M2C_FIELD(arg0, f32 *, 0x28) = sp38;
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) -((M2C_FIELD(arg1, f32 *, 8) * sp38) + ((M2C_FIELD(arg1, f32 *, 0) * sp30) + (M2C_FIELD(arg1, f32 *, 4) * sp34)));
    return (u32) temp_r3;
}
