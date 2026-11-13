#include "types.h"

typedef struct S_fn_801BCEF0_0 {
    u8 pad_000[0x2A0];
    s16 f_2A0;
    u8 pad_2A2[0x96];
    s32 f_338;
} S_fn_801BCEF0_0;
typedef struct S_fn_801BCEF0_2 {
    u8 pad_000[0x40];
    s32 f_040;
    u8 pad_044[0xE0];
    s32 f_124;
    u8 pad_128[0x4];
    s32 f_12C;
    u8 pad_130[0x4];
    u8 * f_134;
    u8 pad_138[0x4];
    s32 f_13C;
    u8 pad_140[0x4];
    u8 * f_144;
    u8 pad_148[0x4];
    s32 f_14C;
    u8 pad_150[0x144];
    u8 * f_294;
    u8 * f_298;
    u8 * f_29C;
    u8 pad_2A0[0x2];
    s16 f_2A2;
    u8 pad_2A4[0x98];
    s32 f_33C;
} S_fn_801BCEF0_2;
extern s32 fn_801BCD74(s32, s32, s32, s32, s32, s32, s32, s32);

void fn_801BCEF0(S_fn_801BCEF0_0 * __restrict arg0, s32 arg1, S_fn_801BCEF0_2 * __restrict arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    S_fn_801BCEF0_0 *self = arg0;
    s16 temp_r10;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r9;

    temp_r7 = self->f_338;
    temp_r6 = M2C_FIELD(self, s32 *, 0x33C);
    temp_r10 = M2C_FIELD(self, s16 *, 0x2A2);
    temp_r8 = temp_r6 * 0x10;
    temp_r9 = (temp_r6 * 8) + (temp_r7 * 8 * self->f_2A0);
    M2C_FIELD(self, s32 *, 0x124) = (s32) (M2C_FIELD(self, s32 *, 0x294) + temp_r9);
    M2C_FIELD(self, s32 *, 0x12C) = (s32) (M2C_FIELD(self, s32 *, 0x298) + temp_r9);
    temp_r7_2 = temp_r8 + (temp_r7 * 0x10 * temp_r10);
    M2C_FIELD(self, s32 *, 0x134) = (s32) (M2C_FIELD(self, s32 *, 0x29C) + temp_r7_2);
    M2C_FIELD(self, s32 *, 0x13C) = (s32) (M2C_FIELD(self, s32 *, 0x134) + 8);
    M2C_FIELD(self, s32 *, 0x144) = (s32) (M2C_FIELD(self, s32 *, 0x134) + (temp_r10 * 8));
    temp_r6_2 = M2C_FIELD(self, s32 *, 0x144);
    M2C_FIELD(self, s32 *, 0x14C) = (s32) (temp_r6_2 + 8);
    fn_801BCD74((s32) (self + 0x380), (s32) &self->pad_000[0x120], M2C_FIELD(self, s32 *, 0x40), temp_r6_2, temp_r7_2, temp_r8, temp_r9, (s32) temp_r10);
}
