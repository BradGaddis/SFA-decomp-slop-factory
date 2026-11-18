#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

void fn_801BD0EC(void *__restrict arg0) {
    s32 temp_r0;
    s32 temp_r9_4;
    s32 var_ctr;
    s32 var_r4;
    u32 temp_r12_4;
    u8 temp_r10;
    u8 temp_r10_2;
    u8 temp_r11;
    u8 temp_r11_2;
    u8 temp_r11_3;
    u8 temp_r12;
    u8 temp_r7_2;
    u8 temp_r12_3;
    u8 temp_r21;
    u8 temp_r21_2;
    u8 temp_r21_3;
    u8 temp_r22;
    u8 temp_r22_2;
    u8 temp_r22_3;
    u8 temp_r23;
    u8 temp_r24;
    u8 temp_r25;
    u8 temp_r26;
    u8 temp_r26_2;
    u8 temp_r27;
    u8 temp_r8;
    u8 temp_r28;
    u8 temp_r7;
    u8 temp_r9_3;
    u8 temp_r27_2;
    u8 temp_r8_2;
    u8 temp_r8_3;
    u8 temp_r9;
    u8 temp_r9_2;
    u8 temp_r12_2;
    u32 b0;
    u8 *var_r3;
    u8 *var_r6;
    u8 *var_r5;

    var_r4 = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    var_r5 = M2C_FIELD(arg0, void **, 0x24);
    var_r6 = M2C_FIELD(arg0, void **, 0x28);
    var_r3 = M2C_FIELD(arg0, void **, 0x18);
    var_ctr = 0x10;
    do {
        M2C_PREFETCH(temp_r0 + var_r6);
        temp_r11 = M2C_FIELD(var_r6, u8 *, 1);
        temp_r9 = M2C_FIELD(var_r5, u8 *, 2);
        temp_r12 = M2C_FIELD(var_r5, u8 *, 1);
        temp_r22 = M2C_FIELD(var_r6, u8 *, 2);
        temp_r21 = M2C_FIELD(var_r5, u8 *, 3);
        temp_r28 = M2C_FIELD(var_r6, u8 *, 5);
        temp_r11_2 = M2C_FIELD(var_r6, u8 *, 3);
        temp_r7 = M2C_FIELD(var_r5, u8 *, 6);
        temp_r26 = M2C_FIELD(var_r5, u8 *, 4);
        temp_r22_2 = M2C_FIELD(var_r6, u8 *, 4);
        temp_r27 = M2C_FIELD(var_r5, u8 *, 5);
        temp_r25 = M2C_FIELD(var_r6, u8 *, 6);
        temp_r8 = M2C_FIELD(var_r5, u8 *, 7);
        temp_r21_2 = M2C_FIELD(var_r6, u8 *, 7);
        temp_r9_2 = M2C_FIELD(var_r5, u8 *, 8);
        temp_r24 = M2C_FIELD(var_r6, u8 *, 8);
        temp_r10 = M2C_FIELD(var_r5, u8 *, 9);
        temp_r12_2 = M2C_FIELD(var_r6, u8 *, 9);
        M2C_FIELD(var_r3, s32 *, 0) = (s32) ((((((((temp_r12 + (temp_r9 + temp_r11 + temp_r22 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((M2C_FIELD(var_r5, u8 *, 0) + (temp_r12 + M2C_FIELD(var_r6, u8 *, 0) + temp_r11 + 2)) << 0x16) & 0xFF000000)) & ~0xFF00) | (((temp_r9 + (temp_r21 + temp_r22 + temp_r11_2 + 2)) << 6) & 0xFF00)) & ~0xFF) | (((u32) (temp_r21 + (temp_r26 + temp_r11_2 + temp_r22_2 + 2)) >> 2U) & 0xFF));
        M2C_FIELD(var_r3, s32 *, 4) = (s32) ((((((((temp_r27 + (temp_r7 + temp_r28 + temp_r25 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((temp_r26 + (temp_r22_2 + temp_r27 + temp_r28 + 2)) << 0x16) & 0xFF000000)) & ~0xFF00) | (((temp_r7 + (temp_r8 + temp_r25 + temp_r21_2 + 2)) << 6) & 0xFF00)) & ~0xFF) | (((u32) (temp_r8 + (temp_r9_2 + temp_r21_2 + temp_r24 + 2)) >> 2U) & 0xFF));
        temp_r11_3 = M2C_FIELD(var_r5, u8 *, 0xA);
        temp_r8_2 = M2C_FIELD(var_r6, u8 *, 0xA);
        temp_r12_3 = M2C_FIELD(var_r5, u8 *, 0xB);
        temp_r22_3 = M2C_FIELD(var_r6, u8 *, 0xB);
        temp_r26_2 = M2C_FIELD(var_r6, u8 *, 0xD);
        temp_r8_3 = M2C_FIELD(var_r5, u8 *, 0xE);
        temp_r10_2 = M2C_FIELD(var_r5, u8 *, 0xC);
        temp_r23 = M2C_FIELD(var_r6, u8 *, 0xC);
  temp_r21_3 = M2C_FIELD(var_r5, u8 *, 0xD);
         temp_r27_2 = M2C_FIELD(var_r6, u8 *, 0xE);
        temp_r7_2 = M2C_FIELD(var_r5, u8 *, 0xF);
        temp_r9_3 = M2C_FIELD(var_r6, u8 *, 0xF);
        temp_r12_4 = temp_r7_2 + (M2C_FIELD(var_r5, u8 *, 0x10) + temp_r9_3 + M2C_FIELD(var_r6, u8 *, 0x10) + 2);
        M2C_FIELD(var_r3, s32 *, 0x40) = (s32) ((((((((temp_r10 + (temp_r11_3 + temp_r12_2 + temp_r8_2 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((temp_r9_2 + (temp_r10 + temp_r24 + temp_r12_2 + 2)) << 0x16) & 0xFF000000)) & ~0xFF00) | (((temp_r11_3 + (temp_r12_3 + temp_r8_2 + temp_r22_3 + 2)) << 6) & 0xFF00)) & ~0xFF) | (((u32) (temp_r12_3 + (temp_r10_2 + temp_r22_3 + temp_r23 + 2)) >> 2U) & 0xFF));
        temp_r9_4 = (((((temp_r21_3 + (temp_r8_3 + temp_r26_2 + temp_r27_2 + 2)) << 0xE) & 0xFF0000 & ~0xFF000000) | (((temp_r10_2 + (temp_r21_3 + temp_r23 + temp_r26_2 + 2)) << 0x16) & 0xFF000000)) & ~0xFF00) | (((temp_r8_3 + (temp_r7_2 + temp_r27_2 + temp_r9_3 + 2)) << 6) & 0xFF00);
        var_r5 += temp_r0;
        var_r6 += temp_r0;
        M2C_FIELD(var_r3, s32 *, 0x44) = (s32) ((temp_r9_4 & ~0xFF) | ((temp_r12_4 >> 2U) & 0xFF));
        var_r3 += 8;
        if (var_r4 == 7) {
            var_r3 = (u8 *) var_r3 + 0x40;
        }
        var_r4 += 1;
        var_ctr -= 1;
    } while (var_ctr);
}
