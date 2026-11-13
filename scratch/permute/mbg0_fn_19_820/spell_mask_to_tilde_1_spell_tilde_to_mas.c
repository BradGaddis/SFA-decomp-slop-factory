#include "types.h"

void fn_19_820(void *arg0, s32 arg1, u32 arg2, M2C_UNK arg_sp0) {
    s32 temp_r11;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r3_3;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r30;
    s32 var_r3;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u32 var_r23;
    u32 var_r4;
    u32 var_r4_2;
    u8 temp_r10;
    u8 temp_r12_2;
    u32 temp_r3_2;
    u8 temp_r12;

    temp_r3 = M2C_FIELD(arg0, u32 *, 8);
    var_r4 = 0x100;
    if (temp_r3 <= 0x100000U) {
        var_r4 = temp_r3 >> 0xCU;
    }
    temp_r26 = (arg2 << 5) & 0x800;
    temp_r27 = (arg2 >> 4U) & 0x18;
    temp_r25 = (arg2 << 5) & 0x7E0;
    var_r23 = 0;
    var_r30 = 0;
    do {
        if (var_r23 & 1) {
            temp_r0 = var_r23 >> 1U;
            var_r0 = (*((u8 *) arg1 + (7 - temp_r0)) & ~0xFF00) | ((*((u8 *) arg1 + (0xF - temp_r0)) << 8) & 0xFF00);
        } else {
            temp_r3_2 = arg1 + (var_r23 >> 1U);
            var_r0 = (M2C_FIELD(temp_r3_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r3_2, u8 *, 8) << 8) & 0xFF00);
        }
        var_r4_2 = 0x8080;
        var_r3 = 0;
        temp_r11 = temp_r25 + (temp_r26 + temp_r27 + ((arg2 * 8) & 0x1F000)) + (var_r30 << 0xC);
        var_ctr = 4;
loop_7:
        temp_r12 = var_r0 & var_r4_2;
        temp_r9 = temp_r12 & 0xFF00;
        temp_r4 = var_r4_2 >> 1U;
        temp_r12_2 = var_r0 & temp_r4;
        temp_r9_2 = temp_r12_2 & ~0xFFFF00FF;
        temp_r10 = temp_r12_2;
        *((u8 *) temp_r11 + (M2C_FIELD(arg0, s32 *, 0xC) + var_r3)) = (2 & ((s32) (-temp_r9 | temp_r9) >> 0x1F) & ~1) | ((u32) (-(s32) temp_r12 | temp_r12) >> 0x1FU);
        temp_r3_3 = var_r3 + 1;
        temp_r8 = -(s32) temp_r10;
        temp_r7 = (s32) (-temp_r9_2 | temp_r9_2) >> 0x1F;
        var_r4_2 = temp_r4 >> 1U;
        temp_r5 = M2C_FIELD(arg0, s32 *, 0xC) + temp_r3_3;
        var_r3 = temp_r3_3 + 1;
        *((u8 *) temp_r11 + temp_r5) = (2 & temp_r7 & 0xFFFFFFFE) | ((u32) (temp_r8 | temp_r10) >> 0x1FU);
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_7;
        }
        fn_8012F190(temp_r27 + (((((arg2 >> 9U) & 0x1F) + var_r30) << 0xC) + temp_r26 + temp_r25 + M2C_FIELD(arg0, s32 *, 0xC)), 0x20U, temp_r5);
        var_r23 += 1;
        var_r30 += var_r4 >> 3U;
    } while (var_r23 < 8U);
}
