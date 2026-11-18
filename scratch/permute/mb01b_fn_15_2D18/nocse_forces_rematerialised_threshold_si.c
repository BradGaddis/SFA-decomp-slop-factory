#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_15_data_44;
__declspec(section ".data") extern M2C_UNK lbl_15_data_80;
__declspec(section ".data") extern const f32 lbl_15_rodata_108;
__declspec(section ".data") extern f32 lbl_15_rodata_120;
__declspec(section ".data") extern f32 lbl_15_rodata_128;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern const f32 lbl_15_rodata_174;
__declspec(section ".data") extern f64 lbl_15_rodata_190;
__declspec(section ".data") extern f64 lbl_15_rodata_198;
__declspec(section ".data") extern f32 lbl_15_rodata_1A0;
__declspec(section ".data") extern f32 lbl_15_rodata_1A4;
__declspec(section ".data") extern f32 lbl_15_rodata_1AC;
__declspec(section ".data") extern f32 lbl_15_rodata_1B0;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern M2C_UNK lbl_15_rodata_E0;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F8;
extern M2C_UNK lbl_80230734;
extern f32 lbl_80385AA8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

extern f32 fn_8003C180();
void fn_15_2D18(u8 *arg0) {
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r0_2;
    s16 temp_r0_3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_9;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r0;
    u32 temp_r0_9;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_ret;
    u8 temp_r0_8;
    void *temp_r31;
    void *temp_r6_2;
    void *temp_r6;

    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x16C) != 0) {
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_15_rodata_EC;
        M2C_FIELD(arg0, u8 *, 0x16C) = 0U;
    }
    fn_8001FDE0(arg0);
    temp_r0 = M2C_FIELD(temp_r31, s32 *, 0xC4);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x104);
    if (temp_r3 != temp_r0) {
        M2C_FIELD(arg0, s32 *, 0x104) = (s32) (temp_r0 & 0x7FFF);
        fn_8005E394(arg0 + 0x138, (s32) M2C_FIELD(((u8 *)&lbl_15_data_44 + (M2C_FIELD(arg0, s32 *, 0x104) * 6)), s16 *, 2), (s32) &lbl_15_data_44);
        fn_80094B80((u32) (arg0 + 0x108), (u32) *((u8 *)&lbl_15_data_44 + (M2C_FIELD(arg0, s32 *, 0x104) * 6)), (u32) &lbl_15_data_44, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_15_rodata_108);
        M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0x104);
        temp_r3_2 = *((u8 *)&lbl_15_data_80 + (M2C_FIELD(arg0, s32 *, 0x104) * 2));
        if ((temp_r3_2 >= 0) != 0) {
            fn_800911D4((u32) temp_r3_2, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_15_rodata_EC, lbl_15_rodata_C0);
        }
    } else if ((s8) M2C_FIELD(arg0, u8 *, 0x128) != 0) {
        M2C_FIELD(arg0, s32 *, 0x104) = (s32) M2C_FIELD(((u8 *)&lbl_15_data_44 + (temp_r3 * 6)), s16 *, 4);
        fn_8005E430(arg0 + 0x138, (s32) M2C_FIELD(((u8 *)&lbl_15_data_44 + (M2C_FIELD(arg0, s32 *, 0x104) * 6)), s16 *, 2));
        fn_80094D18((u32) (arg0 + 0x108), (u32) *((u8 *)&lbl_15_data_44 + (M2C_FIELD(arg0, s32 *, 0x104) * 6)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        M2C_FIELD(temp_r31, s32 *, 0xC4) = (s32) M2C_FIELD(arg0, s32 *, 0x104);
        temp_r3_3 = *((u8 *)&lbl_15_data_80 + (M2C_FIELD(arg0, s32 *, 0x104) * 2));
        if (temp_r3_3 >= 0) {
            fn_800911D4((u32) temp_r3_3, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_15_rodata_EC, lbl_15_rodata_C0);
        }
    }
    temp_f1 = M2C_BITWISE(f32, fn_8005E0F0((u32) (arg0 + 0x138), lbl_80385B00));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x14C);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    fn_800940CC(M2C_FIELD(arg0, u32 *, 0x134), (u32) (arg0 + 0x108), (u32) (&lbl_80230734 + 0x128), temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    fn_80094654(M2C_FIELD(arg0, f32 *, 0x12C), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x127) == 0) {
        temp_r29 = (s32) (lbl_80385AFC << 7) >> 8;
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0x12A) != 0) {
  temp_f3 = M2C_FIELD(arg0, f32 *, 0x70);
   temp_f31 = temp_f3 - M2C_FIELD(temp_r31, f32 *, 0xD0);
  temp_f30 = M2C_FIELD(arg0, f32 *, 0x74) - M2C_FIELD(temp_r31, f32 *, 0xD4);
             temp_f29 = M2C_FIELD(arg0, f32 *, 0x78) - M2C_FIELD(temp_r31, f32 *, 0xD8);
  temp_r3_4 = fn_8015F1BC(-temp_f31, temp_f29, temp_f3);
   temp_r0_2 = ((s32) (((u32) temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1) - M2C_FIELD(arg0, s32 *, 0x94);
            if (fn_801F6038((s32) temp_r0_2, (s32) temp_r3_4) > temp_r29) {
                if (!(temp_r0_2 <= 0)) {
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + temp_r29);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - temp_r29);
                }
            }
            var_f2 = (temp_f31 * temp_f31) + (temp_f29 * temp_f29);
            if (var_f2 > lbl_15_rodata_C0) {
                temp_f1_2 = __frsqrte(var_f2);
                temp_f1_3 = lbl_15_rodata_190 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_15_rodata_198);
                temp_f1_4 = lbl_15_rodata_190 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_15_rodata_198);
                var_f2 = (f32) ((f64) var_f2 * (lbl_15_rodata_190 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_15_rodata_198)));
            } else if (var_f2 < lbl_15_rodata_C0) {
                var_f2 = lbl_80385AA8;
            } else {
                sp8 = var_f2;
                temp_r3_5 = M2C_BITWISE(s32, sp8) & 0x7F800000;
                switch (temp_r3_5) {                /* switch 1; irregular */
                case 0x7F800000:                    /* switch 1 */
                    if (( *(s32 *) &sp8) & 0x7FFFFF) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 2;
                    }
                    break;
                case 0x0:                           /* switch 1 */
                    if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                        var_r0 = 5;
                    } else {
                        var_r0 = 3;
                    }
                    break;
                default:                            /* switch 1 */
                    var_r0 = 4;
                    break;
                }
                if (var_r0 == 1) {
                    var_f2 = lbl_80385AA8;
                }
            }
            /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8015F1BC(temp_f30, var_f2, M2C_ERROR(/* Read from unset register $f3 */));
            temp_r0_3 = temp_ret - (s16) M2C_FIELD(arg0, s32 *, 0x90);
            if (fn_801F6038((s32) temp_r0_3, (s32) (u32) (u64) temp_ret) > temp_r29) {
                if (temp_r0_3 > 0) {
                    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + temp_r29);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - temp_r29);
                }
            }
        } else {
            temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x90);
            keep the source, add -opt nocse so temp_r29 is reloaded per chain {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0_4 - temp_r29);
            }
            temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x90);
            temp_r3_6 = -temp_r29;
            if (temp_r0_5 <= temp_r3_6) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0_5 + temp_r29);
            }
            temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x94);
            if (temp_r0_6 >= temp_r29) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (temp_r0_6 - temp_r29);
            }
            temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x94);
            if (temp_r0_7 <= temp_r3_6) {
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (temp_r0_7 + temp_r29);
            }
        }
    } else {
        M2C_FIELD(temp_r31, u8 *, 0x12A) = 0U;
        temp_r0_8 = M2C_FIELD(arg0, u8 *, 0x16D);
        switch (temp_r0_8) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(arg0, s32 *, 0x18C) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
            M2C_FIELD(arg0, s32 *, 0x190) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
            break;
        case 1:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) (M2C_FIELD(arg0, f32 *, 0x168) + (lbl_80385B08 / lbl_15_rodata_128));
            M2C_FIELD(arg0, s32 *, 0x90) = fn_8003BF68((u32) M2C_FIELD(arg0, s32 *, 0x18C), 0U, 1U, M2C_FIELD(arg0, f32 *, 0x168));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) fn_8003C180(1, (s32) &lbl_15_rodata_C0, (s32) &lbl_15_rodata_E0, M2C_FIELD(arg0, s32 *, 0x190));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x168) == lbl_15_rodata_EC) {
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, s8 *, 0x16F) = 1;
                M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
            }
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) (M2C_FIELD(arg0, f32 *, 0x168) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x168) == lbl_15_rodata_F8) {
                M2C_FIELD(arg0, u8 *, 0x16E) = 0U;
                M2C_FIELD(arg0, u8 *, 0x170) = 1U;
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
            }
            break;
        case 3:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) (M2C_FIELD(arg0, f32 *, 0x168) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x168) == lbl_15_rodata_174) {
                temp_f3_2 = M2C_FIELD(temp_r31, f32 *, 0xD4);
                temp_f2 = M2C_FIELD(temp_r31, f32 *, 0xD0);
                if (((temp_f2 * temp_f2) + (temp_f3_2 * temp_f3_2)) < lbl_15_rodata_120) {
                    M2C_FIELD(arg0, s16 *, 0x174) = fn_8003C9A4(0, 0xFFFF);
                } else {
                    M2C_FIELD(arg0, s16 *, 0x174) = fn_8015F1BC(-temp_f3_2, temp_f2, temp_f3_2);
                }
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
            }
            break;
        case 4:                                     /* switch 2 */
            *((s32 *) &var_f1) = lbl_15_rodata_EC;
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(arg0, f32 *, 0x178) + (lbl_80385B08 / lbl_15_rodata_1A0));
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x178);
            if (temp_f0 > var_f1) {

            } else {
                *((s32 *) &var_f1) = temp_f0;
            }
            M2C_FIELD(arg0, f32 *, 0x178) = var_f1;
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) (u32) M2C_BITWISE(u64, fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x174))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) (u32) M2C_BITWISE(u64, fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x174))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x178) == lbl_15_rodata_EC) {
                M2C_FIELD(arg0, s16 *, 0x172) = (s16) (M2C_FIELD(arg0, s16 *, 0x174) + 0x2000);
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, u8 *, 0x170) = 0U;
                M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
                temp_r6 = arg0 + ((M2C_FIELD(arg0, s32 *, 0x194) * 0xB0) + 0x1A4);
                temp_r5 = M2C_FIELD(temp_r6, s32 *, 0);
                sp14 = temp_r5;
                sp18 = M2C_FIELD(temp_r6, s32 *, 4);
                fn_800D32DC(&sp14, 0, temp_r5, (s32) temp_r6);
                temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x194) + 1;
                temp_r4 = temp_r3_7 >> 0x1FU;
                M2C_FIELD(arg0, s32 *, 0x194) = (s32) (((temp_r3_7 & 1) ^ temp_r4) - temp_r4);
                M2C_FIELD(temp_r31, s8 *, 0x147) = 1;
            }
            break;
        case 5:                                     /* switch 2 */
            var_f1_2 = lbl_15_rodata_EC;
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(arg0, f32 *, 0x178) + (lbl_80385B08 / lbl_15_rodata_130));
            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x178);
            if (var_f1_2 < temp_f0_2) {

            } else {
                var_f1_2 = temp_f0_2;
            }
            M2C_FIELD(arg0, f32 *, 0x178) = var_f1_2;
            temp_f31_2 = fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x172));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) (u32) M2C_BITWISE(u64, fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x174))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            temp_f31_3 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x172));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) (u32) M2C_BITWISE(u64, fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x174))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x178) == lbl_15_rodata_EC) {
                M2C_FIELD(arg0, s16 *, 0x174) = (s16) (M2C_FIELD(arg0, s16 *, 0x172) + fn_8003C9A4(0, 0x2000) + 0x7000);
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, u8 *, 0x170) = 1U;
                M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
            }
            break;
        case 6:                                     /* switch 2 */
            var_f1_3 = lbl_15_rodata_EC;
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(arg0, f32 *, 0x178) + (lbl_80385B08 / lbl_15_rodata_1AC));
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x178);
            if (temp_f0_3 > var_f1_3) {

            } else {
                var_f1_3 = temp_f0_3;
            }
            M2C_FIELD(arg0, f32 *, 0x178) = var_f1_3;
            temp_f31_4 = fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x174));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(0, (s32) (u32) M2C_BITWISE(u64, fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x172))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            temp_f31_5 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x174));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(0, (s32) (u32) M2C_BITWISE(u64, fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x172))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x178) == lbl_15_rodata_EC) {
                M2C_FIELD(arg0, s16 *, 0x172) = (s16) (M2C_FIELD(arg0, s16 *, 0x174) + 0x2000);
                M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(arg0, u8 *, 0x170) = 0U;
                M2C_FIELD(arg0, u8 *, 0x16E) = (u8) (M2C_FIELD(arg0, u8 *, 0x16E) + 1);
                temp_r6_2 = arg0 + ((M2C_FIELD(arg0, s32 *, 0x194) * 0xB0) + 0x1A4);
                temp_r5_2 = M2C_FIELD(temp_r6_2, s32 *, 0);
                spC = temp_r5_2;
                sp10 = M2C_FIELD(temp_r6_2, s32 *, 4);
                fn_800D32DC(&spC, 0, temp_r5_2, (s32) temp_r6_2);
                temp_r0_9 = M2C_FIELD(arg0, s32 *, 0x194) + 1;
                temp_r3_8 = temp_r0_9 >> 0x1FU;
                M2C_FIELD(arg0, s32 *, 0x194) = (s32) (((temp_r0_9 & 1) ^ temp_r3_8) - temp_r3_8);
                if (((u8) M2C_FIELD(arg0, u8 *, 0x16E) >= 4U) || ((u8) M2C_FIELD(temp_r31, u8 *, 0x12B) != 0)) {
                    M2C_FIELD(arg0, s8 *, 0x16F) = 2;
                    M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) + 1);
                } else {
                    M2C_FIELD(arg0, u8 *, 0x16D) = (u8) (M2C_FIELD(arg0, u8 *, 0x16D) - 1);
                }
            }
            break;
        case 7:                                     /* switch 2 */
            var_f1_4 = lbl_15_rodata_EC;
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(arg0, f32 *, 0x178) + (lbl_80385B08 / lbl_15_rodata_130));
            temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x178);
            if (temp_f0_4 > var_f1_4) {

            } else {
                var_f1_4 = temp_f0_4;
            }
            M2C_FIELD(arg0, f32 *, 0x178) = var_f1_4;
            fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x174));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) &lbl_15_rodata_C0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x174));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (lbl_15_rodata_1A4 * fn_8003C180(1, (s32) &lbl_15_rodata_C0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x178) == lbl_15_rodata_EC) {
                M2C_FIELD(arg0, u8 *, 0x16D) = 0U;
                M2C_FIELD(temp_r31, u8 *, 0x127) = 0U;
            }
            break;
        }
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x170) != 0) {
        if (M2C_FIELD(arg0, s16 *, 0x17C) < 0) {
            M2C_FIELD(arg0, s16 *, 0x17C) = fn_800911D4(0x54U, (u32) (arg0 + 0x180), 0U, (u32) arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_15_rodata_EC, lbl_15_rodata_EC);
        }
    } else {
        temp_r3_9 = M2C_FIELD(arg0, s16 *, 0x17C);
        if (temp_r3_9 >= 0) {
            M2C_FIELD(arg0, s16 *, 0x17C) = fn_80091020((u32) temp_r3_9, lbl_15_rodata_1B0);
        }
    }
}
