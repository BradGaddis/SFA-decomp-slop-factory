#include "types.h"


u32 fn_801DF658(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r31;
    s32 temp_r4;
    u32 temp_r10_4;
    u32 temp_r3;
    u32 temp_r4_2;
    u32 temp_r7;
    u32 temp_ret;
    u32 phi_r7;
    u32 phi_r8;
    u32 phi_r4;
    u32 phi_r9;
    u32 phi_r3;
    u32 phi_r0;
    s32 phi_r31;
    u32 phi_r3_2;
    s32 phi_r31_2;
    s32 phi_r31_3;

    phi_r7 = arg4;
    phi_r8 = arg5;
    phi_r4 = arg1;
    phi_r9 = arg3;
    phi_r3 = arg0;
    phi_r0 = arg2;
    if (((arg5 ^ 0) | (arg4 ^ 0)) == 0) {
        temp_r4 = arg0 ^ arg2 ^ 0x80000000;
        if (-((temp_r4 - temp_r4) - !M2C_CARRY) == 0) {
            return 0x7FFFFFFFU;
        }
        return 0x80000000U;
    }
    temp_r10 = arg0 ^ 0x80000000;
    phi_r31 = 1;
    phi_r31_2 = 1;
    phi_r31_3 = 1;
    if (-((temp_r10 - temp_r10) - !M2C_CARRY) != 0) {
        phi_r4 = 0 - arg1;
        phi_r3 = -(s32) arg0 - !M2C_CARRY;
        phi_r31 = -1;
        phi_r31_2 = -1;
        phi_r31_3 = -1;
    }
    temp_r10_2 = arg2 ^ 0x80000000;
    if (-((temp_r10_2 - temp_r10_2) - !M2C_CARRY) != 0) {
        temp_r31 = -phi_r31_3;
        phi_r9 = 0 - arg3;
        phi_r0 = -(s32) arg2 - !M2C_CARRY;
        phi_r31 = temp_r31;
        phi_r31_2 = temp_r31;
    }
    temp_r10_3 = arg4 ^ 0x80000000;
    if (-((temp_r10_3 - temp_r10_3) - !M2C_CARRY) != 0) {
        phi_r7 = -(s32) arg4 - !M2C_CARRY;
        phi_r8 = 0 - arg5;
        phi_r31 = -phi_r31_2;
    }
    temp_r10_4 = MULTU_HI(phi_r4, phi_r9);
    temp_r7 = phi_r4 * phi_r9;
    temp_ret = __div2i(((s32) ((phi_r7 & ~1) | (phi_r8 & 1)) / 2) + (temp_r10_4 + (phi_r3 * phi_r9) + (phi_r4 * phi_r0)) + M2C_CARRY, ((((phi_r8 << 0x1F) | (phi_r8 >> 1U)) & ~0x80000000) | (phi_r7 << 0x1F)) + M2C_CARRY + temp_r7, phi_r7, phi_r8, temp_r7, phi_r8, phi_r9, temp_r10_4);
    temp_r3 = temp_ret;
    temp_r4_2 = (u32) (u64) temp_ret;
    phi_r3_2 = temp_r3;
    if (phi_r31 < 0) {
        phi_r3_2 = -(s32) temp_r3 - !M2C_CARRY;
    }
    return phi_r3_2;
}