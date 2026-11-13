#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_20_36B4(u8 *arg0, u32 arg1, M2C_UNK arg_sp0) {
    u16 s0;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 var_ctr;
    s32 var_r28;
    s32 var_r29;
    s32 var_r5;
    u8 var_r24;
    s32 var_r7;
    u8 var_r22;
    u32 temp_r5;
    u32 var_r0;
    u32 var_r25;
    u32 var_r26;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r10;
    u8 temp_r20;
    u8 var_r17;
    s32 var_r6;
    void *temp_r19;
    u8 *var_r30;
    u8 *var_r21;

    u32 saved_reg_r22;
    var_r22 = saved_reg_r22;
    var_r3 = 0x7FFFU;
    if (arg1 == 0U) {
        goto block_2;
    }
    var_r3 = 9U;
block_2:
    temp_r5 = M2C_FIELD(arg0, u32 *, 8);
    var_r0 = 0x80;
    if (temp_r5 > 0x100000U) {
        goto block_4;
    }
    var_r0 = temp_r5 >> 0xDU;
block_4:
    var_r30 = arg0 + 0x100;
    var_r26 = 8;
    var_r29 = 0x40;
    var_r28 = 0x20;
loop_5:
    temp_r10 = M2C_FIELD(var_r30, u8 *, 0xABC);
    var_r24 = M2C_FIELD(var_r30, u8 *, 0xABB);
    var_r5 = 0;
    var_r7 = 0;
    var_r6 = 0;
    var_r21 = var_r30 + 0xAB0;
    var_r4 = var_r24 >> 3U;
    var_r25 = 0;
    var_ctr = 0x22;
loop_6:
    if (var_r25 != var_r3) {
        goto block_8;
    }
    var_r21 -= 8;
block_8:
    temp_r27 = *(var_r30 + (((var_r24 >> 6U) & 4) + 0xAA0));
    if (temp_r27 < 0) {
        goto block_10;
    }
    var_r17 = (u8) ((u32) temp_r27 >> 8U);
    var_r22 = ((var_r22 * 0x10) & ~3) | (temp_r27 & 3);
    goto block_11;
block_10:
    var_r17 = M2C_FIELD(((4 * temp_r10) & 0x3E0) + (temp_r27 + (var_r4 & ~0xFFFFFFE0)), M2C_UNK *, 0);
    var_r22 = ((var_r22 * 0x10) & ~3) | (((s32) M2C_FIELD(((temp_r10 >> 2U) & 0x38) + (temp_r27 + ((var_r24 >> 5U) & 7) + 0x3C0), M2C_UNK *, 0) >> ((var_r4 & 2) | ((temp_r10 >> 2U) & 4))) & 3);
block_11:
    temp_r27_2 = var_r25 & 1;
    temp_r20 = *(var_r21 + (((var_r17 >> 6U) & 3 & ~4) | (((u8) M2C_FIELD(var_r30, u8 *, 0xAB8) >> 2U) & 4)));
    temp_r19 = arg0 + ((var_r29 & 0x18) + ((var_r26 >> 2U) * 0x120)) + ((var_r5 & 6) + (var_r6 & 0x1E0));
    M2C_FIELD(temp_r19, s8 *, 0x31A0) = (s8) (((var_r17 & 0x3F & ~0x40) | ((temp_r20 << 6) & 0x40)) - temp_r27_2);
    M2C_FIELD(temp_r19, s8 *, 0x31A1) = (s8) ((temp_r20 >> 1U) ^ (var_r0 & -((temp_r10 >> 2U) & 1)));
    if (temp_r27_2 == 0) {
        goto block_13;
    }
    *(arg0 + ((var_r28 & 0x1C) + ((var_r26 >> 3U) * 0xA0)) + (((var_r25 >> 1U) & 3) + (var_r7 & 0xE0) + 0x79A0)) = var_r22;
block_13:
    var_r4 += 1;
    var_r24 += 8;
    var_r5 += 2;
    var_r6 += 8;
    var_r7 += 4;
    var_r25 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
    var_r26 += 1;
    var_r29 += 8;
    var_r28 += 4;
    var_r30 += 0x20;
    if (var_r26 < 0xECU) {
        goto loop_5;
    }
    DCFlushRangeNoSync(arg0 + 0x31A0, 0x4800);
    DCFlushRangeNoSync(arg0 + 0x79A0, 0x1400);
    return;
}
