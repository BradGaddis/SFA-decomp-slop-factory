#include "types.h"




extern "C" M2C_UNK __div2i(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_801DF658(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r4;
    s32 var_r31;
    u32 temp_r10_4;
    u32 temp_r7;
    u32 var_r0;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;
    u32 var_r7;
    u32 var_r8;
    u32 var_r9;

    var_r3_2 = arg0;
    var_r4 = arg1;
    var_r7 = arg4;
    var_r8 = arg5;
    var_r0 = arg2;
    var_r9 = arg3;
    if (((var_r8 ^ 0) | (var_r7 ^ 0)) != 0) {
        goto block_4;
    }
    temp_r4 = var_r3_2 ^ var_r0 ^ 0x80000000;
    if (-((temp_r4 - temp_r4) - !M2C_CARRY) != 0) {
        goto block_3;
    }
    return 0x7FFFFFFFU;
block_3:
    return 0x80000000U;
block_4:
    temp_r10 = var_r3_2 ^ 0x80000000;
    var_r31 = 1;
    if (-((temp_r10 - temp_r10) - !M2C_CARRY) == 0) {
        goto block_6;
    }
    var_r4 = 0 - var_r4;
    var_r31 = -1;
    var_r3_2 = -(s32) var_r3_2 - !M2C_CARRY;
block_6:
    temp_r10_2 = var_r0 ^ 0x80000000;
    if (-((temp_r10_2 - temp_r10_2) - !M2C_CARRY) == 0) {
        goto block_8;
    }
    var_r9 = 0 - var_r9;
    var_r31 = -var_r31;
    var_r0 = -(s32) var_r0 - !M2C_CARRY;
block_8:
    temp_r10_3 = var_r7 ^ 0x80000000;
    if (-((temp_r10_3 - temp_r10_3) - !M2C_CARRY) == 0) {
        goto block_10;
    }
    var_r8 = 0 - var_r8;
    var_r31 = -var_r31;
    var_r7 = -(s32) var_r7 - !M2C_CARRY;
block_10:
    temp_r10_4 = MULTU_HI(var_r4, var_r9);
    temp_r7 = var_r4 * var_r9;
    var_r3 = __div2i(((s32) ((var_r8 & 1) | (var_r7 & ~1)) / 2) + (temp_r10_4 + (var_r3_2 * var_r9) + (var_r4 * var_r0)) + M2C_CARRY, ((((var_r8 << 0x1F) | (var_r8 >> 1U)) & ~0x80000000) | (var_r7 << 0x1F)) + M2C_CARRY + temp_r7, var_r7, var_r8, temp_r7, var_r8, var_r9, temp_r10_4);
    if (var_r31 >= 0) {
        goto block_12;
    }
    var_r3 = -(s32) var_r3 - !M2C_CARRY;
block_12:
    return var_r3;
}
