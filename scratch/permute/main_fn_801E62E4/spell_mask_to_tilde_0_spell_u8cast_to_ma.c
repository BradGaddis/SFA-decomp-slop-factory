#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BF78;

u32 fn_801E62E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_r6;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 phi_r12;
    u8 *phi_r10;
    u8 *phi_r11;
    s32 phi_ctr;
    u8 *phi_r8;
    s32 phi_ctr_2;
    s32 phi_r8_2;
    f32 phi_f0;
    u8 *phi_r7;
    f32 phi_f0_2;
    s32 phi_ctr_3;
    s32 phi_r6;
    f32 phi_f0_3;
    u8 *phi_r5;
    f32 phi_f0_4;
    s32 phi_ctr_4;

    phi_r12 = 0;
    phi_r10 = (unsigned char *) (arg0 + 0x1000);
    phi_r11 = (unsigned char *) (arg0 + 0x2000);
    phi_ctr = 0x80;
    do {
        temp_r8 = phi_r12 - 0x80;
        temp_r8_2 = phi_r12 - 0x7F;
        M2C_FIELD(phi_r10, f32 *, 0xC) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r10, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r10, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r10, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r11, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r11, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r11, f32 *, 4) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r11, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r10, f32 *, 0x1C) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r10, f32 *, 0x18) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r10, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r10, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r11, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(phi_r11, f32 *, 0x18) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r11, f32 *, 0x14) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(phi_r11, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        temp_ctr = phi_ctr - 1;
        phi_r12 += 2;
        phi_r10 += 0x20;
        phi_r11 += 0x20;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    if ((0 < 0x30) != 0) {
        phi_r8 = (void *) arg0;
        phi_ctr_2 = 6;
        do {
            M2C_FIELD(phi_r8, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 8) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0) = (f32) (arg1 & 0xFF);
            M2C_FIELD(phi_r8, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x10) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x2C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x28) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x20) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x30) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x4C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x48) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x40) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x5C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x58) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x50) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x6C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x68) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x64) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x60) = (f32) (u8) arg1;
            M2C_FIELD(phi_r8, f32 *, 0x7C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x78) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x74) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(phi_r8, f32 *, 0x70) = (f32) (u8) arg1;
            temp_ctr_2 = phi_ctr_2 - 1;
            phi_r8 += 0x80;
            phi_ctr_2 = temp_ctr_2;
        } while (temp_ctr_2 != 0);
    }
    phi_r8_2 = 0x30;
    phi_r7 = (unsigned char *) (arg0 + 0x300);
    phi_ctr_3 = 0x29;
    do {
        temp_f7 = (f32) phi_r8_2 - M2C_FIELD(&lbl_8021BF78, f32 *, 0x54);
        if (temp_f7 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            phi_f0 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            phi_f0 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7 > M2C_FIELD(&lbl_8021BF78, f32 *, 0x50)) {

            } else {
                phi_f0 = temp_f7;
            }
        }
        temp_r8_3 = phi_r8_2 + 1;
        temp_f8 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x58) * phi_f0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(phi_r7, f32 *, 0xC) = temp_f8;
        temp_f7_2 = (f32) temp_r8_3 - M2C_FIELD(&lbl_8021BF78, f32 *, 0x54);
        M2C_FIELD(phi_r7, f32 *, 8) = temp_f8;
        M2C_FIELD(phi_r7, f32 *, 4) = temp_f8;
        M2C_FIELD(phi_r7, f32 *, 0) = (f32) (arg2 & ~0xFFFFFF00);
        if (temp_f7_2 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            phi_f0_2 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            phi_f0_2 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_2 > M2C_FIELD(&lbl_8021BF78, f32 *, 0x50)) {

            } else {
                phi_f0_2 = temp_f7_2;
            }
        }
        temp_f8_2 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x58) * phi_f0_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(phi_r7, f32 *, 0x1C) = temp_f8_2;
        M2C_FIELD(phi_r7, f32 *, 0x18) = temp_f8_2;
        M2C_FIELD(phi_r7, f32 *, 0x14) = temp_f8_2;
        M2C_FIELD(phi_r7, f32 *, 0x10) = (f32) (u8) arg2;
        temp_ctr_3 = phi_ctr_3 - 1;
        phi_r8_2 = temp_r8_3 + 1;
        phi_r7 += 0x20;
        phi_ctr_3 = temp_ctr_3;
    } while (temp_ctr_3 != 0);
    phi_r6 = 0x82;
    phi_r5 = (unsigned char *) (arg0 + 0x820);
    phi_ctr_4 = 0x3F;
    do {
        temp_f7_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x5C) - (f32) phi_r6;
        if (temp_f7_3 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            phi_f0_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            phi_f0_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_3 > M2C_FIELD(&lbl_8021BF78, f32 *, 0x50)) {

            } else {
                phi_f0_3 = temp_f7_3;
            }
        }
        temp_r6 = phi_r6 + 1;
        temp_f8_3 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x60) * phi_f0_3) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(phi_r5, f32 *, 0xC) = temp_f8_3;
        temp_f7_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x5C) - (f32) temp_r6;
        M2C_FIELD(phi_r5, f32 *, 8) = temp_f8_3;
        M2C_FIELD(phi_r5, f32 *, 4) = temp_f8_3;
        M2C_FIELD(phi_r5, f32 *, 0) = (f32) (u8) arg3;
        if (temp_f7_4 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            phi_f0_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            phi_f0_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_4 > M2C_FIELD(&lbl_8021BF78, f32 *, 0x50)) {

            } else {
                phi_f0_4 = temp_f7_4;
            }
        }
        temp_f8_4 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x60) * phi_f0_4) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(phi_r5, f32 *, 0x1C) = temp_f8_4;
        M2C_FIELD(phi_r5, f32 *, 0x18) = temp_f8_4;
        M2C_FIELD(phi_r5, f32 *, 0x14) = temp_f8_4;
        M2C_FIELD(phi_r5, f32 *, 0x10) = (f32) (u8) arg3;
        temp_ctr_4 = phi_ctr_4 - 1;
        phi_r6 = temp_r6 + 1;
        phi_r5 += 0x20;
        phi_ctr_4 = temp_ctr_4;
    } while (temp_ctr_4 != 0);
    return (u32) (u8) arg3;
}
