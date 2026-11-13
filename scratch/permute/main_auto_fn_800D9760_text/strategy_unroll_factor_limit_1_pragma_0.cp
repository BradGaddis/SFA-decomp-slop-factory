#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;

extern "C" void fn_800D9760(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;

    if (lbl_803894F0 == farg1) {
        *((u8 *)0) = *((u8 *)0);
        M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) M2C_FIELD(((u8 *)0), s32 *, 4);
        M2C_FIELD(((u8 *)0), s32 *, 8) = (s32) M2C_FIELD(((u8 *)0), s32 *, 8);
        return;
    }
    ((s32)0);
    if (farg0 == farg1) {
        temp_f9 = farg0 / farg1;
        temp_f8 = *((u8 *)0);
        temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 4);
        temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 0xC) - temp_f8;
        temp_f6 = M2C_FIELD(((u8 *)0), f32 *, 8);
        temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 0x10) - temp_f7;
        temp_f5 = M2C_FIELD(((u8 *)0), f32 *, 0x14) - temp_f6;
        sp14 = temp_f3;
        sp18 = temp_f4;
        sp1C = temp_f5;
        *((u8 *)0) = temp_f8 + ((f32) temp_f3 * temp_f9);
        M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) (temp_f7 + ((f32) temp_f4 * temp_f9));
        M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) (temp_f6 + ((f32) temp_f5 * temp_f9));
        return;
    }
    temp_f7_2 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    temp_f3_2 = M2C_FIELD(((u8 *)0), f32 *, 0x18) - temp_f7_2;
    temp_f6_2 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    temp_f9_2 = (farg0 - farg1) / (lbl_803894F4 - farg1);
    temp_f5_2 = M2C_FIELD(((u8 *)0), f32 *, 0x14);
    sp8 = temp_f3_2;
    temp_f2 = M2C_FIELD(((u8 *)0), f32 *, 0x1C) - temp_f6_2;
    temp_f4_2 = M2C_FIELD(((u8 *)0), f32 *, 0x20) - temp_f5_2;
    spC = temp_f2;
    sp10 = temp_f4_2;
    *((u8 *)0) = temp_f7_2 + ((f32) temp_f3_2 * temp_f9_2);
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) (temp_f6_2 + ((f32) temp_f2 * temp_f9_2));
    M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) (temp_f5_2 + ((f32) temp_f4_2 * temp_f9_2));
}
