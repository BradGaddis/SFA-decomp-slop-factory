#include "types.h"

extern f32 fn_11_38D38();                 /* extern */
extern s32 fn_11_3C948();      /* extern */
extern s32 fn_11_416B8();           /* extern */
extern s32 fn_11_41F98();                            /* extern */
extern M2C_UNK fn_11_42154(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_119C;
__declspec(section ".data") extern f32 lbl_11_rodata_11A8;
__declspec(section ".data") extern f32 lbl_11_rodata_11AC;
__declspec(section ".data") extern f32 lbl_11_rodata_11B0;
__declspec(section ".data") extern f32 lbl_11_rodata_11B4;
__declspec(section ".data") extern f32 lbl_11_rodata_11B8;
__declspec(section ".data") extern f32 lbl_11_rodata_11BC;
__declspec(section ".data") extern f32 lbl_11_rodata_11C0;
__declspec(section ".data") extern f32 lbl_11_rodata_11C4;
__declspec(section ".data") extern f32 lbl_11_rodata_11C8;
__declspec(section ".data") extern f32 lbl_11_rodata_11CC;
__declspec(section ".data") extern f32 lbl_11_rodata_11D0;
__declspec(section ".data") extern f32 lbl_11_rodata_11D4;
__declspec(section ".data") extern f32 lbl_11_rodata_11D8;
__declspec(section ".data") extern f32 lbl_11_rodata_11DC;
__declspec(section ".data") extern f32 lbl_11_rodata_11E0;
__declspec(section ".data") extern f32 lbl_11_rodata_11E4;
__declspec(section ".data") extern f32 lbl_11_rodata_11E8;
__declspec(section ".data") extern f32 lbl_11_rodata_11EC;
__declspec(section ".data") extern f32 lbl_11_rodata_11F0;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

s32 fn_11_24EC4(void *arg0, u32 arg1, s32 *arg2) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))

    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    f32 temp_f31_6;
    f32 temp_f31_7;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r29;
    s32 temp_r31;
    u16 temp_r3;
    u16 temp_r3_3;
    u32 temp_r31_2;
    u32 temp_r3_2;
    u8 temp_r0_3;
    u8 *temp_r30;
    f32 phi_f31;
    s32 phi_r0;
    f32 phi_f31_2;
    s32 phi_r0_2;
    s32 phi_r0_3;

    temp_r30 = M2C_FIELD(arg0, void **, 0x10);
    __typeof__(&lbl_11_rodata_11B0) __m2c_bw1;
    __typeof__(fn_80020510(temp_f1_5, lbl_11_rodata_11B0)) __m2c_bw2;
    __typeof__(fn_8015ECE4(temp_f1_6, temp_f2_3, temp_f3_2, M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw3;
    __typeof__(&lbl_11_rodata_11B0) __m2c_bw4;
    __typeof__(fn_80020510(temp_f1_10, lbl_11_rodata_11B0)) __m2c_bw5;
    __typeof__(fn_8015ECE4(temp_f1_12, temp_f2_7, temp_f3_4, M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw6;
    __typeof__(fn_8015ECE4(temp_f1_13, temp_f2_9, temp_f3_6, M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw7;
    __typeof__(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw8;
    if ((u32) (M2C_FIELD(temp_r30, s32 *, 0) + 0x10000) == 0xFFFF) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r30, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (arg1 == 0U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(arg0, s32 *, 8) = 1;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 1U) {
        temp_r0 = *arg2;
        if (temp_r0 == 1) {
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) * lbl_11_rodata_11AC);
            return 1;
        }
        if (temp_r0 == 2) {
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            M2C_FIELD(temp_r30, u16 *, 6) = (u16) (M2C_FIELD(temp_r30, u16 *, 6) | 2);
            return 1;
        }
        if (temp_r0 == 3) {
            temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x1C8);
            if (temp_f3 < lbl_11_rodata_11B4) {
                M2C_FIELD(temp_r30, f32 *, 0x1C8) = (f32) ((lbl_80385B00 * lbl_11_rodata_11B8) + temp_f3);
                if (M2C_FIELD(temp_r30, f32 *, 0x1C8) > lbl_11_rodata_11B4) {
                    M2C_FIELD(temp_r30, f32 *, 0x1C8) = (f32) lbl_11_rodata_11B4;
                }
            } else {
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x11C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(temp_r30, f32 *, 0x11C) == lbl_11_rodata_11B0) {
                    M2C_FIELD(arg0, s32 *, 8) = 2;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 2U) {
        temp_r0_2 = *arg2;
        if (temp_r0_2 == 3) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
            M2C_FIELD(temp_r30, s32 *, 0x124) = fn_80015AB8(3);
            temp_f1 = fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 5);
            phi_f31 = temp_f1;
            if (lbl_11_rodata_11B0 == temp_f1) {
                phi_f31 = lbl_11_rodata_11B4;
            }
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (((lbl_11_rodata_11BC * ((f32) fn_80015AB8(3) / lbl_11_rodata_11A8)) + lbl_11_rodata_11BC) / phi_f31);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFE);
            M2C_FIELD(arg0, s32 *, 8) = 3;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        if (temp_r0_2 == 2) {
            M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) lbl_11_rodata_11B0;
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 3U) {
        if ((s32) *arg2 == 3) {
            temp_f1_2 = (lbl_11_rodata_11C0 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 9)) / lbl_11_rodata_11C4;
            M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, s32 *, 0x124), (s32) (temp_f1_2 / lbl_80385AF8), temp_f1_2, lbl_11_rodata_11C4);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 8);
            M2C_FIELD(temp_r30, f32 *, 0x1A0) = fn_800317AC(0x1AE, (s32) &lbl_11_rodata_11C8, (s32) &lbl_11_rodata_11B0, M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(temp_r30, f32 *, 0x1A8) = fn_800317AC(0x1AE, (s32) &lbl_11_rodata_11C8, (s32) &lbl_11_rodata_11B0, M2C_ERROR(/* Read from unset register $r6 */));
            temp_f1_3 = M2C_FIELD(temp_r30, f32 *, 0x120);
            if (temp_f1_3 > lbl_11_rodata_11B0) {
                M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) (temp_f1_3 - lbl_80385B08);
            } else {
                temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                if (temp_f2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 4)) {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (temp_f2 == lbl_11_rodata_11B0) {
                        M2C_FIELD(arg0, s32 *, 8) = 5;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
            }
            if ((M2C_FIELD(temp_r30, u16 *, 0x12E) & 0x200) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC)) {
                M2C_FIELD(arg0, s32 *, 8) = 8;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                if (temp_f2_2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 3)) {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (temp_f2_2 == lbl_11_rodata_11B0) {
                        temp_f1_4 = (f32) fn_80015AB8(3);
                        temp_f31 = temp_f1_4 / lbl_11_rodata_11A8;
                        if ((temp_f31 < (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 1, temp_f1_4) / lbl_11_rodata_11D0)) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC) && (fn_11_41F98(temp_r30 + 0x80) == 1)) {
                            M2C_FIELD(arg0, s32 *, 8) = 8;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        }
                    }
                }
            }
            if ((s32) M2C_FIELD(temp_r30, s32 *, 0x94) == (s32) M2C_FIELD(temp_r30, s32 *, 0x124)) {
                M2C_FIELD(arg0, s32 *, 8) = 4;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            }
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 4U) {
        if ((s32) *arg2 == 3) {
            temp_f31_2 = lbl_80385AF8;
            arg_spF4 = lbl_11_rodata_11B0;
            arg_spF0 = lbl_11_rodata_11B0;
            __m2c_bw1 = (&lbl_11_rodata_11B0);
            arg_spF8 = (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 0xE, (*( f32 *)(void *)&__m2c_bw1)) / temp_f31_2) / temp_f31_2;
            fn_8015D214((s32) (temp_r30 + 0x40));
            fn_8015EAE8(&arg_spF0, &arg_spF0);
            arg_spF4 = lbl_11_rodata_11B0;
            M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1A0) + arg_spF0);
            temp_f1_5 = M2C_FIELD(temp_r30, f32 *, 0x1A8);
            M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) (temp_f1_5 + arg_spF8);
            arg_spF0 = M2C_FIELD(temp_r30, f32 *, 0x1A0);
            arg_spF4 = M2C_FIELD(temp_r30, f32 *, 0x1A4);
            arg_spF8 = M2C_FIELD(temp_r30, f32 *, 0x1A8);
            arg_spF4 = lbl_11_rodata_11B0;
            __m2c_bw2 = (fn_80020510(temp_f1_5, lbl_11_rodata_11B0));
            temp_f31_3 = (*( f32 *)(void *)&__m2c_bw2);
            if (temp_f31_3 > (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 5) / lbl_80385AF8)) {
                fn_8015E8DC(&arg_spF0, &arg_spF0, M2C_ERROR(/* Read from unset register $r5 */));
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = arg_spF0;
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = arg_spF8;
            }
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x11C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(temp_r30, f32 *, 0x11C) == lbl_11_rodata_11B0) {
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            }
            if (fn_11_3C948(M2C_FIELD(temp_r30, s32 *, 0x128), &arg_sp58, &arg_sp20, &arg_sp24) < 0) {
                phi_r0 = 1;
            } else {
                temp_f3_2 = M2C_FIELD(temp_r30, f32 *, 0x80);
                temp_f1_6 = M2C_FIELD(temp_r30, f32 *, 0x88) - arg_sp60;
                temp_f2_3 = temp_f3_2 - arg_sp58;
                arg_sp6C = temp_f1_6;
                arg_sp64 = temp_f2_3;
                arg_sp68 = lbl_11_rodata_11B0;
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                __m2c_bw3 = (fn_8015ECE4(temp_f1_6, temp_f2_3, temp_f3_2, M2C_ERROR(/* Read from unset register $f4 */)));
                if ((*( f32 *)(void *)&__m2c_bw3) == arg_sp20) {
                    phi_r0 = 1;
                } else {
                    fn_8015E904(&arg_sp64, &arg_sp64);
                    temp_f5 = arg_sp64 * arg_sp20;
                    temp_f4 = arg_sp68 * arg_sp20;
                    temp_f3_3 = arg_sp6C * arg_sp20;
                    temp_f2_4 = arg_sp58 + temp_f5;
                    arg_sp64 = temp_f5;
                    arg_sp68 = temp_f4;
                    arg_sp6C = temp_f3_3;
                    arg_sp58 = temp_f2_4;
                    arg_sp5C += temp_f4;
                    arg_sp60 += temp_f3_3;
                    M2C_FIELD(temp_r30, f32 *, 0x80) = temp_f2_4;
                    M2C_FIELD(temp_r30, f32 *, 0x88) = arg_sp60;
                    phi_r0 = 0;
                }
            }
            if (phi_r0 == 0) {
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A0);
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A8);
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            }
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFF7);
            temp_f1_7 = M2C_FIELD(temp_r30, f32 *, 0x120);
            if (temp_f1_7 > lbl_11_rodata_11B0) {
                M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) (temp_f1_7 - lbl_80385B08);
            } else {
                temp_f2_5 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                if (temp_f2_5 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 4)) {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (temp_f2_5 == lbl_11_rodata_11B0) {
                        M2C_FIELD(arg0, s32 *, 8) = 5;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
            }
            if ((M2C_FIELD(temp_r30, u16 *, 0x12E) & 0x200) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC)) {
                M2C_FIELD(arg0, s32 *, 8) = 8;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                temp_f2_6 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                if (temp_f2_6 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 3)) {
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (temp_f2_6 == lbl_11_rodata_11B0) {
                        temp_f1_8 = (f32) fn_80015AB8(3);
                        temp_f31_4 = temp_f1_8 / lbl_11_rodata_11A8;
                        if ((temp_f31_4 < (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 1, temp_f1_8) / lbl_11_rodata_11D0)) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC) && (fn_11_41F98(temp_r30 + 0x80) == 1)) {
                            M2C_FIELD(arg0, s32 *, 8) = 8;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        }
                    }
                }
            }
            temp_r3 = M2C_FIELD(temp_r30, u16 *, 0x12E);
            if ((temp_r3 & 0x400) || (temp_r3 & 0x80)) {
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A0);
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A8);
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            }
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 5U) {
        if ((s32) *arg2 == 3) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
            temp_r3_2 = fn_8001DB04(0U);
            if (temp_r3_2 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else {
                temp_r0_3 = M2C_FIELD(temp_r3_2, u8 *, 4);
                if ((temp_r0_3 != 5) && (temp_r0_3 != 7)) {
                    M2C_FIELD(arg0, s32 *, 8) = 2;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else {
                    fn_8015E8A8(&arg_spE0, temp_r3_2 + 0x80, temp_r30 + 0x80);
                    temp_r31 = fn_80015AB8(3) & 0x1FFF;
                    M2C_FIELD(temp_r30, s32 *, 0x124) = (s32) (u16) ((temp_r31 + fn_8015F1BC(arg_spE0, arg_spE8, M2C_ERROR(/* Read from unset register $f3 */))) - 0x1000);
                    temp_f1_9 = fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 5);
                    phi_f31_2 = temp_f1_9;
                    if (lbl_11_rodata_11B0 == temp_f1_9) {
                        phi_f31_2 = lbl_11_rodata_11B4;
                    }
                    M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (((lbl_11_rodata_11BC * ((f32) fn_80015AB8(3) / lbl_11_rodata_11A8)) + lbl_11_rodata_11BC) / phi_f31_2);
                }
            }
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFE);
            M2C_FIELD(arg0, s32 *, 8) = 6;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 6U) {
        if ((s32) *arg2 == 3) {
            M2C_FIELD(arg0, s32 *, 8) = 7;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 7U) {
        temp_r0_4 = *arg2;
        if (temp_r0_4 == 2) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            return 1;
        }
        if (temp_r0_4 == 3) {
            temp_f31_5 = lbl_80385AF8;
            arg_spD4 = lbl_11_rodata_11B0;
            arg_spD0 = lbl_11_rodata_11B0;
            __m2c_bw4 = (&lbl_11_rodata_11B0);
            arg_spD8 = (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 0xE, (*( f32 *)(void *)&__m2c_bw4)) / temp_f31_5) / temp_f31_5;
            fn_8015D214((s32) (temp_r30 + 0x40));
            fn_8015EAE8(&arg_spD0, &arg_spD0);
            arg_spD4 = lbl_11_rodata_11B0;
            M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1A0) + arg_spD0);
            temp_f1_10 = M2C_FIELD(temp_r30, f32 *, 0x1A8);
            M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) (temp_f1_10 + arg_spD8);
            arg_spD0 = M2C_FIELD(temp_r30, f32 *, 0x1A0);
            arg_spD4 = M2C_FIELD(temp_r30, f32 *, 0x1A4);
            arg_spD8 = M2C_FIELD(temp_r30, f32 *, 0x1A8);
            arg_spD4 = lbl_11_rodata_11B0;
            __m2c_bw5 = (fn_80020510(temp_f1_10, lbl_11_rodata_11B0));
            temp_f31_6 = (*( f32 *)(void *)&__m2c_bw5);
            if (temp_f31_6 > (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 5) / lbl_80385AF8)) {
                fn_8015E8DC(&arg_spD0, &arg_spD0, M2C_ERROR(/* Read from unset register $r5 */));
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = arg_spD0;
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = arg_spD8;
            }
            temp_f1_11 = (lbl_11_rodata_11C0 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 9)) / lbl_11_rodata_11C4;
            M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, s32 *, 0x124), (s32) (temp_f1_11 / lbl_80385AF8), temp_f1_11, lbl_11_rodata_11C4);
            if (fn_11_3C948(M2C_FIELD(temp_r30, s32 *, 0x128), &arg_sp40, &arg_sp18, &arg_sp1C) < 0) {
                phi_r0_2 = 1;
            } else {
                temp_f3_4 = M2C_FIELD(temp_r30, f32 *, 0x80);
                temp_f1_12 = M2C_FIELD(temp_r30, f32 *, 0x88) - arg_sp48;
                temp_f2_7 = temp_f3_4 - arg_sp40;
                arg_sp54 = temp_f1_12;
                arg_sp4C = temp_f2_7;
                arg_sp50 = lbl_11_rodata_11B0;
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                __m2c_bw6 = (fn_8015ECE4(temp_f1_12, temp_f2_7, temp_f3_4, M2C_ERROR(/* Read from unset register $f4 */)));
                if ((*( f32 *)(void *)&__m2c_bw6) == arg_sp18) {
                    phi_r0_2 = 1;
                } else {
                    fn_8015E904(&arg_sp4C, &arg_sp4C);
                    temp_f5_2 = arg_sp4C * arg_sp18;
                    temp_f4_2 = arg_sp50 * arg_sp18;
                    temp_f3_5 = arg_sp54 * arg_sp18;
                    temp_f2_8 = arg_sp40 + temp_f5_2;
                    arg_sp4C = temp_f5_2;
                    arg_sp50 = temp_f4_2;
                    arg_sp54 = temp_f3_5;
                    arg_sp40 = temp_f2_8;
                    arg_sp44 += temp_f4_2;
                    arg_sp48 += temp_f3_5;
                    M2C_FIELD(temp_r30, f32 *, 0x80) = temp_f2_8;
                    M2C_FIELD(temp_r30, f32 *, 0x88) = arg_sp48;
                    phi_r0_2 = 0;
                }
            }
            if (phi_r0_2 == 0) {
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A0);
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A8);
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) lbl_11_rodata_11D4;
            }
            temp_r3_3 = M2C_FIELD(temp_r30, u16 *, 0x12E);
            if ((temp_r3_3 & 0x400) || (temp_r3_3 & 0x80)) {
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A0);
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A8);
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) lbl_11_rodata_11D4;
            }
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFF7);
            if (fn_11_3C948(M2C_FIELD(temp_r30, s32 *, 0x128), &arg_sp28, &arg_sp10, &arg_sp14) < 0) {
                phi_r0_3 = 1;
            } else {
                temp_f3_6 = M2C_FIELD(temp_r30, f32 *, 0x80);
                temp_f1_13 = M2C_FIELD(temp_r30, f32 *, 0x88) - arg_sp30;
                temp_f2_9 = temp_f3_6 - arg_sp28;
                arg_sp3C = temp_f1_13;
                arg_sp34 = temp_f2_9;
                arg_sp38 = lbl_11_rodata_11B0;
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                __m2c_bw7 = (fn_8015ECE4(temp_f1_13, temp_f2_9, temp_f3_6, M2C_ERROR(/* Read from unset register $f4 */)));
                if ((*( f32 *)(void *)&__m2c_bw7) == arg_sp10) {
                    phi_r0_3 = 1;
                } else {
                    fn_8015E904(&arg_sp34, &arg_sp34);
                    temp_f5_3 = arg_sp34 * arg_sp10;
                    temp_f4_3 = arg_sp38 * arg_sp10;
                    temp_f3_7 = arg_sp3C * arg_sp10;
                    temp_f2_10 = arg_sp28 + temp_f5_3;
                    arg_sp34 = temp_f5_3;
                    arg_sp38 = temp_f4_3;
                    arg_sp3C = temp_f3_7;
                    arg_sp28 = temp_f2_10;
                    arg_sp2C += temp_f4_3;
                    arg_sp30 += temp_f3_7;
                    M2C_FIELD(temp_r30, f32 *, 0x80) = temp_f2_10;
                    M2C_FIELD(temp_r30, f32 *, 0x88) = arg_sp30;
                    phi_r0_3 = 0;
                }
            }
            if (phi_r0_3 == 0) {
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A0);
                M2C_FIELD(temp_r30, f32 *, 0x1A8) = (f32) -M2C_FIELD(temp_r30, f32 *, 0x1A8);
                M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            }
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x11C) - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(temp_r30, f32 *, 0x11C) == lbl_11_rodata_11B0) {
                if ((M2C_FIELD(temp_r30, u16 *, 0x12E) & 0x200) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC)) {
                    M2C_FIELD(arg0, s32 *, 8) = 8;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                } else {
                    temp_f2_11 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                    if ((temp_f2_11 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 3)) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((temp_f2_11 == lbl_11_rodata_11B0) != 0))) {
                        temp_f1_14 = (f32) fn_80015AB8(3);
                        temp_f31_7 = temp_f1_14 / lbl_11_rodata_11A8;
                        if ((temp_f31_7 < (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 1, temp_f1_14) / lbl_11_rodata_11D0)) && (M2C_FIELD(temp_r30, f32 *, 0x1DC) > lbl_11_rodata_11CC) && (fn_11_41F98(temp_r30 + 0x80) == 1)) {
                            M2C_FIELD(arg0, s32 *, 8) = 8;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        }
                    } else {
                        M2C_FIELD(arg0, s32 *, 8) = 5;
                        M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    }
                }
            }
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 8U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
            M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) lbl_11_rodata_11D4;
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFFD);
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B0;
            M2C_FIELD(arg0, s32 *, 8) = 9;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_157;
    }
    if (arg1 == 9U) {
        temp_r0_5 = *arg2;
        if (temp_r0_5 == 1) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFFD);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFEF);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFDF);
            M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11B4;
            return 1;
        }
        if (temp_r0_5 == 2) {
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFFD);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFEF);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFDF);
            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 0x2000);
            return 1;
        }
        if (temp_r0_5 == 3) {
            temp_r31_2 = fn_8001DB04(0U);
            M2C_FIELD(temp_r30, f32 *, 0x1A0) = fn_800317AC(0x1AE, (s32) &lbl_11_rodata_11C8, (s32) &lbl_11_rodata_11B0, M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(temp_r30, f32 *, 0x1A8) = fn_800317AC(0x1AE, (s32) &lbl_11_rodata_11C8, (s32) &lbl_11_rodata_11B0, M2C_ERROR(/* Read from unset register $r6 */));
            if (temp_r31_2 == 0) {
                M2C_FIELD(arg0, s32 *, 8) = 2;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
            } else if (M2C_FIELD(temp_r30, u16 *, 0x12E) & 2) {
                if (((s32) M2C_FIELD(temp_r30, s32 *, 0x94) != (s32) M2C_FIELD(temp_r30, s32 *, 0x124)) && (lbl_11_rodata_11D8 == M2C_FIELD(temp_r30, f32 *, 0x120))) {
                    temp_f1_15 = (lbl_11_rodata_11C0 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 9)) / lbl_11_rodata_11C4;
                    M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, s32 *, 0x124), (s32) (temp_f1_15 / lbl_80385AF8), temp_f1_15, lbl_11_rodata_11C4);
                    M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 8);
                } else {
                    temp_r29 = (s32) (((lbl_11_rodata_11C0 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 9)) / lbl_11_rodata_11C4) / lbl_80385AF8);
                    fn_8015E8A8(&arg_spC0, temp_r31_2 + 0x80, temp_r30 + 0x80);
                    M2C_FIELD(temp_r30, s32 *, 0x124) = (s32) fn_8015F1BC(arg_spC0, arg_spC8, M2C_ERROR(/* Read from unset register $f3 */));
                    M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, s32 *, 0x124), temp_r29 / 4);
                    M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x11C) - lbl_80385B08);
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(temp_r30, f32 *, 0x11C) == lbl_11_rodata_11B0) {
                        arg_sp90 = fn_8015F068(M2C_FIELD(temp_r30, s32 *, 0x94));
                        arg_sp98 = fn_8015EFD0(M2C_FIELD(temp_r30, s32 *, 0x94));
                        arg_spB0 = M2C_FIELD(temp_r31_2, f32 *, 0x80);
                        temp_f1_16 = M2C_FIELD(temp_r31_2, f32 *, 0x84);
                        arg_spB4 = temp_f1_16;
                        arg_spB8 = M2C_FIELD(temp_r31_2, f32 *, 0x88);
                        arg_spB4 = temp_f1_16 - lbl_11_rodata_11DC;
                        fn_8015E8A8(&arg_spA0, &arg_spB0, temp_r30 + 0x80);
                        __m2c_bw8 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                        temp_f1_17 = (*( f32 *)(void *)&__m2c_bw8);
                        if (lbl_11_rodata_11B0 != temp_f1_17) {
                            arg_sp94 = arg_spA4 / temp_f1_17;
                        } else {
                            arg_sp94 = lbl_11_rodata_11B0;
                        }
                        arg_sp90 += lbl_11_rodata_11E0 * (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) - lbl_11_rodata_11AC);
                        arg_sp94 += lbl_11_rodata_11E0 * (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) - lbl_11_rodata_11AC);
                        arg_sp98 += lbl_11_rodata_11E0 * (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) - lbl_11_rodata_11AC);
                        arg_spB0 = M2C_FIELD(temp_r30, f32 *, 0x80);
                        temp_f1_18 = M2C_FIELD(temp_r30, f32 *, 0x84);
                        arg_spB4 = temp_f1_18;
                        arg_spB8 = M2C_FIELD(temp_r30, f32 *, 0x88);
                        arg_spB4 = temp_f1_18 + lbl_11_rodata_11E4;
                        fn_8015E8DC(&arg_spA0, &arg_sp90, M2C_FIELD(fn_8001F194(0x59U, (u32) &lbl_11_rodata_11E0), s16 *, 0x1E) ^ 0x80000000);
                        fn_8015E874(&arg_spB0, &arg_spB0, &arg_spA0);
                        fn_11_42154(temp_r30, &arg_spB0, &arg_sp90, 0x59);
                        arg_sp80 = M2C_FIELD(&lbl_11_rodata_119C, s32 *, 0);
                        arg_sp84 = M2C_FIELD(&lbl_11_rodata_119C, s32 *, 4);
                        arg_sp88 = M2C_FIELD(&lbl_11_rodata_119C, s32 *, 8);
                        fn_800CF3D0((u32) temp_r30, 0x59U, (u32) (temp_r30 + 0x40), (u32) &arg_sp80, 1U, lbl_11_rodata_11B4);
                        M2C_FIELD(temp_r30, f32 *, 0x1CC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x1CC) + lbl_11_rodata_11E8);
                        M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) ^ 0x10);
                        M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 0x20);
                        M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x120) - lbl_11_rodata_11B4);
                        M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11EC;
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(temp_r30, f32 *, 0x120) == lbl_11_rodata_11B0) {
                            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFFD);
                            M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0xFFFFFFDF);
                        }
                    }
                    if (M2C_FIELD(temp_r30, u16 *, 0x12E) & 0x20) {
                        M2C_FIELD(temp_r30, f32 *, 0x80) = (f32) ((lbl_11_rodata_11C8 * (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) - lbl_11_rodata_11AC)) + M2C_FIELD(temp_r30, f32 *, 0x80));
                        M2C_FIELD(temp_r30, f32 *, 0x84) = (f32) ((lbl_11_rodata_11C8 * ((f32) fn_80015AB8(3) / lbl_11_rodata_11A8)) + M2C_FIELD(temp_r30, f32 *, 0x84));
                        M2C_FIELD(temp_r30, f32 *, 0x88) = (f32) ((lbl_11_rodata_11C8 * (((f32) fn_80015AB8(3) / lbl_11_rodata_11A8) - lbl_11_rodata_11AC)) + M2C_FIELD(temp_r30, f32 *, 0x88));
                    }
                }
            } else {
                M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x11C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(temp_r30, f32 *, 0x11C) == lbl_11_rodata_11B0) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(temp_r30, f32 *, 0x120) == lbl_11_rodata_11B0) {
                        temp_f2_12 = M2C_FIELD(temp_r30, f32 *, 0x1BC);
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if ((temp_f2_12 == fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x128), 4)) || (temp_f2_12 < lbl_11_rodata_11B0)) {
                            M2C_FIELD(arg0, s32 *, 8) = 2;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        } else {
                            M2C_FIELD(arg0, s32 *, 8) = 5;
                            M2C_FIELD(arg0, s8 *, 0xC) = 1;
                        }
                    } else {
                        M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 1);
                        M2C_FIELD(temp_r30, f32 *, 0x11C) = (f32) lbl_11_rodata_11F0;
                        M2C_FIELD(temp_r30, f32 *, 0x120) = (f32) lbl_11_rodata_11D8;
                        M2C_FIELD(temp_r30, u16 *, 0x12E) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x12E) | 2);
                        fn_8015E8A8(&arg_sp70, temp_r31_2 + 0x80, temp_r30 + 0x80);
                        M2C_FIELD(temp_r30, s32 *, 0x124) = (s32) fn_8015F1BC(arg_sp70, arg_sp78, M2C_ERROR(/* Read from unset register $f3 */));
                    }
                }
            }
            return 1;
        }
block_157:
        return 0;
    }
    return 0;
}