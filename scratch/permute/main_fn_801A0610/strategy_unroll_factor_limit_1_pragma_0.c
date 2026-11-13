#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801A0610(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    void *temp_r11;
    s32 phi_r28;
    s32 temp_r10;
    s32 temp_r27_3;
    s32 temp_r30;
    s32 temp_r7;
    u8 *temp_r12;
    s16 *phi_r5;
    s32 temp_r27;
    s32 phi_r8;
    s16 phi_r29;
    u8 *temp_r12_2;
    s16 phi_r29_2;
    s16 phi_r30;
    s16 *phi_r6;
    s32 phi_r27;
    s32 phi_r29_3;
    s32 temp_r27_2;
    s16 phi_r29_4;
    s16 phi_r30_2;
    s16 *phi_r7;
    s32 phi_r9;
    u8 *phi_r12_2;
    u8 *phi_r12;
    u8 *phi_r4;

    temp_r7 = arg0 + (arg1 << 6);
    temp_r10 = 8 / (s32) M2C_FIELD(arg0, s32 *, 0x54);
    temp_r11 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x80);
    temp_r12 = (unsigned char *) ((arg0 + ((arg1 * 0x10) + 0x2A8)) - 1);
    phi_r8 = 0;
    phi_r5 = (short *) (temp_r7 + 0x110);
    phi_r6 = (short *) (temp_r7 + 0x190);
    phi_r7 = (short *) (temp_r7 + 0x210);
    phi_r12 = temp_r12;
    phi_r12_2 = temp_r12;
    phi_r9 = 0;
    phi_r4 = temp_r11;
loop_28:
    if (phi_r8 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        if (temp_r11 == NULL) {
            phi_r29 = 0;
        } else {
            phi_r29 = M2C_FIELD(phi_r4, s16 *, 0x18);
        }
        *phi_r5 = phi_r29;
        temp_r27 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) *phi_r5);
        phi_r29_2 = -0x8000;
        if (temp_r27 >= -0x8000) {
            phi_r29_2 = temp_r27;
        }
        if (phi_r29_2 > 0x7FFF) {
            phi_r30 = 0x7FFF;
        } else {
            phi_r30 = -0x8000;
            if (temp_r27 >= -0x8000) {
                phi_r30 = temp_r27;
            }
        }
        *phi_r6 = phi_r30;
        if ((s16) *phi_r6 < 0) {
            phi_r27 = (s32) ((phi_r30 - 0x924) / 4681);
        } else {
            phi_r27 = (s32) ((phi_r30 + 0x924) / 4681);
        }
        phi_r29_3 = -8;
        if (phi_r27 >= -8) {
            phi_r29_3 = phi_r27;
        }
        if (phi_r29_3 < 7) {
            phi_r28 = -8;
            if (phi_r27 >= -8) {
                phi_r28 = phi_r27;
            }
        } else {
            phi_r28 = 7;
        }
        temp_r27_2 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) (phi_r28 * M2C_FIELD(temp_r11, s16 *, 0x7C)));
        phi_r29_4 = -0x8000;
        if (temp_r27_2 >= -0x8000) {
            phi_r29_4 = temp_r27_2;
        }
        if (phi_r29_4 > 0x7FFF) {
            phi_r30_2 = 0x7FFF;
        } else {
            phi_r30_2 = -0x8000;
            if (temp_r27_2 >= -0x8000) {
                phi_r30_2 = temp_r27_2;
            }
        }
        *phi_r7 = phi_r30_2;
        if ((phi_r8 % temp_r10) == 0) {
            temp_r12_2 = phi_r12 + 1;
            M2C_FIELD(phi_r12, s8 *, 1) = 0;
            phi_r12 = temp_r12_2;
            phi_r12_2 = temp_r12_2;
            phi_r12_2 = temp_r12_2;
            phi_r9 = 1;
        }
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x54);
        temp_r27_3 = 8 - temp_r30;
        *phi_r12_2 |= (s8) (((s32) (u8) (phi_r28 << temp_r27_3) >> temp_r27_3) << (temp_r30 * (temp_r10 - phi_r9)));
        phi_r8 += 1;
        phi_r5 += 2;
        phi_r6 += 2;
        phi_r7 += 2;
        phi_r9 += 1;
        phi_r4 += 2;
        goto loop_28;
    }
    return arg0;
}
