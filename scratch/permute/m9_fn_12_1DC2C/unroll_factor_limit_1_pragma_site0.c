#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_D18;
__declspec(section ".data") extern f32 lbl_12_rodata_C18;
__declspec(section ".data") extern f32 lbl_12_rodata_C1C;
__declspec(section ".data") extern f32 lbl_12_rodata_C20;
__declspec(section ".data") extern const f32 lbl_12_rodata_C24;
__declspec(section ".data") extern const f32 lbl_12_rodata_C28;
extern M2C_UNK lbl_8021D1E0;
extern M2C_UNK lbl_802CD9C0;

void fn_12_1DC2C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp10;
    M2C_UNK *phi_r31;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f26;
    s32 phi_r22;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    s32 temp_ctr;
    s32 temp_ctr_2;
    M2C_UNK *phi_r23;
    s32 temp_r6;
    M2C_UNK *phi_r24;
    f32 phi_f2;
    f32 phi_f3;
    f32 phi_f4;
    f32 phi_f5;
    f32 phi_f6;
    s32 temp_r22;
    f32 temp_f27;
    f32 spC;
    M2C_UNK *phi_r7;
    s32 phi_ctr;
    M2C_UNK *phi_r31_2;
    M2C_UNK *phi_r7_2;
    s32 phi_ctr_2;

    temp_f26 = lbl_12_rodata_C18;
    temp_f27 = lbl_12_rodata_C1C;
    temp_f28 = lbl_12_rodata_C20;
    temp_f29 = lbl_12_rodata_C24;
    temp_f30 = lbl_12_rodata_C28;
    phi_r24 = &lbl_12_data_D18;
    phi_f2 = farg1;
    phi_f3 = farg2;
    phi_f4 = farg3;
    *((s32 *) &phi_f5) = farg4;
    phi_f6 = farg5;
    phi_r23 = &lbl_802CD9C0;
    phi_r22 = 0;
    phi_r31 = &lbl_12_data_D18;
    phi_r31_2 = &lbl_12_data_D18;
    do {
        temp_f1 = temp_f27 * M2C_FIELD(phi_r24, f32 *, 4);
        sp8 = temp_f26;
        spC = temp_f1;
        sp10 = -farg0 * M2C_FIELD(phi_r24, f32 *, 0);
        fn_80013454(temp_f1, phi_f2, phi_f3, phi_f4, phi_f5, phi_f6);
        temp_f5 = M2C_FIELD(phi_r24, f32 *, 0);
        temp_r22 = phi_r22 + 1;
        temp_f6 = temp_f28 - (temp_f5 * temp_f5);
        M2C_FIELD(phi_r23, f32 *, 0) = sp8;
        M2C_FIELD(phi_r23, f32 *, 4) = spC;
        M2C_FIELD(phi_r23, f32 *, 8) = sp10;
        M2C_FIELD(phi_r23, f32 *, 0x10) = temp_f28;
        temp_f3 = temp_f30 * ((f32) arg2 + temp_f5);
        M2C_FIELD(phi_r23, f32 *, 0x14) = temp_f28;
        temp_f4 = (farg1 * temp_f6) + (farg2 * (temp_f28 - temp_f6));
        M2C_FIELD(phi_r23, f32 *, 0x18) = temp_f28;
        temp_f2 = (temp_f29 * temp_f3) - (f32) (arg1 >> 8);
        M2C_FIELD(phi_r23, f32 *, 0x1C) = temp_f4;
        M2C_FIELD(phi_r23, f32 *, 0x20) = temp_f2;
        M2C_FIELD(phi_r23, f32 *, 0x24) = (f32) ((temp_f30 * M2C_FIELD(phi_r24, f32 *, 4)) - (f32) (arg1 >> 5));
        phi_r24 += 8;
        phi_f2 = temp_f2;
        phi_f3 = temp_f3;
        phi_f4 = temp_f4;
        phi_f5 = temp_f5;
        phi_f6 = temp_f6;
        phi_r23 += 0x30;
        phi_r22 = temp_r22;
    } while (temp_r22 < 0xA);
    fn_8015D214((s32) &lbl_8021D1E0);
    fn_801723C0((s32) &lbl_802CD9C0, 0xA, 0x100037C8, 0x02009914);
    temp_r6 = arg1 >> 9;
    phi_r7 = &lbl_802CD9C0;
    phi_r7_2 = &lbl_802CD9C0;
    if (arg2 & 1) {
        phi_ctr = 2;
        do {
            M2C_FIELD(phi_r7, f32 *, 0x20) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 0))) - (f32) temp_r6);
            M2C_FIELD(phi_r7, f32 *, 0x24) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 4)) - (f32) temp_r6);
            M2C_FIELD(phi_r7, f32 *, 0x50) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 8))) - (f32) temp_r6);
            M2C_FIELD(phi_r7, f32 *, 0x54) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 0xC)) - (f32) temp_r6);
            M2C_FIELD(phi_r7, f32 *, 0x80) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 0x10))) - (f32) temp_r6);
            M2C_FIELD(phi_r7, f32 *, 0x84) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31, f32 *, 0x14)) - (f32) temp_r6);
            temp_ctr = phi_ctr - 1;
            phi_r31 += 0x18;
            phi_r7 += 0x90;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
    } else {
        phi_ctr_2 = 2;
        do {
            M2C_FIELD(phi_r7_2, f32 *, 0x20) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * (lbl_12_rodata_C20 - M2C_FIELD(phi_r31_2, f32 *, 0)))) - (f32) temp_r6);
            M2C_FIELD(phi_r7_2, f32 *, 0x24) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31_2, f32 *, 4)) - (f32) temp_r6);
            M2C_FIELD(phi_r7_2, f32 *, 0x50) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * (lbl_12_rodata_C20 - M2C_FIELD(phi_r31_2, f32 *, 8)))) - (f32) temp_r6);
            M2C_FIELD(phi_r7_2, f32 *, 0x54) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31_2, f32 *, 0xC)) - (f32) temp_r6);
            M2C_FIELD(phi_r7_2, f32 *, 0x80) = (f32) ((lbl_12_rodata_C24 * (lbl_12_rodata_C28 * (lbl_12_rodata_C20 - M2C_FIELD(phi_r31_2, f32 *, 0x10)))) - (f32) temp_r6);
            M2C_FIELD(phi_r7_2, f32 *, 0x84) = (f32) ((lbl_12_rodata_C28 * M2C_FIELD(phi_r31_2, f32 *, 0x14)) - (f32) temp_r6);
            temp_ctr_2 = phi_ctr_2 - 1;
            phi_r31_2 += 0x18;
            phi_r7_2 += 0x90;
            phi_ctr_2 = temp_ctr_2;
        } while (temp_ctr_2 != 0);
    }
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0xE0);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0xE4);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x170) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0xB0);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x174) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0xB4);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x1A0) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x80);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x1A4) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x84);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x1D0) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x50);
    M2C_FIELD(&lbl_802CD9C0, f32 *, 0x1D4) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x54);
    fn_801723C0((s32) &lbl_802CD9C0, 0xA, 0x100037E2, 0x02009914);
}
