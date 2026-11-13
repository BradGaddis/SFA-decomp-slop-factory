#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 unkspD;

__declspec(section ".data") extern M2C_UNK lbl_80226960;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_803875C0;
extern const f32 lbl_803875CC;
extern const f32 lbl_803875D0;
extern f32 lbl_803875D4;
extern f32 lbl_803875D8;
extern const f32 lbl_803875DC;
extern const f64 lbl_803875E0;
extern const f32 lbl_803875E8;
extern const f32 lbl_803875EC;
extern f32 lbl_803875F0;
extern f32 lbl_803875F4;
extern f32 lbl_803875F8;

u32 fn_80041250(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK sp84;
    M2C_UNK sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    M2C_UNK sp48;
    M2C_UNK sp3C;
    f32 sp30;
    f32 sp2C;
    s32 sp28;
    s32 sp24;
    M2C_UNK sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    f32 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 var_f5;
    f64 var_f0;
    f64 var_f0_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r28;
    s16 var_r29;
    s16 var_r30;
    s32 temp_r0_5;
    s32 temp_r3_4;
    s32 temp_r3_7;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r4;
    u32 var_r4_2;
    void *temp_r26;
    void *temp_r3;
    u8 *var_r3_2;
    u8 *var_r3_3;

    u32 sp20;
    u32 sp34;
    u32 sp38;
    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 != 0U) {
        temp_r26 = M2C_FIELD(arg0, void **, 0x80);
        temp_r3 = M2C_FIELD(temp_r26, void **, 0x32C);
        temp_f3 = (lbl_803875CC * M2C_FIELD(temp_r3, f32 *, 0x78C)) + M2C_FIELD(temp_r26, f32 *, 0x13C);
        sp54 = temp_f3;
        sp58 = lbl_803875D0 + ((lbl_803875CC * M2C_FIELD(temp_r3, f32 *, 0x790)) + M2C_FIELD(temp_r26, f32 *, 0x140));
        sp5C = (lbl_803875CC * M2C_FIELD(temp_r3, f32 *, 0x794)) + M2C_FIELD(temp_r26, f32 *, 0x144);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            M2C_FIELD(arg0, f32 *, 0x2B8) = temp_f3;
            M2C_FIELD(arg0, f32 *, 0x2BC) = sp58;
            M2C_FIELD(arg0, f32 *, 0x2C0) = sp5C;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 5U) {
                if (M2C_FIELD(((u8 *)&lbl_802A2B60 + M2C_FIELD(arg0, s32 *, 0x78)), u8 *, 0x155) & 1) {
                    fn_80040C8C(lbl_803875C0);
                } else {
                    fn_80040C8C(lbl_803875C0);
                }
                M2C_FIELD(arg0, s32 *, 0x2C4) = 0;
                fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0xFC, 0, M2C_ERROR(/* Read from unset register $r6 */));
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_803875D4;
            } else {
                fn_80040C8C(lbl_803875C0);
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_803875C0;
                if ((s8) M2C_FIELD(temp_r26, u8 *, 0x3A4) == 0) {
                    M2C_FIELD(arg0, s32 *, 0x2C4) = 1;
                    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x160, 0, M2C_ERROR(/* Read from unset register $r6 */));
                } else {
                    M2C_FIELD(arg0, s32 *, 0x2C4) = 2;
                    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x1C4, 0, M2C_ERROR(/* Read from unset register $r6 */));
                }
            }
            M2C_FIELD(arg0, s16 *, 0x2DC) = 0;
            M2C_FIELD(arg0, s16 *, 0x2DE) = 0;
            M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) lbl_803875D8;
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x2E4);
        if (temp_f2 > lbl_803875C0) {
            M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) (temp_f2 - lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x2E4) == lbl_803875C0) {
                fn_80040C8C(lbl_803875DC);
                if ((s8) M2C_FIELD(temp_r26, u8 *, 0x3A4) == 0) {
                    M2C_FIELD(arg0, s32 *, 0x2C4) = 1;
                    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x160, 0, M2C_ERROR(/* Read from unset register $r6 */));
                } else {
                    M2C_FIELD(arg0, s32 *, 0x2C4) = 2;
                    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x1C4, 0, M2C_ERROR(/* Read from unset register $r6 */));
                }
            }
        }
        if ((s32) M2C_FIELD(temp_r26, u8 *, 0x137) == 2) {
            temp_ret = fn_8015EFD0((u32) M2C_FIELD(temp_r26, s16 *, 0x156), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $f1 */));
            temp_f1 = M2C_BITWISE(f32, temp_ret);
            temp_f31 = M2C_FIELD(temp_r26, f32 *, 0x1DC) * temp_f1;
            temp_f1_2 = (M2C_FIELD(temp_r26, f32 *, 0x1D4) * M2C_BITWISE(f32, fn_8015F068((u32) M2C_FIELD(temp_r26, s16 *, 0x156), (u32) (u64) temp_ret, temp_f1))) + temp_f31;
            temp_f3_2 = -((temp_f1_2 * temp_f1_2) - lbl_803875E8);
            if (lbl_803875C0 == temp_f3_2) {
                var_f0 = lbl_803875E0;
            } else {
                var_f0 = (f64) temp_f3_2 * __frsqrte(temp_f3_2);
            }
            temp_r3_2 = fn_8015F1BC(temp_f1_2, (f32) var_f0, temp_f3_2);
            M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) + lbl_80385B08);
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x2E0);
            if ((temp_f1_3 > lbl_803875D8) != 0) {
                M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (temp_f1_3 - lbl_803875D8);
                M2C_FIELD((arg0 + (M2C_FIELD(arg0, s16 *, 0x2DE) * 2)), s16 *, 0x2C8) = (s16) ((s32) (((u32) temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1);
                M2C_FIELD(arg0, s16 *, 0x2DE) = (s16) (M2C_FIELD(arg0, s16 *, 0x2DE) + 1);
                if ((s16) M2C_FIELD(arg0, s16 *, 0x2DE) >= 0xA) {
                    M2C_FIELD(arg0, s16 *, 0x2DE) = 0;
                }
                temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x2DC);
                if (temp_r3_3 < 0xA) {
                    M2C_FIELD(arg0, s16 *, 0x2DC) = (s16) (temp_r3_3 + 1);
                }
            }
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x2DC);
            var_r7 = 0;
            var_r6 = 0;
            if (temp_r5 > 0) {
                temp_r3_4 = temp_r5 - 8;
                if (temp_r5 > 8) {
                    var_r4 = arg0;
                    var_ctr = (u32) (temp_r3_4 + 7) >> 3U;
                    if (temp_r3_4 > 0) {
                        do {
                            var_r6 += 8;
                            temp_r0 = M2C_FIELD(var_r4, s16 *, 0x2D6);
                            temp_r7 = var_r7 + M2C_FIELD(var_r4, s16 *, 0x2C8) + M2C_FIELD(var_r4, s16 *, 0x2CA) + M2C_FIELD(var_r4, s16 *, 0x2CC) + M2C_FIELD(var_r4, s16 *, 0x2CE) + M2C_FIELD(var_r4, s16 *, 0x2D0) + M2C_FIELD(var_r4, s16 *, 0x2D2) + M2C_FIELD(var_r4, s16 *, 0x2D4);
                            var_r4 += 0x10;
                            var_r7 = temp_r7 + temp_r0;
                            var_ctr -= 1;
                        } while ((unsigned char *) var_ctr != 0);
                    }
                }
                var_r3_2 = (unsigned char *) (arg0 + (var_r6 * 2));
                var_ctr_2 = temp_r5 - var_r6;
                if (var_r6 < temp_r5) {
                    do {
                        temp_r0_2 = M2C_FIELD(var_r3_2, s16 *, 0x2C8);
                        var_r3_2 += 2;
                        var_r7 += temp_r0_2;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            var_r28 = 0;
            M2C_FIELD(temp_r26, s16 *, 0x39E) = (s16) (var_r7 / temp_r5);
            var_r30 = M2C_FIELD(temp_r26, s16 *, 0x154) + (M2C_FIELD(temp_r26, s16 *, 0x1E6) + 0x400);
            var_r29 = M2C_FIELD(temp_r26, s16 *, 0x156) + M2C_FIELD(temp_r26, s16 *, 0x1E8);
        } else {
            temp_ret_2 = fn_8015EFD0((u32) M2C_FIELD(temp_r26, s16 *, 0x39A), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $f1 */));
            temp_f1_4 = M2C_BITWISE(f32, temp_ret_2);
            temp_f31_2 = M2C_FIELD(temp_r26, f32 *, 0x1DC) * temp_f1_4;
            temp_f1_5 = (M2C_FIELD(temp_r26, f32 *, 0x1D4) * M2C_BITWISE(f32, fn_8015F068((u32) M2C_FIELD(temp_r26, s16 *, 0x39A), (u32) (u64) temp_ret_2, temp_f1_4))) + temp_f31_2;
            temp_f3_3 = -((temp_f1_5 * temp_f1_5) - lbl_803875E8);
            if (lbl_803875C0 == temp_f3_3) {
                var_f0_2 = lbl_803875E0;
            } else {
                var_f0_2 = (f64) temp_f3_3 * __frsqrte(temp_f3_3);
            }
            temp_r3_5 = fn_8015F1BC(temp_f1_5, (f32) var_f0_2, temp_f3_3);
            var_r0 = -0x1800;
            if (temp_r3_5 >= -0x1800) {
                var_r0 = temp_r3_5;
            }
            if (var_r0 > 0x1800) {
                var_r0_2 = 0x1800;
            } else {
                var_r0_2 = -0x1800;
                if (temp_r3_5 >= -0x1800) {
                    var_r0_2 = temp_r3_5;
                }
            }
            temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x2E0);
            M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (temp_f2_2 + lbl_80385B08);
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x2E0);
            if (temp_f1_6 > lbl_803875D8) {
                M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (temp_f1_6 - lbl_803875D8);
                M2C_FIELD((arg0 + (M2C_FIELD(arg0, s16 *, 0x2DE) * 2)), s16 *, 0x2C8) = var_r0_2;
                M2C_FIELD(arg0, s16 *, 0x2DE) = (s16) (M2C_FIELD(arg0, s16 *, 0x2DE) + 1);
                if ((s16) M2C_FIELD(arg0, s16 *, 0x2DE) >= 0xA) {
                    M2C_FIELD(arg0, s16 *, 0x2DE) = 0;
                }
                temp_r3_6 = M2C_FIELD(arg0, s16 *, 0x2DC);
                if (temp_r3_6 < 0xA) {
                    M2C_FIELD(arg0, s16 *, 0x2DC) = (s16) (temp_r3_6 + 1);
                }
            }
            temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x2DC);
            var_r7_2 = 0;
            var_r6_2 = 0;
            if (temp_r5_2 > 0) {
                temp_r3_7 = temp_r5_2 - 8;
                if (temp_r5_2 > 8) {
                    var_r4_2 = arg0;
                    var_ctr_3 = (u32) (temp_r3_7 + 7) >> 3U;
                    if (temp_r3_7 > 0) {
                        do {
                            var_r6_2 += 8;
                            temp_r0_3 = M2C_FIELD(var_r4_2, s16 *, 0x2D6);
                            temp_r7_2 = var_r7_2 + M2C_FIELD(var_r4_2, s16 *, 0x2C8) + M2C_FIELD(var_r4_2, s16 *, 0x2CA) + M2C_FIELD(var_r4_2, s16 *, 0x2CC) + M2C_FIELD(var_r4_2, s16 *, 0x2CE) + M2C_FIELD(var_r4_2, s16 *, 0x2D0) + M2C_FIELD(var_r4_2, s16 *, 0x2D2) + M2C_FIELD(var_r4_2, s16 *, 0x2D4);
                            var_r4_2 += 0x10;
                            var_r7_2 = temp_r7_2 + temp_r0_3;
                            var_ctr_3 -= 1;
                        } while ((unsigned char *) var_ctr_3 != 0);
                    }
                }
                var_r3_3 = (unsigned char *) (arg0 + (var_r6_2 * 2));
                var_ctr_4 = temp_r5_2 - var_r6_2;
                if (var_r6_2 < temp_r5_2) {
                    do {
                        temp_r0_4 = M2C_FIELD(var_r3_3, s16 *, 0x2C8);
                        var_r3_3 += 2;
                        var_r7_2 += temp_r0_4;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
            }
            temp_r0_5 = var_r7_2 / temp_r5_2;
            fn_80013160(temp_f1_6, temp_f2_2);
            var_f5 = lbl_803875EC;
            if (sp20 > lbl_803875F4) {
                var_f5 *= lbl_803875E8 / ((lbl_803875F0 * (sp20 - lbl_803875F4)) + lbl_803875E8);
            }
            M2C_FIELD(temp_r26, s16 *, 0x39E) = (s16) temp_r0_5;
            temp_r4 = M2C_FIELD(temp_r26, s16 *, 0x398);
            M2C_FIELD(temp_r26, s16 *, 0x398) = (s16) (temp_r4 + (s32) (lbl_80385B00 * (lbl_803875D8 * (f32) (s16) (((s16) (((s16) temp_r0_5 >> 1) + ((s16) temp_r0_5 >> 2)) + 0x400 + (s32) (var_f5 * (f32) (M2C_FIELD(temp_r26, s16 *, 0x1E6) - (s16) temp_r0_5))) - temp_r4))));
            temp_r4_2 = M2C_FIELD(temp_r26, s16 *, 0x39A);
            M2C_FIELD(temp_r26, s16 *, 0x39A) = (s16) (temp_r4_2 + (s32) (lbl_80385B00 * (lbl_803875F8 * (f32) (s16) ((s16) (M2C_FIELD(temp_r26, s16 *, 0x156) + (M2C_FIELD(temp_r26, s16 *, 0x126) * -0x60)) - temp_r4_2))));
            M2C_FIELD(temp_r26, s16 *, 0x39C) = 0;
            var_r30 = M2C_FIELD(temp_r26, s16 *, 0x398);
            var_r29 = M2C_FIELD(temp_r26, s16 *, 0x39A);
            var_r28 = M2C_FIELD(temp_r26, s16 *, 0x39C);
        }
        fn_80040BC0(arg0 + 0x110, 0);
        fn_8004059C(arg0 + 0x17C, 0U);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x2E4) == lbl_803875C0) {
            if ((s8) M2C_FIELD(temp_r26, u8 *, 0x1FC) != 0) {
                if ((s8) M2C_FIELD(temp_r26, u8 *, 0x3A4) == 0) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x2C4) != 1) {
                        M2C_FIELD(arg0, s32 *, 0x2C4) = 1;
                        fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x160, 1, M2C_ERROR(/* Read from unset register $r6 */));
                    }
                } else if ((s32) M2C_FIELD(arg0, s32 *, 0x2C4) != 2) {
                    M2C_FIELD(arg0, s32 *, 0x2C4) = 2;
                    fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x1C4, 1, M2C_ERROR(/* Read from unset register $r6 */));
                }
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0x2C4) != 3) {
                M2C_FIELD(arg0, s32 *, 0x2C4) = 3;
                fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x228, 0, M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        sp10 = 0;
        sp12 = var_r29 + 0x8000;
        sp14 = 0;
        fn_8001295C((u32) &sp84, (u32) &sp10, 4U);
        fn_800131C4(M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_80040898((u32) &sp3C, (u32) &sp48, (u32) &sp3C, arg0 + 0x17C, M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_80012900((u32) &sp60, (u32) &sp10, 4U)), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */));
        sp24 = sp12 + M2C_FIELD(arg0, s32 *, 0x11C);
        temp_f31_3 = M2C_FIELD(arg0, f32 *, 0x2B8) + sp30;
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x2BC) + sp34;
        sp28 = var_r30 + M2C_FIELD(arg0, s32 *, 0x120);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x2C0) + sp38;
        sp2C = M2C_FIELD(arg0, f32 *, 0x124);
        fn_8003C754(&sp30, &sp24);
        var_r3 = (s32) &lbl_802A2B60;
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f31_3 + sp30);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f30 + sp34);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f29 + sp38);
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp28;
        M2C_FIELD(arg0, s32 *, 0x54) = sp24;
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) var_r28;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        if (((u8) M2C_FIELD((s32) &lbl_802A2B60, u8 *, 0x13D) != 1) || ((u8) M2C_FIELD((s32) &lbl_802A2B60, u8 *, 0x142) >= 5U)) {
            sp8 = var_r30;
            spA = var_r29;
            spC = lbl_803875E8;
            var_r3 = fn_80040028(arg0, (u32) &sp8, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        }
    }
    return (u32) var_r3;
}
