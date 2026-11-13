#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_8019C048(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r8;
    s32 temp_r9;
    void *temp_r31_2;
    void *temp_r31_3;
    void *temp_r31_4;
    s32 phi_r12;
    s32 phi_r5;
    s32 phi_r5_2;
    s32 phi_r31;
    s32 phi_r5_3;

    temp_r29 = M2C_FIELD(arg0, s32 *, 0x58);
    temp_r10 = M2C_FIELD(arg0, s32 *, 0x70);
    temp_r8 = temp_r29 - 1;
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x68);
    temp_r9 = M2C_FIELD(arg0, s32 *, 0x60);
    temp_r11 = (s32) (temp_r10 + temp_r8) / temp_r29;
    temp_r12 = M2C_FIELD(arg0, s32 *, 0x6C);
    temp_r31 = (s32) (temp_r29 + ((temp_r9 - temp_r30) - 1)) / temp_r29;
    temp_r4 = temp_r8 - ((temp_r10 + temp_r8) % temp_r29);
    temp_r5 = (s32) M2C_FIELD(arg0, s32 *, 0x4C) / (s32) M2C_FIELD(arg0, s32 *, 0x50);
    *((s32 *) &phi_r12) = temp_r12;
    *((s32 *) &phi_r5) = temp_r5;
    phi_r5_2 = temp_r5;
    phi_r31 = temp_r31;
    phi_r5_3 = temp_r5;
    if ((temp_r11 < temp_r31) && ((s32) ((temp_r30 + (temp_r31 * temp_r29)) - temp_r4) < temp_r9)) {
        phi_r31 = temp_r31 + 1;
    }
    if ((temp_r10 < temp_r12) != 0) {
        phi_r12 = temp_r12 + temp_r4;
    }
    temp_r0 = phi_r12 / temp_r29;
    if (temp_r5 > temp_r0) {
        phi_r5 = temp_r0;
        phi_r5_2 = temp_r0;
        phi_r5_3 = temp_r0;
    }
    if (phi_r5 > temp_r11) {
        phi_r5_2 = temp_r11;
        phi_r5_3 = temp_r11;
    }
    if (phi_r5_2 > phi_r31) {
        phi_r5_3 = phi_r31;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x50) == 2) {
        temp_r31_2 = M2C_FIELD(arg0, void **, 8);
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x5C) + (M2C_FIELD(arg0, s32 *, 0x68) * 2);
        fn_801A4A74(temp_r31_2, M2C_FIELD(arg0, s32 *, 0x48), phi_r5_3 * 2, temp_r6, temp_r6 + (M2C_FIELD(arg0, s32 *, 0x64) * 2));
        fn_801A4A20(temp_r31_2);
        return;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0xDC) != 0U) {
        temp_r31_3 = M2C_FIELD(arg0, void **, 8);
        temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x5C) + (M2C_FIELD(arg0, s32 *, 0x68) * 2);
        fn_801A4A40(temp_r31_3, M2C_FIELD(arg0, s32 *, 0x48), phi_r5_3, temp_r6_2, temp_r6_2 + (M2C_FIELD(arg0, s32 *, 0x64) * 2));
        fn_801A4A20(temp_r31_3);
        return;
    }
    temp_r31_4 = M2C_FIELD(arg0, void **, 8);
    fn_801A4AA8(temp_r31_4, M2C_FIELD(arg0, s32 *, 0x48), phi_r5_3, M2C_FIELD(arg0, s32 *, 0x5C) + (M2C_FIELD(arg0, s32 *, 0x68) * 2), 0);
    fn_801A4A20(temp_r31_4);
}
