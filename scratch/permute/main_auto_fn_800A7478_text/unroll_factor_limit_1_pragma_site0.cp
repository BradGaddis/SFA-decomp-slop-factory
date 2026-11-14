#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
extern "C" void *__restrict lbl_80386AF0;

extern "C" u32 fn_800A7478(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2) {
    u16 s0;
    s32 __attribute__((aligned(16))) temp_r3_2;
    s16 temp_r4_2;
    s32 temp_r9_3;
    s32 temp_r7;
    s8 *temp_r25;
    s8 *temp_r27;
    s8 *temp_r27_2;
    s8 *temp_r3;
    s8 *temp_r3_3;
    s8 *temp_r4;
    s8 *temp_r4_3;
    s8 *temp_r5;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r6_2;
    s8 *temp_r5_5;
    s8 *temp_r5_6;
    s8 *temp_r5_7;
    s8 *temp_r6;
    s8 *temp_r5_4;
    s8 *temp_r6_3;
    s8 *temp_r6_4;
    s8 *temp_r6_5;
    s8 *temp_r6_6;
    s8 *temp_r9_2;
    s8 *temp_r9;

    temp_r9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r9 + 1);
    *temp_r9 = 0x80;
    temp_r25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r25 + 2);
    *temp_r25 = 4;
    temp_r27 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27 + 2);
    *temp_r27 = (s16) arg0;
    temp_r27_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_2 + 2);
    *temp_r27_2 = (s16) arg1;
    temp_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4 + 2);
    temp_r3_2 = (s16) (((f32) (s16) arg4 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s16) arg0);
    *temp_r4 = 0;
    temp_r9_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r9_2 + 2);
    *temp_r9_2 = (s16) arg2;
    temp_r5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5 + 2);
    temp_r4_2 = (s16) (((f32) (s16) arg5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x24)) + (f32) (s16) arg1);
    *temp_r5 = (s16) arg3;
    temp_r9_3 = (s16) arg4 + arg2;
    temp_r7 = (s16) arg5 + arg3;
    temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 2);
    *temp_r6 = temp_r3_2;
    temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 2);
    *temp_r6_2 = (u16) (s16) arg1;
    temp_r6_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_3 + 2);
    *temp_r6_3 = 0;
    temp_r6_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_4 + 2);
    *temp_r6_4 = temp_r9_3;
    temp_r6_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_5 + 2);
    *temp_r6_5 = (u16) (s16) arg3;
    temp_r6_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_6 + 2);
    *temp_r6_6 = temp_r3_2;
    temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 2);
    *temp_r5_2 = temp_r4_2;
    temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 2);
    *temp_r5_3 = 0;
    temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 2);
    *temp_r5_4 = temp_r9_3;
    temp_r5_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_5 + 2);
    *temp_r5_5 = temp_r7;
    temp_r5_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_6 + 2);
    *temp_r5_6 = (u16) (s16) arg0;
    temp_r5_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_7 + 2);
    *temp_r5_7 = temp_r4_2;
    temp_r4_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_3 + 2);
    *temp_r4_3 = 0;
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 2);
    *temp_r3_3 = (u16) (s16) arg2;
    temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 2);
    *temp_r3 = temp_r7;
    return (u32) temp_r3;
}
