#include "types.h"

extern M2C_UNK fn_8001475C(); /* extern */
extern void fn_12_20BCC();
extern void fn_12_20BD0();
extern void fn_12_20C00();
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D00;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D80;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern f32 lbl_12_rodata_DCC;
__declspec(section ".data") extern f32 lbl_12_rodata_DD4;
__declspec(section ".data") extern f32 lbl_12_rodata_E20;
__declspec(section ".data") extern f32 lbl_12_rodata_E5C;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E74;
__declspec(section ".data") extern f32 lbl_12_rodata_EAC;
__declspec(section ".data") extern f32 lbl_12_rodata_EB4;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;

void fn_12_24750(u8 *arg0) {
    M2C_UNK sp3C;
    M2C_UNK sp30;
    s16 sp2C;
    s16 sp2A;
    s16 sp28;
    u16 sp24;
    s32 sp20;
    M2C_UNK sp18;
    M2C_UNK sp10;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r26;
    s16 temp_r26_2;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r22_3;
    s32 temp_r25;
    s32 temp_r4_4;
    u16 temp_r7;
    u16 temp_r7_2;
    u32 temp_r3_2;
    u32 temp_r3_3;
    void *temp_r30;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r5;
    u8 *phi_r26;
    s32 phi_r22;
    s32 phi_r25;
    f32 *phi_r24;
    u8 *phi_r24_2;
    u8 *phi_r23;
    s32 phi_r22_2;
    s32 phi_r25_2;
    s32 phi_r24_3;
    u8 *phi_r25_3;
    s32 phi_r22_3;
    u8 *phi_r24_4;
    u8 *phi_r25_4;
    u8 *phi_r23_2;
    s32 phi_r22_4;
    f32 phi_f1;

    temp_r30 = M2C_FIELD(arg0, void **, 0x10);
    __typeof__(fn_800135E8((s32) (arg0 + 0x284), (s32) &sp28, 0, (s32) &sp30)) __m2c_bw1;
    __typeof__(fn_80014E84((u32) (arg0 + 0x40), (u32) &sp28, 0U, (u32) &sp30)) __m2c_bw2;
    f32 __m2c_bw3;
    __typeof__(fn_800135E8((s32) (arg0 + 0x284), (s32) &sp28, 0, 0)) __m2c_bw4;
    __typeof__(fn_800D335C((u32) &sp18, 0U, 0U, 0x270U, (u32) &sp30, (u32) &sp20, 4U, 1U, lbl_12_rodata_E5C)) __m2c_bw5;
    __typeof__(fn_8009145C(0x50U, (u32) (arg0 + 0x100), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_D54, lbl_12_rodata_D58)) __m2c_bw6;
    __typeof__(fn_800D335C((u32) &sp10, 0U, 0U, 0x231U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_D80)) __m2c_bw7;
    __typeof__(fn_800D335C((u32) &sp8, 0U, 0U, 0x235U, (u32) (arg0 + 0x1E8), 0U, 0U, 1U, lbl_12_rodata_D80)) __m2c_bw8;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        temp_f31 = lbl_12_rodata_EB4;
        phi_r26 = arg0;
        phi_r22 = 0;
        phi_r25 = 0;
        phi_r24 = (u8 *)&lbl_12_data_D68 + 0x290;
        do {
            sp28 = M2C_FIELD(phi_r26, s16 *, 0x198);
            sp2A = M2C_FIELD(phi_r26, s16 *, 0x19A);
            sp2C = M2C_FIELD(phi_r26, s16 *, 0x19C);
            if ((phi_r22 > 0) && (phi_r22 < 5) && ((s16) M2C_FIELD(arg0, s16 *, 0x322) != 0)) {
                sp28 = (s16) ((lbl_12_rodata_E20 * (lbl_12_rodata_EAC + fn_8015F068((M2C_FIELD(arg0, s32 *, 0x330) * 2) - phi_r25))) + (f32) sp28);
            }
            if ((phi_r22 == 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x322) == 4)) {
                sp28 = (s16) ((lbl_12_rodata_DD4 * (lbl_12_rodata_EAC + fn_8015F068(M2C_FIELD(arg0, s32 *, 0x330) * 2))) + (f32) sp28);
            }
            temp_r0 = sp28 - M2C_FIELD(phi_r26, s16 *, 0x144);
            sp28 = temp_r0;
            temp_f2 = lbl_80385B00 * *phi_r24;
            sp2A -= M2C_FIELD(phi_r26, s16 *, 0x146);
            sp2C -= M2C_FIELD(phi_r26, s16 *, 0x148);
            M2C_FIELD(phi_r26, s16 *, 0x16E) = (s16) (((f32) temp_r0 * temp_f2) + (f32) M2C_FIELD(phi_r26, s16 *, 0x16E));
            M2C_FIELD(phi_r26, s16 *, 0x170) = (s16) (((f32) sp2A * temp_f2) + (f32) M2C_FIELD(phi_r26, s16 *, 0x170));
            M2C_FIELD(phi_r26, s16 *, 0x172) = (s16) (((f32) sp2C * temp_f2) + (f32) M2C_FIELD(phi_r26, s16 *, 0x172));
            temp_f2_2 = temp_f31 * lbl_80385B00;
            temp_r0_2 = M2C_FIELD(phi_r26, s16 *, 0x16E);
            temp_r22 = phi_r22 + 1;
            M2C_FIELD(phi_r26, s16 *, 0x16E) = (s16) (((f32) temp_r0_2 * temp_f2_2) + (f32) temp_r0_2);
            temp_r0_3 = M2C_FIELD(phi_r26, s16 *, 0x170);
            M2C_FIELD(phi_r26, s16 *, 0x170) = (s16) (((f32) temp_r0_3 * temp_f2_2) + (f32) temp_r0_3);
            temp_r0_4 = M2C_FIELD(phi_r26, s16 *, 0x172);
            M2C_FIELD(phi_r26, s16 *, 0x172) = (s16) (((f32) temp_r0_4 * temp_f2_2) + (f32) temp_r0_4);
            M2C_FIELD(phi_r26, s16 *, 0x144) = (s16) (M2C_FIELD(phi_r26, s16 *, 0x144) + M2C_FIELD(phi_r26, s16 *, 0x16E));
            M2C_FIELD(phi_r26, s16 *, 0x146) = (s16) (M2C_FIELD(phi_r26, s16 *, 0x146) + M2C_FIELD(phi_r26, s16 *, 0x170));
            M2C_FIELD(phi_r26, s16 *, 0x148) = (s16) (M2C_FIELD(phi_r26, s16 *, 0x148) + M2C_FIELD(phi_r26, s16 *, 0x172));
            phi_r26 += 6;
            phi_r22 = temp_r22;
            phi_r25 += 0x1000;
            phi_r24 += 4;
        } while (temp_r22 < 7);
        fn_800139B8((s32) &sp3C, (s32) (arg0 + 0x10C), 0, (s32) (arg0 + 0x100));
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        phi_r24_2 = arg0;
        phi_r23 = arg0;
        phi_r22_2 = (s32) ((u8 *)&lbl_12_data_D68 + 8);
        phi_r25_2 = 0;
        do {
            fn_800139B8(phi_r24_2 + 0x1C4, phi_r23 + 0x144, 0, phi_r22_2);
            if ((s16) M2C_FIELD(phi_r22_2, s16 *, 0xC) >= 0) {
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else {
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            temp_r25 = phi_r25_2 + 1;
            phi_r24_2 += 0x30;
            phi_r23 += 6;
            phi_r22_2 += 0x10;
            phi_r25_2 = temp_r25;
        } while (temp_r25 < 7);
        sp28 = 0;
        sp2A = 0;
        sp2C = 0;
        __m2c_bw1 = (fn_800135E8((s32) (arg0 + 0x284), (s32) &sp28, 0, (s32) &sp30));
        fn_80013454((*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) sp28;
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) sp2A;
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) sp2C;
        temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x322);
        __m2c_bw2 = (fn_80014E84((u32) (arg0 + 0x40), (u32) &sp28, 0U, (u32) &sp30));
        phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
        if (temp_r0_5 != 3) {
            if (temp_r0_5 < 3) {
                if (temp_r0_5 != 1) {
                    if (temp_r0_5 < 1) {
                        if (temp_r0_5 < 0) {

                        } else {
                            temp_r4 = (u8 *)&lbl_12_data_D68 + 0x248;
                            M2C_FIELD(arg0, s16 *, 0x198) = (s16) M2C_FIELD(temp_r4, s16 *, 0x38);
                            M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                            M2C_FIELD(arg0, s16 *, 0x19C) = 0;
                            M2C_FIELD(arg0, s16 *, 0x19E) = (s16) M2C_FIELD(temp_r4, s16 *, 0x3A);
                            M2C_FIELD(arg0, s16 *, 0x1A0) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1A2) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(temp_r4, s16 *, 0x3C);
                            M2C_FIELD(arg0, s16 *, 0x1A6) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1A8) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) M2C_FIELD(temp_r4, s16 *, 0x3E);
                            M2C_FIELD(arg0, s16 *, 0x1AC) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r4, s16 *, 0x40);
                            M2C_FIELD(arg0, s16 *, 0x1B2) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1B4) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r4, s16 *, 0x42);
                            M2C_FIELD(arg0, s16 *, 0x1B8) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1BA) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r4, s16 *, 0x44);
                            M2C_FIELD(arg0, s16 *, 0x1BE) = 0;
                            M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
                        }
                    } else if ((s16) M2C_FIELD(arg0, s16 *, 0x326) != 0) {
                        M2C_FIELD(arg0, s16 *, 0x322) = 1;
                        M2C_FIELD(arg0, s16 *, 0x324) = 0;
                    } else {
                        temp_r4_2 = (u8 *)&lbl_12_data_D68 + 0x248;
                        M2C_FIELD(arg0, s16 *, 0x198) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0xE);
                        M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                        M2C_FIELD(arg0, s16 *, 0x19C) = 0;
                        M2C_FIELD(arg0, s16 *, 0x19E) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x10);
                        M2C_FIELD(arg0, s16 *, 0x1A0) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1A2) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x12);
                        M2C_FIELD(arg0, s16 *, 0x1A6) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1A8) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x14);
                        M2C_FIELD(arg0, s16 *, 0x1AC) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x16);
                        M2C_FIELD(arg0, s16 *, 0x1B2) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1B4) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x18);
                        M2C_FIELD(arg0, s16 *, 0x1B8) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1BA) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x1A);
                        M2C_FIELD(arg0, s16 *, 0x1BE) = 0;
                        M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
                        if ((s16) M2C_FIELD(arg0, s16 *, 0x14A) < -0x1C00) {
                            M2C_FIELD(arg0, s16 *, 0x1B6) = -0x1000;
                            M2C_FIELD(arg0, s16 *, 0x1BC) = 0x3000;
                        }
                        if ((s16) M2C_FIELD(arg0, s16 *, 0x168) > 0x1F00) {
                            M2C_FIELD(arg0, s16 *, 0x324) = (s16) (M2C_FIELD(arg0, s16 *, 0x324) - 1);
                            M2C_FIELD(arg0, s16 *, 0x322) = 3;
                            M2C_FIELD(arg0, s32 *, 0x32C) = 0x1E00;
                            sp28 = 0;
                            sp2A = 0;
                            sp2C = 0;
                            __m2c_bw4 = (fn_800135E8((s32) (arg0 + 0x284), (s32) &sp28, 0, 0));
                            __m2c_bw3 = (fn_80013454((*( f32 *)(void *)&__m2c_bw4), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
                            fn_80099F6C((u32) arg0, (u32) &sp30, (u32) &sp28, M2C_FIELD(arg0, void **, 0x10) + 0x124, 1U, (*( f32 *)(void *)&__m2c_bw3), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                            sp20 = M2C_FIELD(&lbl_12_rodata_D00, s32 *, 0);
                            sp24 = M2C_FIELD(&lbl_12_rodata_D00, u16 *, 4);
                            __m2c_bw5 = (fn_800D335C((u32) &sp18, 0U, 0U, 0x270U, (u32) &sp30, (u32) &sp20, 4U, 1U, lbl_12_rodata_E5C));
                            phi_f1 = (*( f32 *)(void *)&__m2c_bw5);
                        }
                    }
                } else {
                    temp_r3 = (u8 *)&lbl_12_data_D68 + 0x248;
                    M2C_FIELD(arg0, s16 *, 0x198) = (s16) M2C_FIELD(&lbl_12_data_D68, s16 *, 0x248);
                    M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 0;
                    M2C_FIELD(arg0, s16 *, 0x19E) = (s16) M2C_FIELD(temp_r3, s16 *, 2);
                    M2C_FIELD(arg0, s16 *, 0x1A0) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A2) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(temp_r3, s16 *, 4);
                    M2C_FIELD(arg0, s16 *, 0x1A6) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A8) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) M2C_FIELD(temp_r3, s16 *, 6);
                    M2C_FIELD(arg0, s16 *, 0x1AC) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r3, s16 *, 8);
                    M2C_FIELD(arg0, s16 *, 0x1B2) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B4) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r3, s16 *, 0xA);
                    M2C_FIELD(arg0, s16 *, 0x1B8) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1BA) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r3, s16 *, 0xC);
                    M2C_FIELD(arg0, s16 *, 0x1BE) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
                    if ((s16) M2C_FIELD(arg0, s16 *, 0x324) > 0) {
                        M2C_FIELD(arg0, s16 *, 0x322) = 2;
                        __m2c_bw6 = (fn_8009145C(0x50U, (u32) (arg0 + 0x100), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_D54, lbl_12_rodata_D58));
                        phi_f1 = (*( f32 *)(void *)&__m2c_bw6);
                    }
                }
            } else if (temp_r0_5 != 5) {
                if (temp_r0_5 < 5) {
                    temp_r4_3 = (u8 *)&lbl_12_data_D68 + 0x248;
                    M2C_FIELD(arg0, s16 *, 0x198) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x1C);
                    M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 0;
                    M2C_FIELD(arg0, s16 *, 0x19E) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x1E);
                    M2C_FIELD(arg0, s16 *, 0x1A0) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A2) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x20);
                    M2C_FIELD(arg0, s16 *, 0x1A6) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1A8) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x22);
                    M2C_FIELD(arg0, s16 *, 0x1AC) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x24);
                    M2C_FIELD(arg0, s16 *, 0x1B2) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B4) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x26);
                    M2C_FIELD(arg0, s16 *, 0x1B8) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1BA) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r4_3, s16 *, 0x28);
                    M2C_FIELD(arg0, s16 *, 0x1BE) = 0;
                    M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
                }
            } else {
                temp_r5 = (u8 *)&lbl_12_data_D68 + 0x248;
                temp_f30 = lbl_12_rodata_DCC;
                M2C_FIELD(arg0, s16 *, 0x198) = (s16) M2C_FIELD(temp_r5, s16 *, 0x2A);
                M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                M2C_FIELD(arg0, s16 *, 0x19C) = 0;
                M2C_FIELD(arg0, s16 *, 0x19E) = (s16) M2C_FIELD(temp_r5, s16 *, 0x2C);
                M2C_FIELD(arg0, s16 *, 0x1A0) = 0;
                M2C_FIELD(arg0, s16 *, 0x1A2) = 0;
                M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(temp_r5, s16 *, 0x2E);
                M2C_FIELD(arg0, s16 *, 0x1A6) = 0;
                M2C_FIELD(arg0, s16 *, 0x1A8) = 0;
                M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) M2C_FIELD(temp_r5, s16 *, 0x30);
                M2C_FIELD(arg0, s16 *, 0x1AC) = 0;
                M2C_FIELD(arg0, s16 *, 0x1AE) = 0;
                M2C_FIELD(arg0, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r5, s16 *, 0x32);
                M2C_FIELD(arg0, s16 *, 0x1B2) = 0;
                M2C_FIELD(arg0, s16 *, 0x1B4) = 0;
                M2C_FIELD(arg0, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r5, s16 *, 0x34);
                M2C_FIELD(arg0, s16 *, 0x1B8) = 0;
                M2C_FIELD(arg0, s16 *, 0x1BA) = 0;
                M2C_FIELD(arg0, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r5, s16 *, 0x36);
                M2C_FIELD(arg0, s16 *, 0x1BE) = 0;
                M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
                phi_r24_3 = 0x4000;
                phi_r25_3 = arg0 + 6;
                phi_r22_3 = 1;
                do {
                    temp_f1 = fn_8015EFD0((M2C_FIELD(arg0, s32 *, 0x330) * 8) - phi_r24_3);
                    temp_r22_2 = phi_r22_3 + 1;
                    M2C_FIELD(phi_r25_3, s16 *, 0x19A) = (s16) (temp_f30 * temp_f1);
                    phi_r24_3 += 0x4000;
                    phi_r25_3 += 6;
                    phi_r22_3 = temp_r22_2;
                    phi_f1 = temp_f1;
                } while (temp_r22_2 < 5);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x32C) <= 0) {
                    if ((s16) M2C_FIELD(temp_r30, s16 *, 0x174) < 6) {
                        M2C_FIELD(arg0, s16 *, 0x322) = 1;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x322) = 4;
                    }
                }
                M2C_FIELD(arg0, s16 *, 0x324) = 0;
            }
        } else if ((s16) M2C_FIELD(arg0, s16 *, 0x326) != 0) {
            M2C_FIELD(arg0, s16 *, 0x322) = 1;
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0x32C) <= 0) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0x324) > 0) {
                M2C_FIELD(arg0, s16 *, 0x322) = 2;
            } else {
                M2C_FIELD(arg0, s16 *, 0x322) = 1;
            }
        }
        M2C_FIELD(arg0, s16 *, 0xC8) = 0;
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x326) == 1) {
            phi_r24_4 = arg0 + 2;
            phi_r25_4 = (u8 *)&lbl_12_data_D68 + 8 + 0x10;
            phi_r23_2 = arg0 + 0x30;
            phi_r22_4 = 1;
            do {
                fn_80067B58((u32) M2C_FIELD(phi_r24_4, s16 *, 0x314));
                M2C_FIELD(phi_r24_4, s16 *, 0x314) = -1;
                temp_r26 = M2C_FIELD(phi_r25_4, s16 *, 0xE);
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) M2C_FIELD(arg0, void **, 0x10), -1, 0x400);
                if (temp_r3_2 != 0) {
                    M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0x110;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) = &lbl_12_rodata_E74;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = &fn_12_20C00;
                    temp_r7 = M2C_FIELD(temp_r3_2, u16 *, 6) | 1;
                    M2C_FIELD(temp_r3_2, u16 *, 6) = temp_r7;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = &fn_12_20BD0;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = &fn_12_20BCC;
                    M2C_FIELD(temp_r3_2, s32 *, 0x104) = 0x7800;
                    M2C_FIELD(temp_r3_2, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                    M2C_FIELD(temp_r3_2, s16 *, 0x102) = temp_r26;
                    fn_8001475C(temp_r3_2 + 0xCC, phi_r23_2 + 0x1C4, &fn_12_20BCC, &fn_12_20BD0, temp_r7);
                    temp_f30_2 = M2C_FIELD(phi_r23_2, f32 *, 0x1EC) - M2C_FIELD(arg0, f32 *, 0x104);
                    temp_f29 = M2C_FIELD(phi_r23_2, f32 *, 0x1E8) - M2C_FIELD(arg0, f32 *, 0x100);
                    temp_f31_2 = M2C_FIELD(phi_r23_2, f32 *, 0x1F0) - M2C_FIELD(arg0, f32 *, 0x108);
                    temp_f1_2 = (temp_f31_2 * temp_f31_2) + ((temp_f29 * temp_f29) + (temp_f30_2 * temp_f30_2));
                    if (temp_f1_2 > lbl_12_rodata_D58) {
                        temp_f1_3 = (f32) __frsqrte(temp_f1_2) * lbl_12_rodata_D4C;
                        temp_f29_2 = temp_f29 * temp_f1_3;
                        temp_f30_3 = temp_f30_2 * temp_f1_3;
                        temp_f31_3 = temp_f31_2 * temp_f1_3;
                        M2C_FIELD(temp_r3_2, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f29_2);
                        M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_3);
                        M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_3);
                    } else {
                        M2C_FIELD(temp_r3_2, f32 *, 0xC0) = (f32) lbl_12_rodata_D58;
                        M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) lbl_12_rodata_D58;
                        M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
                    }
                    M2C_FIELD(temp_r3_2, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                    M2C_FIELD(temp_r3_2, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                    M2C_FIELD(temp_r3_2, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                }
                temp_r22_3 = phi_r22_4 + 1;
                phi_r24_4 += 2;
                phi_r25_4 += 0x10;
                phi_r23_2 += 0x30;
                phi_r22_4 = temp_r22_3;
            } while (temp_r22_3 < 7);
            __m2c_bw7 = (fn_800D335C((u32) &sp10, 0U, 0U, 0x231U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_D80));
            temp_f1_4 = (*( f32 *)(void *)&__m2c_bw7);
            M2C_FIELD(arg0, s16 *, 0x326) = (s16) (M2C_FIELD(arg0, s16 *, 0x326) + 1);
            phi_f1 = temp_f1_4;
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x328) == 1) {
            fn_80067B58((u32) M2C_FIELD(arg0, s16 *, 0x314));
            temp_r26_2 = M2C_FIELD(((u8 *)&lbl_12_data_D68 + 8), s16 *, 0xE);
            temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) M2C_FIELD(arg0, void **, 0x10), -1, 0x400);
            if (temp_r3_3 != 0) {
                M2C_FIELD(temp_r3_3, s16 *, 0xE) = 0x110;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x1C) = &lbl_12_rodata_E74;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = &fn_12_20C00;
                temp_r7_2 = M2C_FIELD(temp_r3_3, u16 *, 6) | 1;
                M2C_FIELD(temp_r3_3, u16 *, 6) = temp_r7_2;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = &fn_12_20BD0;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = &fn_12_20BCC;
                M2C_FIELD(temp_r3_3, s32 *, 0x104) = 0x7800;
                M2C_FIELD(temp_r3_3, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                M2C_FIELD(temp_r3_3, s16 *, 0x102) = temp_r26_2;
                fn_8001475C(temp_r3_3 + 0xCC, arg0 + 0x1C4, &fn_12_20BCC, &fn_12_20BD0, temp_r7_2);
                temp_f30_4 = M2C_FIELD(arg0, f32 *, 0x1EC) - M2C_FIELD(temp_r30, f32 *, 0x11C);
                temp_f29_3 = M2C_FIELD(arg0, f32 *, 0x1E8) - M2C_FIELD(temp_r30, f32 *, 0x118);
                temp_f31_4 = M2C_FIELD(arg0, f32 *, 0x1F0) - M2C_FIELD(temp_r30, f32 *, 0x120);
                temp_f1_5 = (temp_f31_4 * temp_f31_4) + ((temp_f29_3 * temp_f29_3) + (temp_f30_4 * temp_f30_4));
                if (temp_f1_5 > lbl_12_rodata_D58) {
                    temp_f1_6 = (f32) __frsqrte(temp_f1_5) * lbl_12_rodata_D4C;
                    temp_f29_4 = temp_f29_3 * temp_f1_6;
                    temp_f30_5 = temp_f30_4 * temp_f1_6;
                    temp_f31_5 = temp_f31_4 * temp_f1_6;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f29_4);
                    M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_5);
                    M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_5);
                } else {
                    M2C_FIELD(temp_r3_3, f32 *, 0xC0) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
                }
                M2C_FIELD(temp_r3_3, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3_3, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3_3, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
            }
            __m2c_bw8 = (fn_800D335C((u32) &sp8, 0U, 0U, 0x235U, (u32) (arg0 + 0x1E8), 0U, 0U, 1U, lbl_12_rodata_D80));
            temp_f1_7 = (*( f32 *)(void *)&__m2c_bw8);
            M2C_FIELD(arg0, s16 *, 0x328) = (s16) (M2C_FIELD(arg0, s16 *, 0x328) + 1);
            phi_f1 = temp_f1_7;
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x326) == 0) {
            fn_80013454(phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            fn_8008A6F4(&sp30, (s32) &lbl_12_rodata_D9C);
        }
        temp_r4_4 = M2C_FIELD(arg0, s32 *, 0x32C);
        if (temp_r4_4 > 0) {
            M2C_FIELD(arg0, s32 *, 0x32C) = (s32) (temp_r4_4 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x32C) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x32C) = 0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x330) = (s32) (M2C_FIELD(arg0, s32 *, 0x330) + lbl_80385AFC);
        fn_8001FDE0(arg0);
        if ((s16) M2C_FIELD(temp_r30, s16 *, 0x174) == 0xD) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}