#include "types.h"

void fn_801BCFC8(void * __restrict arg0) {
    void *self = arg0;
    s16 temp_r5;
    s16 temp_r6_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;
    s32 temp_r7;

    temp_r0 = M2C_FIELD(self, s32 *, 0x1D0) + 0xF;
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x1D4) + 0xF;
    temp_r6 = (temp_r0 / 16) * 0x10;
    temp_r5 = ((s32) (temp_r6 + 0x1F) / 32) << 5;
    M2C_FIELD(self, s16 *, 0x2A2) = temp_r5;
    temp_r6_2 = ((s32) (((s32) (((temp_r0 / 2147483648) & 1) + temp_r6) >> 1) + 0x1F) / 32) << 5;
    M2C_FIELD(self, s16 *, 0x2A0) = temp_r6_2;
    temp_r7 = (temp_r0_2 / 16) * 0x10;
    M2C_FIELD(self, s32 *, 0x29C) = (s32) M2C_FIELD(self, s32 *, 0x284);
    M2C_FIELD(self, s32 *, 0x294) = (s32) (M2C_FIELD(self, s32 *, 0x29C) + (temp_r7 * temp_r5));
    M2C_FIELD(self, s32 *, 0x298) = (s32) (M2C_FIELD(self, s32 *, 0x294) + (((s32) (((temp_r0_2 / 2147483648) & 1) + temp_r7) >> 1) * temp_r6_2));
}
