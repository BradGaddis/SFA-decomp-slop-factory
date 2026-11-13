#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E40;
__declspec(section ".data") extern M2C_UNK lbl_802D80D0;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern f32 lbl_80385AA8;
extern s32 lbl_80385B14;
extern s16 lbl_80386318;
extern s32 lbl_8038631C;
extern u32 lbl_80386338;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389D58;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D80;
extern const f32 lbl_80389D84;
extern f64 lbl_80389D88;
extern const f64 lbl_80389D90;
extern const f32 lbl_80389D98;
extern f32 lbl_80389D9C;

u32 fn_800FD76C(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    M2C_UNK sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r27;
    M2C_UNK *var_r28;
    M2C_UNK *var_r30;
    M2C_UNK *var_r3;
    f32 *var_r28_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f3;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    f64 temp_f2_5;
    f64 temp_f2_6;
    f64 temp_f2_7;
    s16 var_ctr;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r25;
    s32 var_r25_2;
    void __restrict[0] temp_r29;
    void *__restrict temp_r3;

    var_r3 = &lbl_802D94D0;
    temp_r29 = (u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38);
    if ((u32) lbl_80386338 != 0U) {
        var_r3 = &lbl_802A2B60;
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) && ((M2C_FIELD & 0xFF)(&lbl_802A2B60, u8 *, 0x168) == 0) && ((s32) lbl_80385B14 < 4) && ((s8) M2C_FIELD(temp_r29, u8 *, 0x28) != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || (var_r3 = &lbl_802A2E40, (((u8) M2C_FIELD(&lbl_802A2E40, u8 *, 8) == 0) == 0)))) {
            temp_r26 = (s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (lbl_80385B14 * 0x48)), u8 *, 0x13) == 1;
            fn_8015D1C4();
            if ((u16) M2C_FIELD(temp_r29, u16 *, 0x18) != 1) {
                fn_8015D660(M2C_FIELD(temp_r29, s32 *, 0x14) + 0x8000, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            fn_8015D840(-M2C_FIELD(temp_r29, f32 *, 0), -M2C_FIELD(temp_r29, f32 *, 8), lbl_80389D50, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_f31 = lbl_80389D50;
            var_r30 = &lbl_802D80D0;
            var_r25 = 0;
            var_r28 = &lbl_802D80D0;
loop_12:
            if (var_r25 < (s16) lbl_80386318) {
                temp_f1 = M2C_FIELD(var_r28, f32 *, 0);
                temp_f0 = M2C_FIELD(var_r28, f32 *, 8);
                sp10 = temp_f1;
                sp14 = temp_f0;
                sp18 = temp_f31;
                fn_8015EA1C(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                var_r25 += 1;
                M2C_FIELD(var_r28, f32 *, 0xC) = temp_f1;
                M2C_FIELD(var_r28, f32 *, 0x10) = temp_f0;
                var_r28 += 0x28;
                goto loop_12;
            }
            temp_r26_2 = temp_r26 * 4;
            var_r3 = (int *)(lbl_8038631C + temp_r26_2);
            temp_f5 = M2C_FIELD(var_r3, f32 *, 0x30);
            if (temp_f5 != lbl_80389D50) {
                var_r28_2 = &sp3C;
                var_r27 = &sp1C;
                var_r25_2 = 0;
                temp_f6 = M2C_FIELD(temp_r29, f32 *, 0x24);
                temp_f7 = M2C_FIELD(temp_r29, f32 *, 0x2C);
                temp_f8 = M2C_FIELD(temp_r29, f32 *, 0x30);
                temp_f3 = ((f32) M2C_FIELD(temp_r29, u16 *, 0x1E) * temp_f6) / temp_f5;
                temp_f4 = temp_f3 * (lbl_80389D5C - temp_f7);
                temp_f3_2 = ((f32) M2C_FIELD(temp_r29, u16 *, 0x20) * temp_f6) / temp_f5;
                sp4C = temp_f4;
                sp54 = temp_f4;
                temp_f4_2 = -temp_f3 * temp_f7;
                sp3C = temp_f4_2;
                temp_f1_2 = -temp_f3_2 * temp_f8;
                temp_f0_2 = temp_f3_2 * (lbl_80389D5C - temp_f8);
                sp44 = temp_f4_2;
                sp40 = temp_f1_2;
                sp48 = temp_f0_2;
                sp50 = temp_f1_2;
                sp58 = temp_f0_2;
                do {
                    fn_8003A1A4(var_r27, var_r28_2, -M2C_FIELD(temp_r29, s32 *, 0x14));
                    var_r25_2 += 1;
                    temp_r3 = (void *)(temp_r26_2 + lbl_8038631C);
                    var_r28_2 += 8;
                    var_f3 = M2C_FIELD(temp_r3, f32 *, 0x20);
                    M2C_FIELD(var_r27, f32 *, 0) = (f32) (var_f3 * ((M2C_FIELD(temp_r29, f32 *, 0) + M2C_FIELD(var_r27, f32 *, 0)) - M2C_FIELD(temp_r3, f32 *, 0x10)));
                    M2C_FIELD(var_r27, f32 *, 4) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x20) * ((M2C_FIELD(temp_r29, f32 *, 8) + M2C_FIELD(var_r27, f32 *, 4)) - M2C_FIELD(temp_r3, f32 *, 0x18)));
                    var_r27 += 8;
                } while (var_r25_2 < 4);
                var_ctr = lbl_80386318;
                if ((s16) lbl_80386318 > 0) {
                    do {
                        temp_f5_2 = M2C_FIELD(var_r30, f32 *, 0xC);
                        temp_f6_2 = M2C_FIELD(var_r30, f32 *, 0x10);
                        if ((lbl_80389D50 != temp_f5_2) || (lbl_80389D50 != temp_f6_2)) {
                            if ((u16) M2C_FIELD(temp_r29, u16 *, 0x18) == 1) {
                                if (!(temp_f5_2 < sp3C) && !(temp_f5_2 > sp54) && !(temp_f6_2 < sp40) && !(temp_f6_2 > sp58)) {
                                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) lbl_80389D50;
                                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) lbl_80389D50;
                                }
                            } else {
                                var_f3 = lbl_80389D84;
                                temp_f2 = var_f3 * sp3C;
                                var_f7 = 2.0f * (temp_f2 * temp_f2);
                                if (var_f7 > lbl_80389D50) {
                                    temp_f2_2 = __frsqrte(var_f7);
                                    var_f3 = (f32) lbl_80389D90;
                                    temp_f2_3 = lbl_80389D88 * temp_f2_2 * -(((f64) var_f7 * (temp_f2_2 * temp_f2_2)) - (f64) var_f3);
                                    temp_f2_4 = lbl_80389D88 * temp_f2_3 * -(((f64) var_f7 * (temp_f2_3 * temp_f2_3)) - (f64) var_f3);
                                    var_f7 = (f32) ((f64) var_f7 * (lbl_80389D88 * temp_f2_4 * -(((f64) var_f7 * (temp_f2_4 * temp_f2_4)) - (f64) var_f3)));
                                } else if (var_f7 < lbl_80389D50) {
                                    var_f7 = lbl_80385AA8;
                                } else {
                                    spC = var_f7;
                                    temp_r3_2 = M2C_BITWISE(s32, spC) & 0x7F800000;
                                    switch (temp_r3_2) { /* switch 1; irregular */
                                    case 0x7F800000: /* switch 1 */
                                        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
                                            var_r0 = 1;
                                        } else {
                                            var_r0 = 2;
                                        }
                                        break;
                                    case 0x0:       /* switch 1 */
                                        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
                                            var_r0 = 5;
                                        } else {
                                            var_r0 = 3;
                                        }
                                        break;
                                    default:        /* switch 1 */
                                        var_r0 = 4;
                                        break;
                                    }
                                    if (var_r0 == 1) {
                                        var_f7 = lbl_80385AA8;
                                    }
                                }
                                var_f6 = var_f7;
                                var_f5 = (temp_f5_2 * temp_f5_2) + (temp_f6_2 * temp_f6_2);
                                if (var_f5 > lbl_80389D50) {
                                    temp_f2_5 = __frsqrte(var_f5);
                                    var_f3 = (f32) lbl_80389D90;
                                    temp_f2_6 = lbl_80389D88 * temp_f2_5 * -(((f64) var_f5 * (temp_f2_5 * temp_f2_5)) - (f64) var_f3);
                                    temp_f2_7 = lbl_80389D88 * temp_f2_6 * -(((f64) var_f5 * (temp_f2_6 * temp_f2_6)) - (f64) var_f3);
                                    var_f5 = (f32) ((f64) var_f5 * (lbl_80389D88 * temp_f2_7 * -(((f64) var_f5 * (temp_f2_7 * temp_f2_7)) - (f64) var_f3)));
                                } else if (var_f5 < lbl_80389D50) {
                                    var_f5 = lbl_80385AA8;
                                } else {
                                    sp8 = var_f5;
                                    temp_r3_3 = M2C_BITWISE(s32, sp8) & 0x7F800000;
                                    switch (temp_r3_3) { /* switch 2; irregular */
                                    case 0x7F800000: /* switch 2 */
                                        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                                            var_r0_2 = 1;
                                        } else {
                                            var_r0_2 = 2;
                                        }
                                        break;
                                    case 0x0:       /* switch 2 */
                                        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                                            var_r0_2 = 5;
                                        } else {
                                            var_r0_2 = 3;
                                        }
                                        break;
                                    default:        /* switch 2 */
                                        var_r0_2 = 4;
                                        break;
                                    }
                                    if (var_r0_2 == 1) {
                                        var_f5 = lbl_80385AA8;
                                    }
                                }
                                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) && ((s32) M2C_FIELD(var_r30, s32 *, 0x18) == 1)) {
                                    var_f6 *= lbl_80389D80;
                                }
                                if (!(var_f5 > var_f6)) {
                                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) lbl_80389D50;
                                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) lbl_80389D50;
                                }
                            }
                        }
                        var_r30 += 0x28;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                if ((u16) M2C_FIELD(temp_r29, u16 *, 0x18) == 1) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        fn_800FCEB0(0x1EU, lbl_80389D5C, lbl_80389D5C, var_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x11U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x12U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x13U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x14U, lbl_80389D98, lbl_80389D98, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x15U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x16U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x17U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x18U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(5U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(6U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(4U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0x10U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xFU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xBU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xEU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xDU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xCU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(0xAU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(9U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(8U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(7U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(3U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        fn_800FCEB0(1U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        return fn_800FCEB0(0x19U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    }
                    fn_800FCEB0(0x1EU, lbl_80389D5C, lbl_80389D5C, var_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x11U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x12U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x13U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x14U, lbl_80389D98, lbl_80389D98, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x15U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x16U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x17U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x18U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(5U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(6U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(4U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x10U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xFU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xBU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xEU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xDU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xCU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xAU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(9U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(8U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(7U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(3U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    return fn_800FCEB0(1U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                }
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                    fn_800FCEB0(0x1EU, lbl_80389D9C, lbl_80389D9C, var_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x11U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x12U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(2U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x13U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x14U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x15U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x16U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x17U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x18U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(6U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(4U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(5U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xCU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xDU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xEU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xFU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0x10U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(7U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(8U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(9U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xAU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(0xBU, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(3U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    fn_800FCEB0(1U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    return fn_800FCEB0(0x19U, lbl_80389D9C, lbl_80389D9C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                }
                fn_800FCEB0(0x1EU, lbl_80389D5C, lbl_80389D5C, var_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x11U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x12U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(2U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x13U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x14U, lbl_80389D5C, lbl_80389D5C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x15U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x16U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x17U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x18U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(6U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(4U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(5U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xCU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xDU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xEU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xFU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0x10U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(7U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(8U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(9U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xAU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(0xBU, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                fn_800FCEB0(3U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                var_r3 = (int *)(fn_800FCEB0(1U, lbl_80389D58, lbl_80389D58, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
                /* Duplicate return node #72. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
            /* Duplicate return node #72. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
    }
    return (u32) var_r3;
}
