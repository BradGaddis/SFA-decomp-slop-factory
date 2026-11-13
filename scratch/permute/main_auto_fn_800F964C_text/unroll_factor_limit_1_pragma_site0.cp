#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(f32, M2C_UNK);
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);

extern "C" u32 sp18;
extern "C" u32 sp14;

extern "C" const f32 lbl_80389BE0;
extern "C" f32 lbl_80389BE4;

extern "C" u32 fn_800F964C(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    M2C_UNK sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r0;
    s32 temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;

    temp_r3_2 = fn_80015AB8(0U);
    temp_r4 = MULT_HI(0x51EB851F, temp_r3_2);
    *((s32 *) &sp20) = lbl_80389BE4;
    temp_r0 = temp_r4 >> 5;
    sp1C = lbl_80389BE4;
    sp24 = ((farg1 - farg0) * ((f32) ((temp_r3_2 - ((temp_r0 + ((u32) temp_r0 >> 0x1FU)) * 0x64)) + 1) / lbl_80389BE0)) + farg0;
    spA = fn_80015AB8(0U);
    sp8 = fn_80015AB8(0U);
    spC = 0;
    temp_r3 = fn_800131C4(M2C_BITWISE(f32, fn_8001295C((u32) &sp28, (u32) &sp8, 4U)), M2C_ERROR(/* Read from unset register $f2 */));
    M2C_FIELD(arg1, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + sp10);
    M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + sp14);
    M2C_FIELD(arg1, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + sp18);
    return temp_r3;
}
