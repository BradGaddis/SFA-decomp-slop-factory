#include "types.h"

extern M2C_UNK fn_6_C1B8(); /* extern */
extern M2C_UNK fn_6_D4AC();     /* extern */
extern M2C_UNK fn_6_D510();                 /* extern */
extern u32 fn_6_D5D4();                    /* extern */
extern s32 fn_8_40D0();                        /* extern */
extern M2C_UNK fn_8_4144();                /* extern */
extern M2C_UNK fn_8_4174();           /* extern */
extern M2C_UNK fn_8_4DDC();                             /* extern */
extern void fn_6_153D8();
extern void fn_6_6918();
extern void fn_6_FA40();
__declspec(section ".data") extern f32 lbl_6_rodata_980;
__declspec(section ".data") extern f32 lbl_6_rodata_984;
__declspec(section ".data") extern f32 lbl_6_rodata_988;
__declspec(section ".data") extern f32 lbl_6_rodata_98C;
__declspec(section ".data") extern f32 lbl_6_rodata_990;
__declspec(section ".data") extern f32 lbl_6_rodata_994;
__declspec(section ".data") extern f32 lbl_6_rodata_998;
__declspec(section ".data") extern f32 lbl_6_rodata_99C;
__declspec(section ".data") extern f32 lbl_6_rodata_9A0;
__declspec(section ".data") extern f32 lbl_6_rodata_9A4;
__declspec(section ".data") extern f32 lbl_6_rodata_9A8;
__declspec(section ".data") extern f32 lbl_6_rodata_9AC;
__declspec(section ".data") extern f32 lbl_6_rodata_9B0;
__declspec(section ".data") extern f32 lbl_6_rodata_9B4;
__declspec(section ".data") extern f32 lbl_6_rodata_9B8;
__declspec(section ".data") extern f32 lbl_6_rodata_9BC;
__declspec(section ".data") extern f32 lbl_6_rodata_9C0;
__declspec(section ".data") extern f32 lbl_6_rodata_9C4;
__declspec(section ".data") extern f32 lbl_6_rodata_9C8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_9CC;
__declspec(section ".data") extern f32 lbl_6_rodata_9E0;
__declspec(section ".data") extern f32 lbl_6_rodata_9E4;
__declspec(section ".data") extern f32 lbl_6_rodata_9E8;
__declspec(section ".data") extern f32 lbl_6_rodata_9EC;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;

void fn_6_113E0(u8 *arg0) {
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    s32 temp_r22;
    s32 temp_r26;
    s32 temp_r27_2;
    u8 temp_r0;
    u8 temp_r3;
    u8 temp_r8;
    void *temp_r27;
    f32 phi_f29;
    f32 phi_f28;
    f32 phi_f30;
    s32 phi_r22;
    s32 phi_r4;
    s32 phi_r26;
    u32 phi_r31;
    f32 phi_f31;
    f32 phi_f30_2;
    f32 phi_f4;
    u32 phi_r30;
    f32 phi_f30_3;
    u32 phi_r29;
    s32 phi_r27;
    s32 phi_r28;
    f32 phi_f31_2;

    f32 __m2c_bw1;
    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_980, lbl_6_rodata_980, lbl_6_rodata_984, lbl_6_rodata_988, lbl_6_rodata_980, lbl_6_rodata_98C);
    phi_r4 = (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_990, lbl_6_rodata_994, lbl_6_rodata_998);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x5B) {

        } else {
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C);
            if (temp_f1 >= lbl_6_rodata_99C) {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x5C);
                phi_f29 = (lbl_6_rodata_9A0 * fn_8015EFD0((s32) ((lbl_6_rodata_9A4 * (temp_f1 - lbl_6_rodata_99C)) / lbl_6_rodata_9A8))) + lbl_6_rodata_9A0;
                if (temp_f2 > lbl_6_rodata_9AC) {
                    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f2 - lbl_6_rodata_9A8);
                }
            } else {
                temp_f29 = temp_f1 / lbl_6_rodata_99C;
                phi_f29 = temp_f29;
                if (temp_f29 > lbl_6_rodata_98C) {
                    phi_f29 = lbl_6_rodata_98C;
                }
            }
            temp_f28 = lbl_6_rodata_98C - ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x54) / lbl_6_rodata_9A8);
            phi_f28 = temp_f28;
            if (temp_f28 > lbl_6_rodata_98C) {
                phi_f28 = lbl_6_rodata_98C;
            }
            temp_f31 = M2C_FIELD(arg0, f32 *, 0xB8);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0U, 8U, phi_f29, phi_f28, phi_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0x4000U, 8U, phi_f29, phi_f28, phi_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0x8000U, 8U, phi_f29, phi_f28, phi_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0xC000U, 8U, phi_f29, phi_f28, phi_f28);
            fn_800A1160(0x10020088U, 0xEAU, 0x130U, temp_f31);
            temp_f29_2 = lbl_6_rodata_9B4;
            phi_f30 = lbl_6_rodata_9B0;
            phi_r22 = 0xF;
            do {
                fn_800A1160(0x10020089U, (u32) (s32) phi_f30, 0x13FU, temp_f31);
                temp_f30 = phi_f30 + temp_f29_2;
                temp_r22 = phi_r22 - 1;
                phi_f30 = temp_f30;
                phi_r22 = temp_r22;
            } while (temp_r22 > 0);
            fn_800A1160(0x1002008AU, (u32) (s32) temp_f30, 0x13FU, temp_f31);
            phi_r4 = (s32) (u32) (u64) fn_800A1160(0x1002008DU, 0x10DU, 0x134U, lbl_6_rodata_98C);
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 < 0x5F) {
            if ((s32) temp_r0 < 0x5D) {

            } else {
                fn_800A70F4((s32) &lbl_6_rodata_98C, phi_r4);
                fn_800A7134((s32) &lbl_6_rodata_98C);
                temp_f29_3 = lbl_6_rodata_9B4;
                phi_r26 = 0;
                phi_r31 = 0x128U;
                phi_r30 = 0x11CU;
                phi_r29 = 0x12BU;
                phi_r28 = 0x11D;
                do {
                    if (phi_r26 == (s8) M2C_FIELD(arg0, u8 *, 0x52)) {
                        if ((u8) M2C_FIELD(arg0, u8 *, 0x50) == 0x5E) {
                            temp_r8 = *(arg0 + (phi_r26 + 0x54));
                            temp_f30_2 = lbl_6_rodata_98C + (lbl_6_rodata_9BC - ((f32) (s8) temp_r8 / lbl_6_rodata_9C0));
                            phi_f30_2 = temp_f30_2;
                            if (temp_f30_2 > lbl_6_rodata_9B8) {
                                phi_f30_2 = lbl_6_rodata_9B8;
                            }
                            temp_f31_2 = lbl_6_rodata_98C - (lbl_6_rodata_98C - ((f32) (s8) temp_r8 / lbl_6_rodata_99C));
                            phi_f31 = temp_f31_2;
                            if (temp_f31_2 < lbl_6_rodata_980) {
                                phi_f31 = lbl_6_rodata_980;
                            }
                        } else {
                            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C);
                            if (temp_f1_2 >= lbl_6_rodata_99C) {
                                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x5C);
                                phi_f31 = (lbl_6_rodata_9A0 * fn_8015EFD0((s32) ((lbl_6_rodata_9A4 * (temp_f1_2 - lbl_6_rodata_99C)) / lbl_6_rodata_9A8))) + lbl_6_rodata_9A0;
                                if (temp_f2_2 > lbl_6_rodata_9AC) {
                                    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f2_2 - lbl_6_rodata_9A8);
                                }
                            } else {
                                temp_f31_3 = temp_f1_2 / lbl_6_rodata_99C;
                                phi_f31 = temp_f31_3;
                                if (temp_f31_3 > lbl_6_rodata_98C) {
                                    phi_f31 = lbl_6_rodata_98C;
                                }
                            }
                            temp_f30_3 = lbl_6_rodata_98C - ((f32) (s8) *(arg0 + (phi_r26 + 0x54)) / lbl_6_rodata_9A8);
                            phi_f30_2 = temp_f30_3;
                            if (temp_f30_3 > lbl_6_rodata_98C) {
                                phi_f30_2 = lbl_6_rodata_98C;
                            }
                        }
                        phi_f4 = lbl_6_rodata_98C;
                    } else {
                        temp_r27 = arg0 + phi_r26;
                        temp_f31_4 = lbl_6_rodata_98C - ((f32) (s8) M2C_FIELD(temp_r27, u8 *, 0x54) / lbl_6_rodata_99C);
                        phi_f31_2 = temp_f31_4;
                        if (temp_f31_4 > lbl_6_rodata_98C) {
                            phi_f31_2 = lbl_6_rodata_98C;
                        }
                        fn_800A0DB8((s32) &lbl_6_rodata_9A0);
                        temp_r3 = M2C_FIELD(temp_r27, u8 *, 0x58);
                        phi_f31 = phi_f31_2 * ((f32) (s8) temp_r3 / lbl_6_rodata_99C);
                        phi_f30_2 = ((s32)0);
                        phi_f4 = (f32) (s8) temp_r3 / lbl_6_rodata_9C4;
                    }
                    temp_f28_2 = phi_f4 * M2C_FIELD(arg0, f32 *, 0xB8);
                    fn_800A12A8(0x10020087U, 0xF0U, phi_r31, 0xFFU, 0xFFU, 0xFFU, 0U, 8U, phi_f31, phi_f30_2, phi_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, phi_r31, 0xFFU, 0xFFU, 0xFFU, 0x4000U, 8U, phi_f31, phi_f30_2, phi_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, phi_r31, 0xFFU, 0xFFU, 0xFFU, 0x8000U, 8U, phi_f31, phi_f30_2, phi_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, phi_r31, 0xFFU, 0xFFU, 0xFFU, 0xC000U, 8U, phi_f31, phi_f30_2, phi_f30_2);
                    fn_800A1160(0x10020088U, 0xE4U, phi_r30, temp_f28_2);
                    phi_f30_3 = lbl_6_rodata_9C8;
                    phi_r27 = 0x13;
loop_35:
                    fn_800A1160(0x10020089U, (u32) (s32) phi_f30_3, phi_r29, temp_f28_2);
                    temp_f30_4 = phi_f30_3 + temp_f29_3;
                    temp_r27_2 = phi_r27 - 1;
                    phi_f30_3 = temp_f30_4;
                    phi_r27 = temp_r27_2;
                    if (temp_r27_2 > 0) {
                        goto loop_35;
                    }
                    __m2c_bw1 = (fn_800A1160(0x1002008AU, (u32) (s32) temp_f30_4, phi_r29, temp_f28_2));
                    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_9CC, (*( f32 *)(void *)&__m2c_bw1));
                    fn_6_C1B8(0xE4, phi_r28, 0xB8, &sp8);
                    temp_r26 = phi_r26 + 1;
                    phi_r26 = temp_r26;
                    phi_r31 += 0x20;
                    phi_r30 += 0x20;
                    phi_r29 += 0x20;
                    phi_r28 += 0x20;
                } while (temp_r26 < 4);
            }
        }
    }
    fn_80177604();
}

void fn_6_11B9C(u8 *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_ctr;
    s32 temp_r3;
    s8 temp_r3_2;
    s8 temp_r3_3;
    s8 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r6;
    s32 phi_r7;
    s32 phi_ctr;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0xB8) + (lbl_80385B00 / lbl_6_rodata_99C);
        M2C_FIELD(arg0, f32 *, 0xB8) = temp_f1;
        if (temp_f1 > lbl_6_rodata_98C) {
            M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_6_rodata_98C;
        }
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xB0) + (s32) (lbl_6_rodata_9A4 / lbl_80385AF8);
    M2C_FIELD(arg0, s32 *, 0xB0) = temp_r3;
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) ((lbl_6_rodata_9A0 * fn_8015EFD0(temp_r3)) + lbl_6_rodata_9A0);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (M2C_FIELD(arg0, f32 *, 0x5C) + lbl_80385B00);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x68);
    if (temp_f1_2 >= lbl_6_rodata_980) {
        M2C_FIELD(arg0, f32 *, 0x68) = (f32) (temp_f1_2 + lbl_80385B00);
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) (lbl_6_rodata_98C - ((lbl_6_rodata_9A0 * fn_8015EFD0((s32) ((lbl_6_rodata_9A4 * M2C_FIELD(arg0, f32 *, 0x68)) / lbl_6_rodata_9E0))) + lbl_6_rodata_9A0));
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x60);
    if (temp_f2 != lbl_6_rodata_980) {
        temp_f0 = temp_f2 - lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x60) = temp_f0;
        if (temp_f0 < lbl_6_rodata_980) {
            M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_6_rodata_980;
        }
    }
    phi_r7 = 0;
    phi_ctr = 4;
    do {
        temp_r6 = arg0 + phi_r7;
        temp_r3_2 = (s8) ((f32) (s8) M2C_FIELD(temp_r6, u8 *, 0x54) - lbl_80385B00);
        M2C_FIELD(temp_r6, u8 *, 0x54) = (u8) temp_r3_2;
        if (temp_r3_2 < 0) {
            M2C_FIELD(temp_r6, u8 *, 0x54) = 0U;
        }
        temp_r3_3 = (s8) ((f32) (s8) M2C_FIELD(temp_r6, u8 *, 0x58) - lbl_80385B00);
        M2C_FIELD(temp_r6, u8 *, 0x58) = (u8) temp_r3_3;
        if (temp_r3_3 < 0) {
            M2C_FIELD(temp_r6, u8 *, 0x58) = 0U;
        }
        temp_ctr = phi_ctr - 1;
        phi_r7 += 1;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    temp_r4 = M2C_FIELD(arg0, void **, 0x1D4);
    if ((temp_r4 != NULL) && ((u32) M2C_FIELD(temp_r4, u32 *, 0) != 0U)) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x90) >= (s32) (M2C_FIELD((M2C_FIELD(temp_r4, s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s16 *, 2) - 1)) {
            fn_8_4144(0, 0);
            fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), u32 *, 0), 0, 0);
            if (((s32) M2C_FIELD(arg0, s32 *, 0x88) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x98) == 0)) {
                M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_6_rodata_980;
            }
            M2C_FIELD(arg0, s32 *, 0x88) = 1;
        }
        M2C_FIELD(arg0, s32 *, 0x90) = fn_8_40D0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), u32 *, 0), 0);
    }
    if (((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) != 0) && (fn_800A0DEC() != 5)) {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x70);
        if (temp_f2_2 >= lbl_6_rodata_980) {
            temp_f1_3 = temp_f2_2 + lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x70) = temp_f1_3;
            if (temp_f1_3 > lbl_6_rodata_9E4) {
                M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_6_rodata_9E8;
                M2C_FIELD(arg0, u8 *, 0x53) = 0U;
                fn_800A0E08(0xA);
                fn_800A0E4C(0x4AU, -1U);
            }
        }
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0x2:                                       /* switch 1 */
        if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 1) == 0) {
            M2C_FIELD(arg0, u32 *, 0x164) = fn_800C567C((u32) arg0, M2C_FIELD(arg0, u32 *, 0x4C), 0xCU, 0xCU, 0xDU);
            M2C_FIELD(arg0, u8 *, 0x50) = 4U;
            M2C_FIELD(&lbl_802995E0, u8 *, 1) = 1U;
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x50) = 0x5AU;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x53) == 0) {
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_6_rodata_980;
        }
        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_6_rodata_9EC;
        M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_6_rodata_980;
        M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_6_rodata_9E8;
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_6_rodata_980;
        fn_6_D4AC(arg0, 8, &lbl_6_rodata_980, lbl_6_rodata_980);
        fn_6_D510(arg0, 0);
    default:                                        /* switch 1 */
block_91:
        temp_r3_4 = M2C_FIELD(arg0, void **, 0x1D4);
        if ((temp_r3_4 != NULL) && ((u32) M2C_FIELD(temp_r3_4, u32 *, 0) != 0U)) {
            fn_8_4DDC();
            fn_8_4DDC(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), u32 *, 0));
        }
        return;
    case 0x4:                                       /* switch 1 */
        if ((u32) (*M2C_FIELD(arg0, u8 ***, 0x164) + 0x10000) == 0xFFFF) {
            M2C_FIELD(arg0, u8 *, 0x50) = 2U;
        }
        goto block_91;
    case 0x3:                                       /* switch 1 */
        M2C_FIELD(arg0, u8 *, 0x50) = 0x5AU;
        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_6_rodata_9EC;
        M2C_FIELD(arg0, f32 *, 0xB8) = (f32) lbl_6_rodata_980;
        M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_6_rodata_9E8;
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_6_rodata_980;
        fn_6_D4AC(arg0, 8, &lbl_6_rodata_9EC, lbl_6_rodata_980);
        fn_6_D510(arg0, 1);
        goto block_91;
    case 0x5A:                                      /* switch 1 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_6_rodata_980;
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_6_rodata_980;
            M2C_FIELD(arg0, s8 *, 0x54) = 0x1E;
            M2C_FIELD(arg0, u8 *, 0x50) = 0x5BU;
        case 0x5B:                                  /* switch 1 */
            if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
                if (fn_6_D5D4(0, 0x1100) != 0U) {
                    fn_80091E9C(0xEEU, 0U, 0U, 0U, lbl_6_rodata_98C, lbl_6_rodata_980);
                    M2C_FIELD(arg0, u8 *, 0x50) = 0x5CU;
                    fn_6_D510(arg0, 2);
                }
                temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_4;
                if (temp_f1_4 < lbl_6_rodata_980) {
                    M2C_FIELD(arg0, u8 *, 0x52) = -1U;
                    M2C_FIELD(arg0, u8 *, 0x50) = 0x5FU;
                }
            }
        }
        goto block_91;
    case 0x5C:                                      /* switch 1 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
            M2C_FIELD(arg0, u8 *, 0x52) = 0U;
            M2C_FIELD(arg0, u8 *, 0x50) = 0x5DU;
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_6_rodata_980;
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x54) = 0x1E;
        }
        goto block_91;
    case 0x5D:                                      /* switch 1 */
        if (fn_6_D5D4(0, 4) != 0U) {
            fn_80091E9C(0xE0U, 0U, 0U, 0U, lbl_6_rodata_98C, lbl_6_rodata_980);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_6_rodata_980;
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x58) = 0x14;
            temp_r3_5 = M2C_FIELD(arg0, u8 *, 0x52) + 1;
            M2C_FIELD(arg0, u8 *, 0x52) = (u8) temp_r3_5;
            temp_r5 = (u32) temp_r3_5 >> 0x1FU;
            temp_r3_6 = (temp_r3_5 << 0x1E) - temp_r5;
            M2C_FIELD(arg0, u8 *, 0x52) = (u8) (((temp_r3_6 << 2) | (temp_r3_6 >> 0x1EU)) + temp_r5);
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x54) = 0x1E;
            M2C_FIELD(arg0, s32 *, 0xB0) = 0;
        } else if (fn_6_D5D4(0, 8) != 0U) {
            fn_80091E9C(0xE0U, 0U, 0U, 0U, lbl_6_rodata_98C, lbl_6_rodata_980);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_6_rodata_980;
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x58) = 0x14;
            temp_r5_2 = (s8) M2C_FIELD(arg0, u8 *, 0x52) + 3;
            temp_r5_3 = temp_r5_2 >> 0x1FU;
            temp_r3_7 = (temp_r5_2 << 0x1E) - temp_r5_3;
            M2C_FIELD(arg0, u8 *, 0x52) = (u8) (((temp_r3_7 << 2) | (temp_r3_7 >> 0x1EU)) + temp_r5_3);
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x54) = 0x1E;
            M2C_FIELD(arg0, s32 *, 0xB0) = 0;
        } else if (fn_6_D5D4(0, 0x100) != 0U) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x53) == 0) {
                fn_800A0E08(0xA);
            }
            fn_80091E9C(0xEEU, 0U, 0U, 0U, lbl_6_rodata_98C, lbl_6_rodata_980);
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_6_rodata_980;
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x52)), s8 *, 0x54) = 0x1E;
            M2C_FIELD(arg0, u8 *, 0x50) = 0x5EU;
        }
        goto block_91;
    case 0x5E:                                      /* switch 1 */
        temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x5C);
        if (temp_f1_5 >= lbl_6_rodata_99C) {
            fn_6_D510(arg0, 3);
            M2C_FIELD(arg0, u8 *, 0x50) = 0x5FU;
        } else if ((temp_f1_5 >= lbl_6_rodata_9C0) && ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x52) != -1) && ((s8) M2C_FIELD(arg0, u8 *, 0x53) == 0)) {
            M2C_FIELD(arg0, u8 *, 0x53) = 1U;
            fn_800A0E4C(1U, -1U);
        }
        goto block_91;
    case 0x5F:                                      /* switch 1 */
        if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
            temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x52);
            switch ((s8) temp_r0_2) {               /* switch 2; irregular */
            case -1:                                /* switch 2 */
                M2C_FIELD(&lbl_802995E0, s8 *, 0x1B) = 3;
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            case 0:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0xAC) = 0xA;
                M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_6_FA40);
                M2C_FIELD(arg0, u8 *, 0x50) = 2U;
                goto block_91;
            case 1:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0xAC) = 0;
                M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_6_6918);
                M2C_FIELD(arg0, u8 *, 0x50) = 2U;
                goto block_91;
            case 2:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0xAC) = 0x14;
                M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_6_153D8);
                M2C_FIELD(arg0, u8 *, 0x50) = 2U;
                goto block_91;
            case 3:                                 /* switch 2 */
                M2C_FIELD(arg0, s32 *, 0xAC) = 0x28;
                M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_6_153D8);
                M2C_FIELD(arg0, u8 *, 0x50) = 2U;
                goto block_91;
            }
        } else {
            goto block_91;
        }
        break;
    case 0x60:                                      /* switch 1 */
        if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
            M2C_FIELD(arg0, u8 *, 0x50) = 2U;
        }
        goto block_91;
    }
}
