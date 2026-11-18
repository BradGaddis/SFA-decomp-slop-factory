#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_80219ED0;

u32 fn_801AE7D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    s32 temp_ctr;
    s32 temp_ctr_4;
    s32 __attribute__((aligned(16))) temp_ctr_2;
    u32 b0;
    s32 temp_ctr_3;
    s32 temp_ctr_5;
    s32 temp_ctr_7;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    u32 phi_r3_6;
    s32 temp_r7_2;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 temp_ctr_6;
    u32 temp_r3_5;
    u32 temp_r3_6;
    void *temp_r29;
    void *temp_r3_7;
    s32 phi_r3_2;
    u8 *temp_r8;
    u8 *temp_r9;
    s32 phi_r3;
    s32 phi_ctr;
    void *temp_r3_8;
    s8 *phi_r7;
    s32 phi_ctr_2;
    u32 phi_r4;
    u32 phi_r5;
    u8 *phi_r3_3;
    s32 phi_ctr_3;
    s32 phi_r7_2;
    u32 *phi_r3_4;
    s32 phi_ctr_4;
    s32 phi_r7_3;
    u8 *phi_r3_5;
    s32 phi_ctr_5;
    s32 phi_r7_4;
    u32 *phi_r10;
    u32 phi_ctr_6;
    s32 phi_r4_2;
    u8 *phi_r6;
    s32 phi_ctr_7;
    s32 temp_r7;

  temp_r8 = temp_r9 + 0x400;
     temp_r9 = (unsigned char *) (arg3 + 0x400);
    phi_r4 = arg1;
    phi_r5 = arg2;
    phi_r6 = (void *) arg3;
    if (0 <= 0xF) {
        M2C_FIELD(temp_r9, s8 *, 0x400) = 0;
        M2C_FIELD(temp_r8, s8 *, 1) = 0;
        M2C_FIELD(temp_r8, s8 *, 2) = 0;
        M2C_FIELD(temp_r8, s8 *, 3) = 0;
        M2C_FIELD(temp_r8, s8 *, 4) = 0;
        M2C_FIELD(temp_r8, s8 *, 5) = 0;
        M2C_FIELD(temp_r8, s8 *, 6) = 0;
        M2C_FIELD(temp_r8, s8 *, 7) = 0;
        M2C_FIELD(temp_r8, s8 *, 8) = 0;
        M2C_FIELD(temp_r8, s8 *, 9) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xA) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xB) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xC) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xD) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xE) = 0;
        M2C_FIELD(temp_r8, s8 *, 0xF) = 0;
    }
    phi_r3 = 0x10;
    phi_r3_6 = 0x10U;
    if (0x10 <= 0xEB) {
        phi_ctr = 0x1B;
        do {
            temp_r29 = temp_r8 + phi_r3;
            temp_r3 = phi_r3 + 8;
            M2C_FIELD(temp_r29, s8 *, 0) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0x10));
            M2C_FIELD(temp_r29, s8 *, 1) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xF));
            M2C_FIELD(temp_r29, s8 *, 2) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xE));
            M2C_FIELD(temp_r29, s8 *, 3) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xD));
            M2C_FIELD(temp_r29, s8 *, 4) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xC));
            M2C_FIELD(temp_r29, s8 *, 5) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xB));
            M2C_FIELD(temp_r29, s8 *, 6) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 0xA));
            M2C_FIELD(temp_r29, s8 *, 7) = (s8) (lbl_80219ED0 * (f32) (phi_r3 - 9));
            temp_ctr = phi_ctr - 1;
            phi_r3 = temp_r3;
            phi_ctr = temp_ctr;
            phi_r3_2 = temp_r3;
            phi_r3_6 = (u32) temp_r3;
        } while (temp_ctr != 0);
        phi_r7 = (signed char *) (temp_r8 + temp_r3);
        phi_ctr_2 = 0xEC - temp_r3;
        if (temp_r3 <= 0xEB) {
            do {
                temp_r3_2 = phi_r3_2 + 1;
                *phi_r7 = (s8) (lbl_80219ED0 * (f32) (phi_r3_2 - 0x10));
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r3_2 = temp_r3_2;
                phi_r7 += 1;
                phi_ctr_2 = temp_ctr_2;
                phi_r3_6 = (u32) temp_r3_2;
            } while (temp_ctr_2 != 0);
        }
    }
    if (0xEC <= 0xFF) {
        M2C_FIELD(temp_r8, s8 *, 0xEC) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xED) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xEE) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xEF) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF0) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF1) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF2) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF3) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF4) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF5) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF6) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF7) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF8) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xF9) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFA) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFB) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFC) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFD) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFE) = 0xFF;
        M2C_FIELD(temp_r8, s8 *, 0xFF) = 0xFF;
    }
    if ((u32) (arg2 + 0x80000000) == 0U) {
        phi_r5 = 0x7FFFFFFFU;
        phi_r3_6 = 0x80000000U;
    }
    if ((u32) (arg1 + 0x80000000) == 0U) {
        phi_r4 = 0x7FFFFFFFU;
        phi_r3_6 = 0x80000000U;
    }
    if (0 < 9) {
        M2C_FIELD(arg3, s32 *, 0x400) = 0;
        M2C_FIELD(temp_r9, s32 *, 4) = 0;
        M2C_FIELD(temp_r9, s32 *, 8) = 0;
        M2C_FIELD(temp_r9, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r9, s32 *, 0x10) = 0;
        M2C_FIELD(temp_r9, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r9, s32 *, 0x18) = 0;
        M2C_FIELD(temp_r9, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_r9, s32 *, 0x20) = 0;
    }
    M2C_FIELD(temp_r9, u32 *, 0x24) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x28) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x2C) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x30) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x34) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x38) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x3C) = phi_r4;
    M2C_FIELD(temp_r9, u32 *, 0x40) = phi_r4;
    if (phi_r4 == phi_r5) {
        phi_r7_2 = 0x11;
        if (0x11 < 0xE0) {
            phi_r3_3 = temp_r9 + 0x44;
            phi_ctr_3 = 5;
            do {
                M2C_FIELD(phi_r3_3, u32 *, 0) = phi_r4;
                temp_r7 = phi_r7_2 + 0x28;
                M2C_FIELD(phi_r3_3, u32 *, 4) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 8) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0xC) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x10) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x14) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x18) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x1C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x20) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x24) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x28) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x2C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x30) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x34) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x38) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x3C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x40) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x44) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x48) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x4C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x50) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x54) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x58) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x5C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x60) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x64) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x68) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x6C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x70) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x74) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x78) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x7C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x80) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x84) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x88) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x8C) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x90) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x94) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x98) = phi_r4;
                M2C_FIELD(phi_r3_3, u32 *, 0x9C) = phi_r4;
                temp_ctr_3 = phi_ctr_3 - 1;
                phi_r3_3 += 0xA0;
                phi_ctr_3 = temp_ctr_3;
                phi_r7_2 = temp_r7;
            } while (temp_ctr_3 != 0);
            temp_r3_3 = (unsigned int *) (temp_r9 + (temp_r7 * 4));
            phi_r3_4 = temp_r3_3;
            phi_ctr_4 = 0xE0 - temp_r7;
            phi_r3_6 = (u32) temp_r3_3;
            if (temp_r7 < 0xE0) {
                do {
                    *phi_r3_4 = phi_r4;
                    temp_r3_4 = phi_r3_4 + 4;
                    temp_ctr_4 = phi_ctr_4 - 1;
                    phi_r3_4 = temp_r3_4;
                    phi_ctr_4 = temp_ctr_4;
                    phi_r3_6 = (u32) temp_r3_4;
                } while (temp_ctr_4 != 0);
            }
        }
    } else {
        phi_r7_3 = 0x11;
        if (0x11 < 0xE0) {
            temp_r0 = (phi_r5 - phi_r4) / 207;
            phi_r3_5 = temp_r9 + 0x44;
            phi_ctr_5 = 0x19;
            do {
                M2C_FIELD(phi_r3_5, s32 *, 0) = (s32) (phi_r4 + ((phi_r7_3 - 0x11) * temp_r0));
                temp_r7_2 = phi_r7_3 + 8;
                M2C_FIELD(phi_r3_5, s32 *, 4) = (s32) (phi_r4 + ((phi_r7_3 - 0x10) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 8) = (s32) (phi_r4 + ((phi_r7_3 - 0xF) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 0xC) = (s32) (phi_r4 + ((phi_r7_3 - 0xE) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 0x10) = (s32) (phi_r4 + ((phi_r7_3 - 0xD) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 0x14) = (s32) (phi_r4 + ((phi_r7_3 - 0xC) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 0x18) = (s32) (phi_r4 + ((phi_r7_3 - 0xB) * temp_r0));
                M2C_FIELD(phi_r3_5, s32 *, 0x1C) = (s32) (phi_r4 + ((phi_r7_3 - 0xA) * temp_r0));
                temp_ctr_5 = phi_ctr_5 - 1;
                phi_r7_3 = temp_r7_2;
                phi_r3_5 += 0x20;
                phi_ctr_5 = temp_ctr_5;
                phi_r7_4 = temp_r7_2;
            } while (temp_ctr_5 != 0);
            temp_r3_5 = 0xE0 - temp_r7_2;
            phi_r10 = (unsigned int *) (temp_r9 + (temp_r7_2 * 4));
            phi_ctr_6 = temp_r3_5;
            phi_r3_6 = temp_r3_5;
            if (temp_r7_2 < 0xE0) {
                do {
                    temp_r3_6 = phi_r4 + ((phi_r7_4 - 0x11) * temp_r0);
                    *phi_r10 = temp_r3_6;
                    temp_ctr_6 = phi_ctr_6 - 1;
                    phi_r7_4 += 1;
                    phi_r10 += 4;
                    phi_ctr_6 = temp_ctr_6;
                    phi_r3_6 = temp_r3_6;
                } while (temp_ctr_6 != 0);
            }
        }
    }
    if (0xE0 < 0xF0) {
        M2C_FIELD(temp_r9, u32 *, 0x380) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x384) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x388) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x38C) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x390) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x394) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x398) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x39C) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3A0) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3A4) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3A8) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3AC) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3B0) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3B4) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3B8) = phi_r5;
        M2C_FIELD(temp_r9, u32 *, 0x3BC) = phi_r5;
    }
    if (0xF0 < 0x100) {
        M2C_FIELD(temp_r9, s32 *, 0x3C0) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3C4) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3C8) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3CC) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3D0) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3D4) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3D8) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3DC) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3E0) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3E4) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3E8) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3EC) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3F0) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3F4) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3F8) = 0x7FFFFFFF;
        M2C_FIELD(temp_r9, s32 *, 0x3FC) = 0x7FFFFFFF;
        phi_r3_6 = 0x80000000U;
    }
    phi_r4_2 = 0;
    if (0 <= 0xFF) {
        phi_ctr_7 = 0x10;
        do {
            temp_r3_7 = temp_r8 + phi_r4_2;
            temp_r4 = phi_r4_2 + 8;
            M2C_FIELD(phi_r6, s32 *, 0) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 0) * 4));
            M2C_FIELD(phi_r6, s32 *, 4) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 1) * 4));
            M2C_FIELD(phi_r6, s32 *, 8) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 2) * 4));
            M2C_FIELD(phi_r6, s32 *, 0xC) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 3) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x10) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 4) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x14) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 5) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x18) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 6) * 4));
            temp_r3_8 = temp_r8 + temp_r4;
            M2C_FIELD(phi_r6, s32 *, 0x1C) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_7, u8 *, 7) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x20) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 0) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x24) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 1) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x28) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 2) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x2C) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 3) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x30) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 4) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x34) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 5) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x38) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 6) * 4));
            M2C_FIELD(phi_r6, s32 *, 0x3C) = (s32) *(temp_r9 + (M2C_FIELD(temp_r3_8, u8 *, 7) * 4));
            temp_ctr_7 = phi_ctr_7 - 1;
            phi_r4_2 = temp_r4 + 8;
            phi_r6 += 0x40;
            phi_ctr_7 = temp_ctr_7;
            phi_r3_6 = (u32) temp_r3_8;
        } while (temp_ctr_7 != 0);
    }
    return phi_r3_6;
}
