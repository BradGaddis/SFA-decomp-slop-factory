#include "types.h"


void fn_801B7E30(void * __restrict arg0) {
    void *self = arg0;
    s32 temp_r0_2;
    s32 temp_r4;
    u8 temp_r28;
    u8 temp_r11;
    u8 temp_r9;
    u8 temp_r0;
    u8 temp_r10;
    s32 var_ctr;
    u8 temp_r12;
    s32 temp_r7_2;
    u8 temp_r28_2;
    u8 temp_r29;
    u8 temp_r29_2;
    u8 temp_r30;
    u8 temp_r31;
    u8 temp_r31_2;
    u8 temp_r7;
    u8 temp_r8;
    u32 temp_r12_2;
    u8 *var_r3;
    u8 *var_r6;
    u8 *var_r5;

    temp_r4 = M2C_FIELD(self, s32 *, 0x20);
    var_r5 = M2C_FIELD(self, void **, 0x24);
    var_r6 = M2C_FIELD(self, void **, 0x28);
    var_r3 = M2C_FIELD(self, void **, 0x18);
    var_ctr = 8;
loop_1:
    M2C_PREFETCH(var_r6 + temp_r4);
    temp_r10 = M2C_FIELD(var_r5, u8 *, 1);
    temp_r7 = M2C_FIELD(var_r6, u8 *, 1);
    temp_r31 = M2C_FIELD(var_r5, u8 *, 2);
    temp_r11 = M2C_FIELD(var_r6, u8 *, 2);
    temp_r28 = M2C_FIELD(var_r5, u8 *, 3);
    temp_r8 = M2C_FIELD(var_r6, u8 *, 3);
    temp_r29 = M2C_FIELD(var_r5, u8 *, 4);
    temp_r9 = M2C_FIELD(var_r6, u8 *, 4);
    temp_r30 = M2C_FIELD(var_r5, u8 *, 5);
    temp_r12 = M2C_FIELD(var_r6, u8 *, 5);
    temp_r0 = M2C_FIELD(var_r5, u8 *, 6);
    temp_r31_2 = M2C_FIELD(var_r6, u8 *, 6);
    temp_r29_2 = M2C_FIELD(var_r5, u8 *, 7);
    temp_r28_2 = M2C_FIELD(var_r6, u8 *, 7);
    M2C_FIELD(var_r3, s32 *, 0) = (s32) ((((((((temp_r10 + (temp_r31 + temp_r7 + temp_r11 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((M2C_FIELD(var_r5, u8 *, 0) + (temp_r10 + M2C_FIELD(var_r6, u8 *, 0) + temp_r7 + 2)) << 0x16) & 0xFF000000)) & ~0xFF00) | (((temp_r31 + (temp_r28 + temp_r11 + temp_r8 + 2)) << 6) & 0xFF00)) & ~0xFF) | (((u32) (temp_r28 + (temp_r29 + temp_r8 + temp_r9 + 2)) >> 2U) & 0xFF));
    temp_r0_2 = temp_r0 + (temp_r29_2 + temp_r31_2 + temp_r28_2 + 2);
    temp_r7_2 = (((temp_r30 + (temp_r12 + temp_r0 + temp_r31_2 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((temp_r29 + (temp_r9 + temp_r30 + temp_r12 + 2)) << 0x16) & 0xFF000000);
    temp_r12_2 = temp_r29_2 + (M2C_FIELD(var_r5, u8 *, 8) + temp_r28_2 + M2C_FIELD(var_r6, u8 *, 8) + 2);
    var_r5 += temp_r4;
    var_r6 += temp_r4;
    M2C_FIELD(var_r3, s32 *, 4) = (s32) ((((temp_r7_2 & ~0xFF00) | ((temp_r0_2 << 6) & 0xFF00)) & ~0xFF) | ((temp_r12_2 >> 2U) & 0xFF));
    var_r3 += 8;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    return;
}
