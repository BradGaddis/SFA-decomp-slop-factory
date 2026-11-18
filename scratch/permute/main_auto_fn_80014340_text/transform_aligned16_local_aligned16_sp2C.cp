#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_80014340(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg0, void *arg1, void *arg2) {
    f32 sp34;
    f32 sp30;
    f32 __attribute__((aligned(16))) sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f6 = M2C_FIELD(arg1, f32 *, 4);
    temp_f13 = M2C_FIELD(arg2, f32 *, 4);
    temp_f9 = M2C_FIELD(arg2, f32 *, 0x10);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0);
    temp_f31 = M2C_FIELD(arg2, f32 *, 0);
    temp_f5 = M2C_FIELD(arg2, f32 *, 0x1C);
    temp_f4 = M2C_FIELD(arg1, f32 *, 0x10);
    temp_f10 = M2C_FIELD(arg2, f32 *, 0xC);
    temp_f6_2 = M2C_FIELD(arg2, f32 *, 0x18);
    temp_f25 = M2C_FIELD(arg1, f32 *, 8);
    temp_f30 = M2C_FIELD(arg2, f32 *, 8);
    temp_f11 = M2C_FIELD(arg2, f32 *, 0x14);
    temp_f23 = M2C_FIELD(arg1, f32 *, 0x1C);
    temp_f12 = (temp_f25 * temp_f30) + ((temp_f3 * temp_f31) + (temp_f6 * temp_f13));
    temp_f8 = (temp_f25 * temp_f11) + ((temp_f3 * temp_f10) + (temp_f6 * temp_f9));
    temp_f24 = M2C_FIELD(arg1, f32 *, 0xC);
    temp_f7 = M2C_FIELD(arg2, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0) = temp_f12;
    temp_f4_2 = (temp_f25 * temp_f7) + ((temp_f3 * temp_f6_2) + (temp_f6 * temp_f5));
    temp_f25_2 = M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 4) = temp_f8;
    temp_f3_2 = (temp_f25_2 * temp_f30) + ((temp_f24 * temp_f31) + (temp_f4 * temp_f13));
    M2C_FIELD(arg0, f32 *, 8) = temp_f4_2;
    temp_f2 = (temp_f25_2 * temp_f11) + ((temp_f24 * temp_f10) + (temp_f4 * temp_f9));
    temp_f27 = M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f3_2;
    temp_f1 = (temp_f25_2 * temp_f7) + ((temp_f24 * temp_f6_2) + (temp_f4 * temp_f5));
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f2;
    temp_f23_2 = M2C_FIELD(arg1, f32 *, 0x28) - M2C_FIELD(arg2, f32 *, 0x28);
    temp_f28 = M2C_FIELD(arg1, f32 *, 0x20);
    temp_f0 = (temp_f28 * temp_f30) + ((temp_f27 * temp_f31) + (temp_f23 * temp_f13));
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f1;
    temp_f24_2 = (temp_f28 * temp_f11) + ((temp_f27 * temp_f10) + (temp_f23 * temp_f9));
    temp_f25_3 = (temp_f28 * temp_f7) + ((temp_f27 * temp_f6_2) + (temp_f23 * temp_f5));
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f0;
    temp_f26 = M2C_FIELD(arg1, f32 *, 0x24) - M2C_FIELD(arg2, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_f24_2;
    temp_f23_3 = M2C_FIELD(arg1, f32 *, 0x2C) - M2C_FIELD(arg2, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f25_3;
    sp8 = temp_f12;
    temp_f10_2 = (temp_f23_3 * temp_f30) + ((temp_f26 * temp_f31) + (temp_f23_2 * temp_f13));
    spC = temp_f8;
    temp_f6_3 = (temp_f23_3 * temp_f11) + ((temp_f26 * temp_f10) + (temp_f23_2 * temp_f9));
    temp_f5_2 = (temp_f23_3 * temp_f7) + ((temp_f26 * temp_f6_2) + (temp_f23_2 * temp_f5));
    sp10 = temp_f4_2;
    M2C_FIELD(arg0, f32 *, 0x24) = temp_f10_2;
    if (M2C_FIELD(arg0, f32 *, 0x24)) M2C_FIELD(arg0, f32 *, 0x28) = temp_f6_3;
    sp14 = temp_f3_2;
    sp18 = temp_f2;
    sp1C = temp_f1;
    sp20 = temp_f0;
    sp24 = temp_f24_2;
    sp28 = temp_f25_3;
    sp2C = temp_f10_2;
    sp30 = temp_f6_3;
    sp34 = temp_f5_2;
    M2C_FIELD(arg0, f32 *, 0x2C) = temp_f5_2;
    return (u32) arg0;
}
