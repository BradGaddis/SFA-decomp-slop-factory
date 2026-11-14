#include "types.h"

__declspec(section ".data") extern s16 lbl_80227558;
__declspec(section ".data") extern s16 lbl_80227618;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387780;
extern const f32 lbl_803877A0;
extern f32 lbl_803877AC;
extern f32 lbl_803877B0;
extern const f32 lbl_803877B4;
extern const f32 lbl_803877B8;
extern const f32 lbl_803877BC;
extern const f32 lbl_803877C0;
extern f32 lbl_803877C4;
extern f32 lbl_803877C8;
extern f32 lbl_803877CC;
extern const f32 lbl_803877D4;
extern const f32 lbl_803877D8;
extern const f32 lbl_803877DC;

    extern M2C_UNK jumptable_80227928;
    extern M2C_UNK jumptable_80227958;
extern f32 fn_8003C180();
extern f32 fn_8015F068();
void fn_80049B98(u32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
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
    f32 temp_f1_19;
    f32 temp_f1_20;
    f32 temp_f1_21;
    f32 temp_f1_22;
    f32 temp_f1_23;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    s16 *var_r27;
    s16 *var_r27_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r28;
    s32 var_r28_2;
    u32 temp_r27;
    u32 temp_r28;
    u32 temp_r31;
    u32 var_r30;
    u32 var_r30_2;
    u32 var_r31;
    u32 var_r31_2;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r30;

    temp_r30 = (void *) (arg0 + 0x40);
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
        fn_8015D214(M2C_FIELD(arg0, s32 *, 0x10) + 0x40);
    } else {
        fn_8015D1C4();
    }
    fn_8015D840();
    temp_r28 = M2C_FIELD(temp_r30, s32 *, 0x50) + (s32) (lbl_803877AC * (M2C_FIELD(arg0, f32 *, 0x200) * (lbl_803877B0 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E4)))));
    temp_r31 = M2C_FIELD(temp_r30, s32 *, 0x54) + (s32) (lbl_803877AC * (M2C_FIELD(arg0, f32 *, 0x200) * (lbl_803877B0 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E6)))));
    temp_r0 = M2C_FIELD(temp_r30, u8 *, 0x6C);
    var_r3 = M2C_FIELD(arg0, u32 *, 0x1FC);
    temp_r27 = M2C_FIELD(temp_r30, s32 *, 0x58) + ((s32) (lbl_803877AC * (M2C_FIELD(arg0, f32 *, 0x200) * (lbl_803877B4 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x1E8))))) + M2C_FIELD(arg0, s16 *, 0x1F0) + var_r3);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        fn_8015D2A4(temp_r28);
        fn_8015D484(temp_r31);
        var_r3 = fn_8015D660(temp_r27);
        break;
    case 1:                                         /* switch 1 */
        fn_8015D2A4(temp_r28);
        fn_8015D660(temp_r27);
        /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8015D484(temp_r31);
        break;
    case 2:                                         /* switch 1 */
        fn_8015D484(temp_r31);
        fn_8015D2A4(temp_r28);
        var_r3 = fn_8015D660(temp_r27);
        break;
    case 3:                                         /* switch 1 */
        fn_8015D484(temp_r31);
        fn_8015D660(temp_r27);
        var_r3 = fn_8015D2A4(temp_r28);
        break;
    case 4:                                         /* switch 1 */
        fn_8015D660(temp_r27);
        fn_8015D2A4(temp_r28);
        var_r3 = fn_8015D484(temp_r31);
        break;
    case 5:                                         /* switch 1 */
        fn_8015D660(temp_r27);
        fn_8015D484(temp_r31);
        var_r3 = fn_8015D2A4(temp_r28);
        break;
    }
    fn_8015D8DC((s32) var_r3);
    fn_8015D25C(temp_r30);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
        var_r31 = arg0;
        var_r27 = &lbl_80227618;
        var_r30 = 0U;
        var_r28 = 0;
        do {
            temp_r3 = *var_r27;
            if (temp_r3 < 0) {
                fn_8015D214(arg0 + 0x40);
            } else {
                fn_8015D214(M2C_FIELD(arg0 + ((temp_r3 * 4) + 0x168), M2C_UNK *, 0));
            }
            temp_r26 = M2C_FIELD(var_r31, void **, 0x168);
            fn_8015D840();
            if ((var_r30 <= 0xAU) != 0) {
                switch (*((u8 *)&jumptable_80227958 + var_r28)) { /* switch 2; unable to parse jump table */
                case 0:                             /* switch 2 */
                    temp_f1 = lbl_803877AC * (lbl_803877B8 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1 / lbl_803877BC), temp_f1, lbl_803877AC);
                    break;
                case 1:                             /* switch 2 */
                    temp_f1_2 = lbl_803877AC * (lbl_803877C0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1_2 / lbl_803877BC), temp_f1_2, lbl_803877AC);
                    fn_8015D660(0x1AAAU);
                    break;
                case 2:                             /* switch 2 */
                    temp_f1_3 = lbl_803877AC * (lbl_803877C0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1_3 / lbl_803877BC), temp_f1_3, lbl_803877AC);
                    fn_8015D660(-0x1AAAU);
                    break;
                case 3:                             /* switch 2 */
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
                        fn_8015D660(0U);
                    } else {
                        fn_8015D660(0xE38U);
                    }
                    break;
                case 4:                             /* switch 2 */
                    temp_f3 = M2C_FIELD(arg0, f32 *, 0x15C);
                    if (temp_f3 >= lbl_8038775C) {
                        temp_f1_4 = lbl_803877AC * ((lbl_80387780 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_4 / lbl_803877BC), temp_f1_4, lbl_803877AC);
                    } else {
                        temp_f1_5 = lbl_803877AC * ((lbl_803877C8 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_5 / lbl_803877BC), temp_f1_5, lbl_803877AC);
                    }
                    break;
                case 5:                             /* switch 2 */
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
                        fn_8015D660(0U);
                    } else {
                        fn_8015D660(-0xE38U);
                    }
                    break;
                case 6:                             /* switch 2 */
                    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x15C);
                    if (temp_f3_2 >= lbl_8038775C) {
                        temp_f1_6 = lbl_803877AC * ((lbl_803877CC * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_6 / lbl_803877BC), temp_f1_6, lbl_803877AC);
                    } else {
                        temp_f1_7 = lbl_803877AC * ((lbl_803877A0 * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_7 / lbl_803877BC), temp_f1_7, lbl_803877AC);
                    }
                    break;
                case 7:                             /* switch 2 */
                    temp_f1_8 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_8 / lbl_803877BC), temp_f1_8, lbl_803877AC);
                    break;
                case 8:                             /* switch 2 */
                    temp_f1_9 = lbl_803877AC * fn_8003C180(0);
                    fn_8015D484((u32) (s32) (temp_f1_9 / lbl_803877BC), temp_f1_9, lbl_803877AC);
                    break;
                case 9:                             /* switch 2 */
                    temp_f1_10 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_10 / lbl_803877BC), temp_f1_10, lbl_803877AC);
                    break;
                case 10:                            /* switch 2 */
                    temp_f1_11 = lbl_803877AC * fn_8003C180(0);
                    fn_8015D484((u32) (s32) (temp_f1_11 / lbl_803877BC), temp_f1_11, lbl_803877AC);
                    break;
                }
            }
            fn_8015D25C(temp_r26);
            var_r30 += 1;
            var_r31 += 4;
            var_r28 += 4;
            var_r27 += 0x10;
        } while ((s32) var_r30 < 0xC);
        return;
    }
    var_r31_2 = arg0;
    var_r27_2 = &lbl_80227558;
    var_r30_2 = 0U;
    var_r28_2 = 0;
    do {
        temp_r3_2 = *var_r27_2;
        if (temp_r3_2 < 0) {
            fn_8015D214(arg0 + 0x40);
        } else {
            fn_8015D214(M2C_FIELD(arg0 + ((temp_r3_2 * 4) + 0x168), M2C_UNK *, 0));
        }
        temp_r26_2 = M2C_FIELD(var_r31_2, void **, 0x168);
        fn_8015D840();
        if (var_r30_2 <= 0xBU) {
            switch (*((u8 *)&jumptable_80227928 + var_r28_2)) { /* switch 3; unable to parse jump table */
            case 0:                                 /* switch 3 */
                temp_f1_12 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_12 / lbl_803877BC), temp_f1_12, lbl_803877AC);
                break;
            case 1:                                 /* switch 3 */
                temp_f1_13 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_13 / lbl_803877BC), temp_f1_13, lbl_803877AC);
                fn_8015D660(0xE38U);
                break;
            case 2:                                 /* switch 3 */
                temp_f1_14 = lbl_803877AC * (lbl_803877C8 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_14 / lbl_803877BC), temp_f1_14, lbl_803877AC);
                break;
            case 3:                                 /* switch 3 */
                temp_f1_15 = lbl_803877AC * (lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_15 / lbl_803877BC), temp_f1_15, lbl_803877AC);
                fn_8015D660(-0xE38U);
                break;
            case 4:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x101) != 2) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                        fn_8015D660(0x71CU);
                    } else {
                        fn_8015D660(-0x71CU);
                    }
                }
                break;
            case 5:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x101) != 2) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                        fn_8015D660(-0x71CU);
                    } else {
                        fn_8015D660(0x71CU);
                    }
                }
                break;
            case 6:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                    temp_f1_16 = lbl_803877AC * ((lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C)) - lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_16 / lbl_803877BC), temp_f1_16, lbl_803877A0, lbl_803877AC);
                } else {
                    temp_f1_17 = lbl_803877AC * ((lbl_803877A0 * M2C_FIELD(arg0, f32 *, 0x15C)) - lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_17 / lbl_803877BC), temp_f1_17, lbl_803877A0, lbl_803877AC);
                }
                break;
            case 7:                                 /* switch 3 */
                if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 1) {
                    temp_f2 = -M2C_FIELD(arg0, f32 *, 0x15C);
                    temp_f1_18 = lbl_803877AC * ((lbl_803877A0 * temp_f2) + lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_18 / lbl_803877BC), temp_f1_18, temp_f2, lbl_803877A0, lbl_803877AC);
                } else {
                    temp_f2_2 = -M2C_FIELD(arg0, f32 *, 0x15C);
                    temp_f1_19 = lbl_803877AC * ((lbl_803877A0 * temp_f2_2) + lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_19 / lbl_803877BC), temp_f1_19, temp_f2_2, lbl_803877A0, lbl_803877AC);
                }
                break;
            case 8:                                 /* switch 3 */
                temp_f0 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1 = lbl_8038775C;
                if (temp_f0 > var_f1) {

                } else {
                    var_f1 = temp_f0;
                }
                temp_f1_20 = lbl_803877AC * (lbl_803877DC * var_f1);
                fn_8015D660((u32) (s32) (temp_f1_20 / lbl_803877BC), temp_f1_20, lbl_803877AC);
                break;
            case 9:                                 /* switch 3 */
                temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_2 = lbl_8038775C;
                if (temp_f0_2 > var_f1_2) {

                } else {
                    var_f1_2 = temp_f0_2;
                }
                temp_f1_21 = lbl_803877AC * (lbl_803877D8 * var_f1_2);
                fn_8015D660((u32) (s32) (temp_f1_21 / lbl_803877BC), temp_f1_21, lbl_803877AC);
                break;
            case 10:                                /* switch 3 */
                temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_3 = lbl_8038775C;
                if (temp_f0_3 > var_f1_3) {

                } else {
                    var_f1_3 = temp_f0_3;
                }
                temp_f1_22 = lbl_803877AC * (lbl_803877D8 * var_f1_3);
                fn_8015D660((u32) (s32) (temp_f1_22 / lbl_803877BC), temp_f1_22, lbl_803877AC);
                break;
            case 11:                                /* switch 3 */
                temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x15C);
                var_f1_4 = lbl_8038775C;
                if (temp_f0_4 > var_f1_4) {

                } else {
                    var_f1_4 = temp_f0_4;
                }
                temp_f1_23 = lbl_803877AC * (lbl_803877DC * var_f1_4);
                fn_8015D660((u32) (s32) (temp_f1_23 / lbl_803877BC), temp_f1_23, lbl_803877AC);
                break;
            }
        }
        fn_8015D25C(temp_r26_2);
        var_r30_2 += 1;
        var_r31_2 += 4;
        var_r28_2 += 4;
        var_r27_2 += 0x10;
    } while ((s32) var_r30_2 < 0xC);
}
