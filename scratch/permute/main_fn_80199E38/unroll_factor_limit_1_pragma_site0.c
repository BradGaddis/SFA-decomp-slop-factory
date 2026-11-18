#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80296F98;
extern void *lbl_80296F9C;

u32 fn_80199E38(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s32 * __restrict arg_sp8, s32 * __restrict arg_spC, s16 * __restrict arg_sp10) {
    s32 *self = arg_sp8;
    s32 __attribute__((aligned(16))) temp_r0_2;
    s32 var_r18;
    s32 var_r18_2;
    u16 temp_r3_2;
    u16 temp_r5_2;
    void *temp_r31;
    u16 temp_r5_4;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r5;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u32 b0;
    u16 temp_r5_3;

    var_r18 = 0;
    goto loop_3;
block_1:
    if (memcmp(arg0 + var_r18, lbl_80296F98, 4) == 0) {
        goto block_4;
    }
    var_r18 += 1;
loop_3:
    if (var_r18 < (s32) arg1) {
        goto block_1;
    }
block_4:
    if (var_r18 != (s32) arg1) {
        goto block_6;
    }
    return -1U;
block_6:
  temp_r0 = (var_r18 << 0x1E) - temp_r3;
     temp_r3 = (u32) var_r18 >> 0x1FU;
    if ((((temp_r0 << 2) | (temp_r0 >> 0x1EU)) + temp_r3) == 0) {
        goto block_8;
    }
    return -1U;
block_8:
    temp_r31 = (void *) (var_r18 + arg0);
    temp_r3_2 = M2C_FIELD(temp_r31, u16 *, 8);
    if ((s16) (((temp_r3_2 >> 8U) & 0xFF) | ((temp_r3_2 << 8) & 0xFF00 & ~0xFF)) <= 1) {
        goto block_10;
    }
    return -1U;
block_10:
    var_r18_2 = 0;
    goto loop_13;
block_11:
    if (memcmp(arg0 + var_r18_2, lbl_80296F9C, 4) == 0) {
        goto block_14;
    }
    var_r18_2 += 1;
loop_13:
    if (var_r18_2 < (s32) arg1) {
        goto block_11;
    }
block_14:
    if (var_r18_2 != (s32) arg1) {
        goto block_16;
    }
    return -1U;
block_16:
    temp_r5 = M2C_FIELD((var_r18_2 + arg0), u32 *, 4);
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s16) (var_r18_2 + 8);
    M2C_FIELD(arg3, M2C_UNK *, 0) = -1;
    temp_r0_2 = (((((temp_r5 >> 0x18U) | ((temp_r5 >> 8U) & 0xFF00 & ~0xFF)) & ~0xFF0000) | ((temp_r5 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r5 << 0x18);
    ((s32)0);
    temp_r5_2 = M2C_FIELD(temp_r31, u16 *, 0xA);
    M2C_FIELD(arg6, M2C_UNK *, 0) = (u8) (((temp_r5_2 << 8) & 0xFF00 & ~0xFF) | ((temp_r5_2 >> 8U) & 0xFF));
    temp_r5_3 = M2C_FIELD(temp_r31, u16 *, 0x16);
    M2C_FIELD(arg4, M2C_UNK *, 0) = (u8) (((temp_r5_3 << 8) & 0xFF00 & ~0xFF) | ((temp_r5_3 >> 8U) & 0xFF));
    temp_r5_4 = M2C_FIELD(temp_r31, u16 *, 0x14);
    M2C_FIELD(arg5, M2C_UNK *, 0) = (u8) (((temp_r5_4 << 8) & 0xFF00 & ~0xFF) | ((temp_r5_4 >> 8U) & 0xFF));
    M2C_FIELD(self, u8 ***, 0) = (unsigned char **) (temp_r0_2 / (s8) M2C_FIELD(arg5, M2C_UNK *, 0));
    *arg_spC = 1;
    temp_r3_3 = M2C_FIELD(arg4, M2C_UNK *, 0);
    if ((s8) temp_r3_3 != 0x10) {
        goto block_18;
    }
    *arg_sp10 = 0;
    goto block_22;
block_18:
    if ((s8) temp_r3_3 != 8) {
        goto block_20;
    }
    *arg_sp10 = 1;
    goto block_22;
block_20:
    if ((s8) temp_r3_3 != 4) {
        goto block_22;
    }
    M2C_FIELD(arg5, u8 ***, 0) = (unsigned char **) ((u8) ((s8) M2C_FIELD(arg6, M2C_UNK *, 0) * 2));
    *arg_spC = 4;
    M2C_FIELD(self, u8 ***, 0) = (unsigned char **) ((s32) ((s32) (((u32) temp_r0_2 >> 0x1FU) + temp_r0_2) >> 1) / (s8) M2C_FIELD(arg6, M2C_UNK *, 0));
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0x10U;
    *arg_sp10 = 2;
block_22:
    if ((s8) M2C_FIELD(arg4, M2C_UNK *, 0) != 0) {
        goto block_24;
    }
    return -1U;
block_24:
    if ((s8) M2C_FIELD(arg5, M2C_UNK *, 0) != 0) {
        goto block_26;
    }
    return -1U;
block_26:
    temp_r3_4 = M2C_FIELD(arg6, M2C_UNK *, 0);
    if ((s8) temp_r3_4 <= 0) {
        goto block_28;
    }
    if ((s8) temp_r3_4 <= 2) {
        goto block_29;
    }
block_28:
    return -1U;
block_29:
    return (u32) -((M2C_FIELD(arg7, M2C_UNK *, 0) == 0) & 1);
}
