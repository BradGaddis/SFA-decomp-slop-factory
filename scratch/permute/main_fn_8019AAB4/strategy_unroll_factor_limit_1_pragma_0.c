#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_8019AAB4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r12;
    u8 *var_r8;
    s32 temp_r28_2;
    s32 temp_r29_2;
    u32 temp_r29_4;
    s32 var_r0;
    s32 var_r9;
    u32 temp_r10;
    u32 temp_r12_2;
    u32 temp_r27_2;
    u32 temp_r28;
    u32 temp_r29_3;
    s32 temp_r31;
    u32 temp_r29_5;
    u32 temp_r30;
    u8 temp_r29;
    u8 temp_r30_2;
    u8 temp_r31_2;
    void *var_r3;
    s32 temp_r27;

    var_r8 = (unsigned char *)(arg0 + 0xC);
    var_r9 = 0;
    temp_r28 = (((((M2C_FIELD(arg0, u8 *, 4) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 5) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 6) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 7) << 0x18);
    var_r0 = 0;
    var_r3 = NULL;
    if ((u32) (((((((M2C_FIELD(arg0, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 3) << 0x18)) + 0xB2AE0000) != 0x4F46U) {
        return 0U;
    }
    if ((u32) (((((((M2C_FIELD(arg0, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 9) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg0, u8 *, 0xA) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0xB) << 0x18)) + 0xB9BA0000) != 0x4941U) {
        return 0U;
    }
    temp_r10 = (unsigned int)(var_r8 + ((((((((temp_r28 >> 8U) & 0xFF00 & ~0xFF) | (temp_r28 >> 0x18U)) & ~0xFF0000) | ((temp_r28 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r28 << 0x18)) - 4));
loop_18:
    if ((unsigned int) var_r8 >= (unsigned int) temp_r10) {
        return (u32) var_r3;
    }
    temp_r29 = M2C_FIELD(var_r8, u8 *, 7);
    temp_r28_2 = (((((M2C_FIELD(var_r8, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(var_r8, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(var_r8, u8 *, 3) << 0x18);
    temp_r27 = (((M2C_FIELD(var_r8, u8 *, 4) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 5) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(var_r8, u8 *, 6) << 0x10) & 0xFF0000);
    var_r8 += 8;
    temp_r27_2 = (temp_r27 & ~0xFF000000) | (temp_r29 << 0x18);
    temp_r29_2 = ((((((temp_r27_2 >> 8U) & 0xFF00 & ~0xFF) | (temp_r27_2 >> 0x18U)) & ~0xFF0000) | ((temp_r27_2 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r27_2 << 0x18);
    switch (temp_r28_2) {                           /* irregular */
    case 0x4D4D4F43:
        if (var_r9 == 0) {
            if (temp_r29_2 < 0x12) {
                return 0U;
            }
            var_r9 = 1;
            M2C_FIELD(arg2, M2C_UNK *, 0) = (u32) (((M2C_FIELD(var_r8, u8 *, 1) << 8) & 0xFFFF00 & ~0xFF) | (M2C_FIELD(var_r8, u8 *, 0) & 0xFF));
            temp_r29_3 = M2C_FIELD(arg2, M2C_UNK *, 0);
            M2C_FIELD(arg2, M2C_UNK *, 0) = (u32) (((temp_r29_3 << 8) & 0xFF00 & ~0xFF) | ((temp_r29_3 >> 8U) & 0xFF));
            M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) ((((((M2C_FIELD(var_r8, u8 *, 2) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 3) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(var_r8, u8 *, 4) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(var_r8, u8 *, 5) << 0x18));
            M2C_ERROR(/* unknown instruction: stwbrx $r29, $zero, $r7 */);
            M2C_FIELD(arg3, M2C_UNK *, 0) = (u32) (((M2C_FIELD(var_r8, u8 *, 7) << 8) & 0xFFFF00 & ~0xFF) | (M2C_FIELD(var_r8, u8 *, 6) & 0xFF));
            temp_r29_4 = M2C_FIELD(arg3, M2C_UNK *, 0);
            M2C_FIELD(arg3, M2C_UNK *, 0) = (u32) (((temp_r29_4 << 8) & 0xFF00 & ~0xFF) | ((temp_r29_4 >> 8U) & 0xFF));
            temp_r29_5 = (M2C_FIELD(var_r8, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 9) << 8) & 0xFF00);
            temp_r31 = (temp_r29_5 << 8) & 0xFF00;
            temp_r30 = (M2C_FIELD(var_r8, u8 *, 0xA) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 0xB) << 8) & 0xFF00);
            var_r8 += 0x12;
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) ((s32) (u16) (((temp_r30 << 8) & 0xFF00 & ~0xFF) | ((temp_r30 >> 8U) & 0xFF)) >> (0x400E - (u16) ((temp_r31 & ~0xFF) | ((temp_r29_5 >> 8U) & 0xFF))));
            if (var_r0 != 0) {
                return (u32) var_r3;
            }
            goto loop_18;
        }
        goto loop_18;
    case 0x444E5353:
        if (var_r0 == 0) {
            var_r0 = 1;
            temp_r31_2 = M2C_FIELD(var_r8, u8 *, 2);
            temp_r12 = (M2C_FIELD(var_r8, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 1) << 8) & 0xFF00);
            temp_r30_2 = M2C_FIELD(var_r8, u8 *, 3);
            var_r8 += 4;
            temp_r12_2 = (((temp_r12 & ~0xFF0000) | ((temp_r31_2 << 0x10) & 0xFF0000)) & ~0xFF000000) | (temp_r30_2 << 0x18);
            var_r3 = var_r8 + (((((((temp_r12_2 >> 8U) & 0xFF00 & ~0xFF) | (temp_r12_2 >> 0x18U)) & ~0xFF0000) | ((temp_r12_2 << 8) & 0xFF0000)) & ~0xFF000000) | (temp_r12_2 << 0x18));
            if (var_r9 != 0) {
                return (u32) var_r3;
            }
        }
        goto loop_18;
    default:
        var_r8 += (temp_r29_2 + 1) & 0xFFFFFFFE;
        goto loop_18;
    }
}
