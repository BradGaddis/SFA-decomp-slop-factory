#include "types.h"

typedef struct S_fn_801B7E30_0 {
    s32 f_000;
    s32 f_004;
    u8 pad_008[0x10];
    s32 f_018;
    u8 pad_01C[0x4];
    s32 f_020;
    s32 f_024;
    s32 f_028;
} S_fn_801B7E30_0;

s32 fn_801B7E30(S_fn_801B7E30_0 * __restrict arg0) {
    S_fn_801B7E30_0 *self = arg0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r7_2;
    s32 var_ctr;
    s32 var_r3;
    s32 var_r5;
    s32 var_r6;
    u32 temp_r12_2;
    u8 temp_r0;
    u8 temp_r10;
    u8 temp_r11;
    u8 temp_r12;
    u8 temp_r28;
    u8 temp_r28_2;
    u8 temp_r29;
    u8 temp_r29_2;
    u8 temp_r30;
    u8 temp_r31;
    u8 temp_r31_2;
    u8 temp_r7;
    u8 temp_r8;
    u8 temp_r9;

    temp_r4 = self->f_020;
    var_r5 = self->f_024;
    var_r6 = self->f_028;
    var_r3 = self->f_018;
    var_ctr = 8;
    do {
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
        temp_r7_2 = (((temp_r30 + (temp_r0 + temp_r12 + temp_r31_2 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((temp_r29 + (temp_r30 + temp_r9 + temp_r12 + 2)) << 0x16) & 0xFF000000);
        temp_r12_2 = temp_r29_2 + (M2C_FIELD(var_r5, u8 *, 8) + temp_r28_2 + M2C_FIELD(var_r6, u8 *, 8) + 2);
        var_r5 += temp_r4;
        var_r6 += temp_r4;
        M2C_FIELD(var_r3, s32 *, 4) = (s32) ((((temp_r7_2 & ~0xFF00) | ((temp_r0_2 << 6) & 0xFF00)) & ~0xFF) | ((temp_r12_2 >> 2U) & 0xFF));
        var_r3 += 8;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return var_r3;
}
