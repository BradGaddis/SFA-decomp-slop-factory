#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8027A930;
extern void *lbl_80386AF0;

u32 fn_8015F888(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *temp_r28;
    f32 *temp_r29;
    f32 *temp_r29_2;
    f32 *temp_r29_3;
    f32 *temp_r30;
    f32 *temp_r31;
    f32 *temp_r6_2;
    f32 *temp_r6_3;
    f32 *temp_r9_2;
    s32 temp_ctr;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_4;
    u32 temp_r12;
    u32 temp_r12_2;
    u32 temp_r12_3;
    u32 temp_r12_4;
    u32 temp_r3;
    u32 temp_r4;
    u8 temp_r9;
    u8 temp_r9_3;
    s32 phi_r6;
    u8 *phi_r10;
    u8 phi_r9;
    u32 phi_r12;
    u32 phi_r11;
    u8 phi_r9_2;
    u32 phi_r12_2;
    s32 phi_ctr;
    s32 phi_r6_2;
    u32 phi_r12_3;
    s32 phi_r5;
    u32 phi_r3;
    s32 phi_r6_3;
    u8 phi_r9_3;
    u32 phi_r12_4;
    u32 phi_r12_5;
    s32 phi_r6_4;
    u32 phi_r3_2;

    temp_r12 = arg2 * (arg4 >> 1U) * 0x10;
    phi_r10 = (u8 *)&lbl_8027A930 + ((arg1 - 0x21) * 0xF);
    *((s32 *) &phi_r12) = temp_r12;
    phi_r11 = arg3 * arg5 * 0x10;
    *((s32 *) &phi_r12_2) = temp_r12;
    *((s32 *) &phi_r12_3) = temp_r12;
    phi_r5 = 0;
    phi_r3 = arg0;
    phi_r12_4 = temp_r12;
    phi_r12_5 = temp_r12;
    phi_r3_2 = arg0;
    do {
        temp_r4 = phi_r11 >> 4U;
        phi_r6 = 0;
        phi_r9 = 0x80U;
        phi_r9_2 = 0x80U;
        phi_r6_2 = 0;
        phi_r6_3 = 0;
        phi_r9_3 = 0x80U;
        phi_r6_4 = 0;
loop_10:
        if (phi_r6 < 8) {
            if (*phi_r10 & phi_r9) {
                temp_r28 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r28 + 4);
                sp28 = (f32) (phi_r12 >> 4U);
                *temp_r28 = sp28;
                sp20 = farg0;
                temp_r29 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                sp24 = (f32) temp_r4;
                M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29 + 4);
                *temp_r29 = sp24;
                temp_r29_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29_2 + 4);
                *temp_r29_2 = sp20;
                temp_r3 = phi_r3_2 + 1;
                phi_ctr = 8 - phi_r6;
                phi_r3 = temp_r3;
                phi_r3 = temp_r3;
                phi_r3 = temp_r3;
                phi_r3_2 = temp_r3;
                phi_r3_2 = temp_r3;
                if (phi_r6 < 8) {
loop_4:
                    if (!(*phi_r10 & phi_r9_2)) {
                        temp_r29_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                        sp14 = farg0;
                        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29_3 + 4);
                        sp1C = (f32) (phi_r12_2 >> 4U);
                        *temp_r29_3 = sp1C;
                        temp_r30 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                        sp18 = (f32) temp_r4;
                        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r30 + 4);
                        *temp_r30 = sp18;
                        temp_r31 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r31 + 4);
                        *temp_r31 = sp14;
                    } else {
                        temp_r12_2 = phi_r12_2 + arg4;
                        temp_r9 = (phi_r9_2 >> 1U) & 0x7F;
                        temp_r6 = phi_r6_4 + 1;
                        temp_ctr = phi_ctr - 1;
                        phi_r9_2 = temp_r9;
                        phi_r12_2 = temp_r12_2;
                        phi_ctr = temp_ctr;
                        phi_r6_2 = temp_r6;
                        phi_r12_3 = temp_r12_2;
                        phi_r6_3 = temp_r6;
                        phi_r9_3 = temp_r9;
                        phi_r12_4 = temp_r12_2;
                        phi_r12_5 = temp_r12_2;
                        phi_r6_4 = temp_r6;
                        if (temp_ctr != 0) {
                            goto loop_4;
                        }
                    }
                }
                if (phi_r6_2 == 8) {
                    temp_r9_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                    sp8 = farg0;
                    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r9_2 + 4);
                    sp10 = (f32) (phi_r12_3 >> 4U);
                    *temp_r9_2 = sp10;
                    temp_r6_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                    spC = (f32) temp_r4;
                    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r6_2 + 4);
                    *temp_r6_2 = spC;
                    temp_r6_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
                    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r6_3 + 4);
                    *temp_r6_3 = sp8;
                } else {
                    goto block_9;
                }
            } else {
block_9:
                temp_r12_3 = phi_r12_4 + arg4;
                temp_r9_3 = (phi_r9_3 >> 1U) & 0x7F;
                temp_r6_4 = phi_r6_3 + 1;
                *((s32 *) &phi_r6) = temp_r6_4;
                *((s32 *) &phi_r9) = temp_r9_3;
                *((s32 *) &phi_r12) = temp_r12_3;
                phi_r9_2 = temp_r9_3;
                phi_r12_2 = temp_r12_3;
                phi_r6_2 = temp_r6_4;
                phi_r12_3 = temp_r12_3;
                phi_r6_3 = temp_r6_4;
                phi_r9_3 = temp_r9_3;
                phi_r12_4 = temp_r12_3;
                phi_r12_5 = temp_r12_3;
                phi_r6_4 = temp_r6_4;
                goto loop_10;
            }
        }
        temp_r5 = phi_r5 + 1;
        temp_r12_4 = phi_r12_5 - (arg4 * 8);
        phi_r10 += 1;
        phi_r12 = temp_r12_4;
        phi_r11 += arg5;
        phi_r12_2 = temp_r12_4;
        phi_r12_3 = temp_r12_4;
        phi_r5 = temp_r5;
        phi_r12_4 = temp_r12_4;
        phi_r12_5 = temp_r12_4;
    } while (temp_r5 < 0xF);
    return phi_r3;
}
