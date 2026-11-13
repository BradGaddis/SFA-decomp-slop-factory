#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern u64 memset();              /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_12A0;
__declspec(section ".data") extern f32 lbl_11_rodata_12A4;
__declspec(section ".data") extern f32 lbl_11_rodata_12A8;
__declspec(section ".data") extern f32 lbl_11_rodata_12AC;
__declspec(section ".data") extern f32 lbl_11_rodata_12B0;
__declspec(section ".data") extern f32 lbl_11_rodata_12B4;
__declspec(section ".data") extern f32 lbl_11_rodata_12B8;
__declspec(section ".data") extern f32 lbl_11_rodata_12BC;
__declspec(section ".data") extern f32 lbl_11_rodata_12C0;
__declspec(section ".data") extern f32 lbl_11_rodata_12C4;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

s32 fn_11_29D40(void *arg0, u32 arg1, s32 *arg2, u32 arg4, u32 arg5, u32 arg6) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(s32 *)(sp_frame - 0x20))
#define arg_sp14 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(s32 *)(sp_frame - 0x18))
#define arg_sp1C (*(s32 *)(sp_frame - 0x14))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp70 (*(f32 *)(sp_frame + 0x40))
#define arg_sp74 (*(f32 *)(sp_frame + 0x44))
#define arg_sp78 (*(f32 *)(sp_frame + 0x48))
#define arg_sp80 (*(f32 *)(sp_frame + 0x50))
#define arg_sp84 (*(f32 *)(sp_frame + 0x54))
#define arg_sp88 (*(f32 *)(sp_frame + 0x58))
#define arg_sp8C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x60))
#define arg_sp94 (*(f32 *)(sp_frame + 0x64))
#define arg_spA0 (*(void* *)(sp_frame + 0x70))
#define arg_spA4 (*(f32 *)(sp_frame + 0x74))
#define arg_spA8 (*(f32 *)(sp_frame + 0x78))
#define arg_spAC (*(f32 *)(sp_frame + 0x7C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x80))
#define arg_spC0 (*(u8 *)(sp_frame + 0x90))
#define arg_spC4 (*(s32 *)(sp_frame + 0x94))
#define arg_spC8 (*(u16 *)(sp_frame + 0x98))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r24;
    s32 temp_r27;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret;
    u8 *temp_r28;
    u8 *phi_r30;
    u8 *phi_r29;
    s32 phi_r27;
    s32 phi_r24;
    u8 *phi_r25;
    u8 *phi_r29_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    temp_r28 = M2C_FIELD(arg0, void **, 0x10);
    if ((u32) (M2C_FIELD(temp_r28, s32 *, 0) + 0x10000) == 0xFFFF) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r28, s16 *, 0xDE) <= 0) {
        return 0;
    }
    if (arg1 == 0U) {
        if ((s32) *arg2 == 1) {
            M2C_FIELD(arg0, s32 *, 8) = 1;
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            return 1;
        }
        goto block_53;
    }
    if (arg1 == 1U) {
        temp_r0 = *arg2;
        if (temp_r0 == 1) {
            M2C_FIELD(temp_r28, f32 *, 0x11C) = (f32) (((f32) fn_80015AB8(3) / lbl_11_rodata_12A0) * lbl_11_rodata_12A4);
            return 1;
        }
        if (temp_r0 == 2) {
            M2C_FIELD(temp_r28, f32 *, 0x11C) = (f32) lbl_11_rodata_12A8;
            M2C_FIELD(temp_r28, u16 *, 6) = (u16) (M2C_FIELD(temp_r28, u16 *, 6) | 2);
            fn_800D335C((u32) &arg_sp20, (u32) &lbl_80386170, (u32) temp_r28, 0xB8U, 0U, 0U, 0U, 1U, lbl_11_rodata_12AC);
            arg_sp18 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            arg_sp1C = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D2EF8(&arg_sp18, (s32) (temp_r28 + 0x40));
            arg_sp10 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            arg_sp14 = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D1680(&arg_sp10, -1, (s32) &lbl_11_rodata_12B0);
            fn_800911D4(0x26U, (u32) (temp_r28 + 0x80), 0U, (u32) temp_r28, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_12B4, lbl_11_rodata_12A8);
            return 1;
        }
        if (temp_r0 == 3) {
            temp_f3 = M2C_FIELD(temp_r28, f32 *, 0x1B8);
            if (temp_f3 < lbl_11_rodata_12B4) {
                M2C_FIELD(temp_r28, f32 *, 0x1B8) = (f32) ((lbl_80385B00 * lbl_11_rodata_12B8) + temp_f3);
                if (M2C_FIELD(temp_r28, f32 *, 0x1B8) > lbl_11_rodata_12B4) {
                    M2C_FIELD(temp_r28, f32 *, 0x1B8) = (f32) lbl_11_rodata_12B4;
                }
            } else {
                M2C_FIELD(temp_r28, f32 *, 0x11C) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x11C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(temp_r28, f32 *, 0x11C) == lbl_11_rodata_12A8) {
                    M2C_FIELD(arg0, s32 *, 8) = 2;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
        goto block_53;
    }
    if (arg1 == 2U) {
        temp_r0_2 = *arg2;
        if (temp_r0_2 == 1) {
            M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) lbl_11_rodata_12A8;
            return 1;
        }
        if (temp_r0_2 == 3) {
            M2C_FIELD(temp_r28, s32 *, 0x274) = 0;
            temp_f30 = lbl_11_rodata_12A8;
            temp_f31 = lbl_11_rodata_12AC;
            temp_f28 = lbl_11_rodata_12BC;
            temp_f29 = lbl_11_rodata_12B4;
            phi_r30 = temp_r28;
            phi_r29 = temp_r28;
            phi_r27 = 0;
            do {
                fn_8015D1C4();
                temp_ret = fn_8015D484(M2C_FIELD(phi_r30, u32 *, 0x244), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8015D2A4(M2C_FIELD(phi_r30, u32 *, 0x234), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                M2C_FIELD(phi_r30, u32 *, 0x234) = (u32) (M2C_FIELD(phi_r30, u32 *, 0x234) + ((s32) (lbl_80385AFC << 8) / 256));
                temp_r5 = M2C_FIELD(phi_r30, u32 *, 0x244);
                M2C_FIELD(phi_r30, u32 *, 0x244) = (u32) (temp_r5 + ((s32) (lbl_80385AFC * 0x55) / 256));
                arg_sp70 = temp_f30;
                arg_sp74 = temp_f30;
                arg_sp78 = temp_f31;
                fn_8015EA1C(phi_r29 + 0x1D4, &arg_sp70, (s32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                arg_sp70 = temp_f30;
                arg_sp74 = temp_f30;
                arg_sp78 = M2C_FIELD(phi_r30, f32 *, 0x254);
                fn_8015EA1C(&arg_sp60, &arg_sp70, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                fn_8015E8A8(&arg_sp70, &arg_sp60, phi_r29 + 0x1E0);
                temp_f3_2 = M2C_FIELD(temp_r28, f32 *, 0x1C4);
                temp_f2 = arg_sp70 * temp_f3_2;
                arg_sp70 = temp_f2;
                arg_sp74 *= temp_f3_2;
                arg_sp78 *= temp_f3_2;
                M2C_FIELD(phi_r29, f32 *, 0x1E0) = (f32) (M2C_FIELD(phi_r29, f32 *, 0x1E0) + temp_f2);
                M2C_FIELD(phi_r29, f32 *, 0x1E4) = (f32) (M2C_FIELD(phi_r29, f32 *, 0x1E4) + arg_sp74);
                M2C_FIELD(phi_r29, f32 *, 0x1E8) = (f32) (M2C_FIELD(phi_r29, f32 *, 0x1E8) + arg_sp78);
                M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) ((lbl_80385B08 * temp_f28) + M2C_FIELD(temp_r28, f32 *, 0x1C4));
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(temp_r28, f32 *, 0x1C4) == temp_f29) {
                    M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) lbl_11_rodata_12B4;
                }
                temp_r27 = phi_r27 + 1;
                phi_r30 += 4;
                phi_r29 += 0x18;
                phi_r27 = temp_r27;
            } while (temp_r27 < 4);
            temp_r3 = fn_8001DB04(0U);
            if (temp_r3 != 0) {
                fn_8015E8A8(&arg_sp50, temp_r3 + 0x80, temp_r28 + 0x80);
                __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f30_2 = (*( f32 *)(void *)&__m2c_bw1);
                if (temp_f30_2 < fn_11_38D38(M2C_FIELD(temp_r28, s32 *, 0x128), 3)) {
                    M2C_FIELD(arg0, s32 *, 8) = 3;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                    M2C_FIELD(temp_r28, f32 *, 0x264) = (f32) lbl_11_rodata_12A8;
                }
            }
            return 1;
        }
        goto block_53;
    }
    if (arg1 == 3U) {
        temp_r0_3 = *arg2;
        if (temp_r0_3 == 1) {
            M2C_FIELD(temp_r28, f32 *, 0x1BC) = (f32) lbl_11_rodata_12C0;
            M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) lbl_11_rodata_12A8;
            M2C_FIELD(temp_r28, u32 *, 0x1CC) = -1U;
            M2C_FIELD(temp_r28, u32 *, 0x1CC) = fn_800911D4(0x27U, (u32) (temp_r28 + 0x80), 0U, (u32) temp_r28, arg4, arg5, arg6, lbl_11_rodata_12B4, lbl_11_rodata_12A8);
            return 1;
        }
        if (temp_r0_3 == 2) {
            M2C_FIELD(temp_r28, u32 *, 0x1CC) = fn_80091020(M2C_FIELD(temp_r28, u32 *, 0x1CC), lbl_11_rodata_12A8);
            return 1;
        }
        if (temp_r0_3 == 3) {
            temp_r3_2 = fn_8001DB04(0U);
            if (temp_r3_2 != 0) {
                fn_8015E8A8(&arg_sp40, temp_r3_2 + 0x80, temp_r28 + 0x80);
  __m2c_bw2 = (fn_80020510(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */)));
   temp_f31_2 = (*( f32 *)(void *)&__m2c_bw2);
                temp_f4 = arg_sp40 * lbl_11_rodata_12AC;
                temp_f3_3 = arg_sp44 * lbl_11_rodata_12AC;
                temp_f2_2 = arg_sp48 * lbl_11_rodata_12AC;
                arg_sp40 = temp_f4;
                arg_sp44 = temp_f3_3;
                arg_sp48 = temp_f2_2;
                arg_sp40 = temp_f4 + M2C_FIELD(temp_r28, f32 *, 0x80);
                arg_sp44 = temp_f3_3 + M2C_FIELD(temp_r28, f32 *, 0x84);
                arg_sp48 = temp_f2_2 + M2C_FIELD(temp_r28, f32 *, 0x88);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if ((M2C_FIELD(temp_r28, f32 *, 0x1BC) == lbl_11_rodata_12A8) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((temp_f31_2 == M2C_FIELD(temp_r28, f32 *, 0x254)) != 0))) {
                    temp_r4 = (u32) memset(&arg_spA0, 0, 0x2C);
                    arg_spC8 = 0x56;
                    /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3_3 = fn_8001F194(0x56U, temp_r4);
                    arg_spC0 = 1;
                    arg_spA0 = temp_r28;
                    arg_spC4 = 0x670;
                    arg_spA4 = M2C_FIELD(temp_r3_2, f32 *, 0x80);
                    arg_spA8 = M2C_FIELD(temp_r3_2, f32 *, 0x84);
                    arg_spAC = M2C_FIELD(temp_r3_2, f32 *, 0x88);
                    arg_spC8 = 4;
                    temp_f1 = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
                    arg_spB0 = temp_f1 / lbl_11_rodata_12C4;
                    fn_80025494((u32) &arg_spA0, temp_f1);
                    M2C_FIELD(temp_r28, f32 *, 0x1BC) = (f32) lbl_11_rodata_12B4;
                } else {
                    M2C_FIELD(temp_r28, f32 *, 0x1BC) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1BC) - lbl_80385B08);
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(temp_r28, f32 *, 0x1BC) == lbl_11_rodata_12A8) {
                        M2C_FIELD(temp_r28, f32 *, 0x1BC) = (f32) lbl_11_rodata_12A8;
                    }
                }
                M2C_FIELD(temp_r28, s32 *, 0x274) = 1;
                temp_f30_3 = lbl_11_rodata_12B4;
                phi_r24 = 0;
                phi_r25 = temp_r28;
                phi_r29_2 = temp_r28;
                do {
                    fn_8015D214((s32) (temp_r28 + 0x40));
                    fn_8015DE64(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_8015EA1C(&arg_sp80, &arg_sp40, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                    fn_8015D214((s32) (temp_r28 + 0x40));
                    fn_8015DE64(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_8015EA1C(&arg_sp8C, temp_r3_2 + 0x80, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                    if (M2C_FIELD(temp_r28, u16 *, 0x12E) & (1 << phi_r24)) {
                        fn_8015E8A8(&arg_sp30, &arg_sp8C, &arg_sp80);
                        fn_8015E904(&arg_sp30, &arg_sp30);
                        temp_f3_4 = M2C_FIELD(phi_r25, f32 *, 0x254);
                        temp_f2_3 = arg_sp30 * temp_f3_4;
                        temp_f1_2 = arg_sp34 * temp_f3_4;
                        temp_f0 = arg_sp38 * temp_f3_4;
                        arg_sp30 = temp_f2_3;
                        arg_sp34 = temp_f1_2;
                        arg_sp38 = temp_f0;
                        arg_sp8C = temp_f2_3;
                        arg_sp90 = temp_f1_2;
                        arg_sp94 = temp_f0;
                    }
                    fn_8015E8A8(&arg_sp30, &arg_sp8C, phi_r29_2 + 0x1E0);
                    temp_f3_5 = M2C_FIELD(temp_r28, f32 *, 0x1C4);
                    temp_f2_4 = arg_sp30 * temp_f3_5;
                    arg_sp30 = temp_f2_4;
                    arg_sp34 *= temp_f3_5;
                    arg_sp38 *= temp_f3_5;
                    M2C_FIELD(phi_r29_2, f32 *, 0x1E0) = (f32) (M2C_FIELD(phi_r29_2, f32 *, 0x1E0) + temp_f2_4);
                    M2C_FIELD(phi_r29_2, f32 *, 0x1E4) = (f32) (M2C_FIELD(phi_r29_2, f32 *, 0x1E4) + arg_sp34);
                    M2C_FIELD(phi_r29_2, f32 *, 0x1E8) = (f32) (M2C_FIELD(phi_r29_2, f32 *, 0x1E8) + arg_sp38);
                    M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) (M2C_FIELD(temp_r28, f32 *, 0x1C4) + lbl_80385B08);
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (M2C_FIELD(temp_r28, f32 *, 0x1C4) == temp_f30_3) {
                        M2C_FIELD(temp_r28, f32 *, 0x1C4) = (f32) lbl_11_rodata_12B4;
                    }
                    temp_r24 = phi_r24 + 1;
                    M2C_FIELD(phi_r29_2, f32 *, 0x1D4) = arg_sp80;
                    M2C_FIELD(phi_r29_2, f32 *, 0x1D8) = arg_sp84;
                    M2C_FIELD(phi_r29_2, f32 *, 0x1DC) = arg_sp88;
                    phi_r24 = temp_r24;
                    phi_r25 += 4;
                    phi_r29_2 += 0x18;
                } while (temp_r24 < 4);
                if (temp_f31_2 > fn_11_38D38(M2C_FIELD(temp_r28, s32 *, 0x128), 3)) {
                    M2C_FIELD(arg0, s32 *, 8) = 2;
                    M2C_FIELD(arg0, s8 *, 0xC) = 1;
                }
            }
            return 1;
        }
block_53:
        return 0;
    }
    return 0;
}
