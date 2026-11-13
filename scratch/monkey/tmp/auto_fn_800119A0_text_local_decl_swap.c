#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 sp24;
extern "C" u32 sp20;
extern "C" u32 sp28;
extern "C" u32 sp18;
extern "C" u32 sp14;
extern "C" u32 sp1C;
extern "C" u32 spC;
extern "C" u32 sp10;
extern "C" u32 unkspC;

extern "C" f32 lbl_80386CA8;

extern "C" u32 fn_800119A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 temp_ret_2;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r31;
    u32 temp_ret;
    u16 s0;
    u32 b0;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(arg1, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(arg1, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(arg1, f32 *, 8));
    temp_f3 = M2C_FIELD(arg0, f32 *, 4);
    temp_r31 = (s32) arg4 >> 1;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0);
    temp_f7 = M2C_FIELD(arg0, f32 *, 8);
    temp_f30 = (temp_f7 * sp10) + ((temp_f6 * sp8) + (temp_f3 * spC));
    temp_f29 = (temp_f7 * sp1C) + ((temp_f6 * sp14) + (temp_f3 * sp18));
    temp_f28 = (temp_f7 * sp28) + ((temp_f6 * sp20) + (temp_f3 * sp24));
    temp_ret_2 = fn_8015F068((u32) temp_r31, (u32) (u64) fn_8001295C((u32) &sp8, arg2, arg3), sp28);
    temp_f1 = M2C_BITWISE(f32, temp_ret_2);
    temp_ret = fn_8015EFD0((u32) temp_r31, (u32) (u64) temp_ret_2, temp_f1);
    temp_f1_2 = (lbl_80386CA8 * M2C_BITWISE(f32, temp_ret)) / (temp_f1 * -temp_f28);
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f30 * temp_f1_2);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f29 * temp_f1_2);
    M2C_FIELD(arg0, f32 *, 8) = temp_f28;
    return temp_ret;
}
