#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_6_C1B8(M2C_UNK, s32, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_980;
__declspec(section ".data") extern f32 lbl_6_rodata_984;
__declspec(section ".data") extern f32 lbl_6_rodata_988;
__declspec(section ".data") extern const f32 lbl_6_rodata_98C;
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

void fn_6_113E0(u8 *arg0) {
    M2C_UNK sp8;
    f32 temp_f1;
    u32 var_r29;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f30_2;
    f32 var_f30_3;
    f32 var_f31;
    f32 var_f31_2;
    f32 var_f4;
    s32 var_r22;
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    f32 temp_f1_2;
    u32 var_r30;
    u32 var_r31;
    u32 var_r4;
    u8 temp_r0;
    u8 temp_r3;
    u8 temp_r8;
    void *temp_r27;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_980, lbl_6_rodata_980, lbl_6_rodata_984, lbl_6_rodata_988, lbl_6_rodata_980, lbl_6_rodata_98C);
    var_r4 = (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_990, lbl_6_rodata_994, lbl_6_rodata_998, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x5B) {

        } else {
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x5C);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (temp_f1 == lbl_6_rodata_99C) {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x5C);
                var_f29 = (lbl_6_rodata_9A0 * fn_8015EFD0((s32) ((lbl_6_rodata_9A4 * (temp_f1 - lbl_6_rodata_99C)) / lbl_6_rodata_9A8))) + lbl_6_rodata_9A0;
                if (temp_f2 > lbl_6_rodata_9AC) {
                    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f2 - lbl_6_rodata_9A8);
                }
            } else {
                var_f29 = temp_f1 / lbl_6_rodata_99C;
                if (var_f29 > lbl_6_rodata_98C) {
                    var_f29 = lbl_6_rodata_98C;
                }
            }
            var_f28 = lbl_6_rodata_98C - ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x54) / lbl_6_rodata_9A8);
            if (var_f28 > lbl_6_rodata_98C) {
                var_f28 = lbl_6_rodata_98C;
            }
            temp_f31 = M2C_FIELD(arg0, f32 *, 0xB8);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0U, 8U, var_f29, var_f28, var_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0x4000U, 8U, var_f29, var_f28, var_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0x8000U, 8U, var_f29, var_f28, var_f28);
            fn_800A12A8(0x10020087U, 0xF6U, 0x13CU, 0xFFU, 0xFFU, 0xFFU, 0xC000U, 8U, var_f29, var_f28, var_f28);
            fn_800A1160(0x10020088U, 0xEAU, 0x130U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            var_f30 = lbl_6_rodata_9B0;
            var_r22 = 0xF;
            temp_f29 = lbl_6_rodata_9B4;
            do {
                fn_800A1160(0x10020089U, (u32) (s32) var_f30, 0x13FU, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                var_f30 += temp_f29;
                var_r22 -= 1;
            } while (var_r22 > 0);
            fn_800A1160(0x1002008AU, (u32) (s32) var_f30, 0x13FU, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            var_r4 = (u32) (u64) fn_800A1160(0x1002008DU, 0x10DU, 0x134U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_6_rodata_98C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 < 0x5F) {
            if ((s32) temp_r0 < 0x5D) {

            } else {
                fn_800A70F4((s32) &lbl_6_rodata_98C, (s32) var_r4);
                fn_800A7134((s32) &lbl_6_rodata_98C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                temp_f29_2 = lbl_6_rodata_9B4;
                var_r26 = 0;
                var_r31 = 0x128;
                var_r30 = 0x11C;
                var_r29 = 0x12B;
                var_r28 = 0x11D;
                do {
                    if (var_r26 == (s8) M2C_FIELD(arg0, u8 *, 0x52)) {
                        if ((u8) M2C_FIELD(arg0, u8 *, 0x50) == 0x5E) {
                            temp_r8 = *(arg0 + (var_r26 + 0x54));
                            var_f30_2 = lbl_6_rodata_98C + (lbl_6_rodata_9BC - ((f32) (s8) temp_r8 / lbl_6_rodata_9C0));
                            if (var_f30_2 > lbl_6_rodata_9B8) {
                                var_f30_2 = lbl_6_rodata_9B8;
                            }
                            var_f31 = lbl_6_rodata_98C - (lbl_6_rodata_98C - ((f32) (s8) temp_r8 / lbl_6_rodata_99C));
                            if (lbl_6_rodata_980 > var_f31) {
                                var_f31 = lbl_6_rodata_980;
                            }
                        } else {
                            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x5C);
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if (temp_f1_2 == lbl_6_rodata_99C) {
                                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x5C);
                                var_f31 = (lbl_6_rodata_9A0 * fn_8015EFD0((s32) ((lbl_6_rodata_9A4 * (temp_f1_2 - lbl_6_rodata_99C)) / lbl_6_rodata_9A8))) + lbl_6_rodata_9A0;
                                if (temp_f2_2 > lbl_6_rodata_9AC) {
                                    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (temp_f2_2 - lbl_6_rodata_9A8);
                                }
                            } else {
                                var_f31 = temp_f1_2 / lbl_6_rodata_99C;
                                if (var_f31 > lbl_6_rodata_98C) {
                                    var_f31 = lbl_6_rodata_98C;
                                }
                            }
                            var_f30_2 = lbl_6_rodata_98C - ((f32) (s8) *(arg0 + (var_r26 + 0x54)) / lbl_6_rodata_9A8);
                            if (var_f30_2 > lbl_6_rodata_98C) {
                                var_f30_2 = lbl_6_rodata_98C;
                            }
                        }
                        var_f4 = lbl_6_rodata_98C;
                    } else {
                        temp_r27 = var_r26 + arg0;
                        var_f31_2 = lbl_6_rodata_98C - ((f32) (s8) M2C_FIELD(temp_r27, u8 *, 0x54) / lbl_6_rodata_99C);
                        if (var_f31_2 > lbl_6_rodata_98C) {
                            var_f31_2 = lbl_6_rodata_98C;
                        }
                        fn_800A0DB8((s32) &lbl_6_rodata_9A0);
                        temp_r3 = M2C_FIELD(temp_r27, u8 *, 0x58);
                        var_f30_2 = M2C_ERROR(/* Read from unset register $f1 */);
                        var_f31 = var_f31_2 * ((f32) (s8) temp_r3 / lbl_6_rodata_99C);
                        var_f4 = (f32) (s8) temp_r3 / lbl_6_rodata_9C4;
                    }
                    temp_f28 = var_f4 * M2C_FIELD(arg0, f32 *, 0xB8);
                    fn_800A12A8(0x10020087U, 0xF0U, var_r31, 0xFFU, 0xFFU, 0xFFU, 0U, 8U, var_f31, var_f30_2, var_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, var_r31, 0xFFU, 0xFFU, 0xFFU, 0x4000U, 8U, var_f31, var_f30_2, var_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, var_r31, 0xFFU, 0xFFU, 0xFFU, 0x8000U, 8U, var_f31, var_f30_2, var_f30_2);
                    fn_800A12A8(0x10020087U, 0xF0U, var_r31, 0xFFU, 0xFFU, 0xFFU, 0xC000U, 8U, var_f31, var_f30_2, var_f30_2);
                    fn_800A1160(0x10020088U, 0xE4U, var_r30, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    var_f30_3 = lbl_6_rodata_9C8;
                    var_r27 = 0x13;
loop_35:
                    fn_800A1160(0x10020089U, (u32) (s32) var_f30_3, var_r29, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    var_f30_3 += temp_f29_2;
                    var_r27 -= 1;
                    if (var_r27 > 0) {
                        goto loop_35;
                    }
                    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_9CC, M2C_BITWISE(f32, fn_800A1160(0x1002008AU, (u32) (s32) var_f30_3, var_r29, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), temp_f28, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_6_C1B8(0xE4, var_r28, 0xB8, &sp8);
                    var_r26 += 1;
                    var_r30 += 0x20;
                    var_r29 += 0x20;
                    var_r28 += 0x20;
                    var_r31 += 0x20;
                } while (var_r26 < 4);
            }
        }
    }
    fn_80177604();
}
