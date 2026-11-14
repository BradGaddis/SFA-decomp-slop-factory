#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;

extern "C" u32 fn_800D9760(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void *arg0, void *arg1) {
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
    f32 temp_f9_2;
    f32 temp_f9;

    if (lbl_803894F0 != farg1) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    return (u32) arg0;
block_2:
    if (!(farg0 <= farg1)) {
        goto block_4;
    }
    temp_f9 = farg0 / farg1;
    temp_f8 = M2C_FIELD(arg1, f32 *, 0);
    temp_f7 = M2C_FIELD(arg1, f32 *, 4);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0xC) - temp_f8;
    temp_f6 = M2C_FIELD(arg1, f32 *, 8);
    temp_f4 = M2C_FIELD(arg1, f32 *, 0x10) - temp_f7;
    temp_f5 = M2C_FIELD(arg1, f32 *, 0x14) - temp_f6;
    sp14 = temp_f3;
    sp18 = temp_f4;
    sp1C = temp_f5;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f8 + ((f32) temp_f3 * temp_f9));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f7 + ((f32) temp_f4 * temp_f9));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f6 + ((f32) temp_f5 * temp_f9));
    return (u32) arg0;
block_4:
    temp_f7_2 = M2C_FIELD(arg1, f32 *, 0xC);
    temp_f3_2 = M2C_FIELD(arg1, f32 *, 0x18) - temp_f7_2;
    temp_f6_2 = M2C_FIELD(arg1, f32 *, 0x10);
    temp_f9_2 = (farg0 - farg1) / (lbl_803894F4 - farg1);
    temp_f5_2 = M2C_FIELD(arg1, f32 *, 0x14);
    sp8 = temp_f3_2;
    temp_f2 = M2C_FIELD(arg1, f32 *, 0x1C) - temp_f6_2;
    temp_f4_2 = M2C_FIELD(arg1, f32 *, 0x20) - temp_f5_2;
    spC = temp_f2;
    sp10 = temp_f4_2;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f7_2 + ((f32) temp_f3_2 * temp_f9_2));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f6_2 + ((f32) temp_f2 * temp_f9_2));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f5_2 + ((f32) temp_f4_2 * temp_f9_2));
    return (u32) arg0;
}
