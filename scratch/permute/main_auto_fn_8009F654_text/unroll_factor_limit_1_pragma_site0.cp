#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK memcpy(M2C_UNK);                             /* extern */
extern "C" const M2C_UNK lbl_80388A80;

extern "C" u32 fn_8009F654(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r4;
    s32 var_r6;
    u32 var_r28;
    u32 var_r31;
    u8 *temp_r9;

    u32 saved_reg_r31;
    var_r31 = saved_reg_r31;
    if ((s8) M2C_FIELD(arg1, u8 *, 0) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 0)) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r9 = (u8 *)&lbl_80388A80 + 1;
    if ((s8) M2C_FIELD(arg1, u8 *, 1) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 1)) {
        goto block_4;
    }
    return 0U;
block_4:
    if ((s8) M2C_FIELD(arg1, u8 *, 2) == (s8) M2C_FIELD(temp_r9, u8 *, 1)) {
        goto block_6;
    }
    return 0U;
block_6:
    if ((s8) M2C_FIELD((arg1 + 2), u8 *, 1) == (s8) M2C_FIELD((temp_r9 + 1), u8 *, 1)) {
        goto block_8;
    }
    return 0U;
block_8:
    var_r28 = arg1;
    var_r6 = 0;
    goto loop_17;
block_9:
    if (var_r6 == (s32) arg2) {
        goto block_18;
    }
    if (temp_r4 != 0) {
        goto block_12;
    }
    return 0U;
block_12:
    if ((u32) (temp_r4 + 0x10000) != 0xFFFF) {
        goto block_16;
    }
    temp_r4_2 = M2C_FIELD(var_r28, s32 *, 8);
    var_r4 = var_r6 + temp_r4_2;
    if ((u32) (temp_r4_2 + 0x10000) != 0xFFFF) {
        goto block_15;
    }
    var_r4 = var_r6 + 1;
block_15:
    var_r6 = var_r4;
    var_r28 += 0x20;
    goto loop_17;
block_16:
    var_r28 += temp_r4;
    var_r6 += 1;
loop_17:
    temp_r4 = M2C_FIELD(var_r28, s32 *, 4);
    if (temp_r4 != 0) {
        goto block_9;
    }
block_18:
    if (var_r6 != (s32) arg2) {
        goto block_20;
    }
    if ((u32) (temp_r4 + 0x10000) != 0xFFFF) {
        goto block_21;
    }
block_20:
    return 0U;
block_21:
    if ((s32) M2C_FIELD(var_r28, s32 *, 8) != 0) {
        goto block_23;
    }
    var_r31 = 1;
    goto block_29;
block_23:
    if (arg0 != 0) {
        goto block_27;
    }
    if ((s32) M2C_FIELD(var_r28, s32 *, 0x10) == 0) {
        goto block_26;
    }
    var_r31 = var_r28;
    goto block_29;
block_26:
    var_r31 = var_r28 + 0x20;
    goto block_29;
block_27:
    if ((s32) M2C_FIELD(var_r28, s32 *, 0x10) != 0) {
        goto block_29;
    }
    var_r31 = arg0;
    memcpy(var_r28 + 0x20);
block_29:
    if (arg3 == 0) {
        goto block_31;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r28, u8 ***, 8);
block_31:
    if (arg4 == 0) {
        goto block_33;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r28, u8 ***, 4);
block_33:
    return var_r31;
}
