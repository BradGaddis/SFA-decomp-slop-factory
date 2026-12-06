#include "types.h"

__declspec(section ".data") extern s16 lbl_80227558;
__declspec(section ".data") extern s16 lbl_80227618;
extern f32 lbl_8038775C;
extern f32 lbl_80387780;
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
extern const f32 lbl_803877D0;
extern const f32 lbl_803877D4;
extern const f32 lbl_803877D8;
extern const f32 lbl_803877DC;

    extern u8 jumptable_80227928[];
    extern u8 jumptable_80227958[];
extern f32 fn_8003C180();
extern f32 fn_8015F068();
extern M2C_UNK fn_8015D840(f32, f32, f32);
extern M2C_UNK fn_8015D8DC(f32, f32, f32);
void fn_80049B98(u8 *arg0) {
    u8 *self = arg0;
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
    s16 temp_r3;
    s16 temp_r3_2;
    s32 var_r28;
    s32 var_r28_2;
    u32 temp_r27;
    u32 temp_r28;
    u32 temp_r31;
    u32 var_r30;
    u32 var_r30_2;
    u32 var_r3;
    u8 temp_r0;
    u8 *temp_r26;
    u8 *temp_r26_2;
    u8 *temp_r30;

    temp_r30 = self + 0x40;
    if (((u8) *( u8*)((u8 *)(self) + 0xB0) >> 7U) & 1) {
        fn_8015D214(*( s32*)((u8 *)(arg0) + 0x10) + 0x40);
    } else {
        fn_8015D1C4();
    }
    fn_8015D840(*( f32*)((u8 *)(temp_r30) + 0x40), *( f32*)((u8 *)(temp_r30) + 0x44), *( f32*)((u8 *)(temp_r30) + 0x48));
    temp_r28 = *( s32*)((u8 *)(temp_r30) + 0x50) + (s32) (lbl_803877AC * (*( f32*)((u8 *)(self) + 0x200) * (lbl_803877B0 * fn_8015F068((s32) *( s16*)((u8 *)(self) + 0x1E4)))));
    temp_r31 = *( s32*)((u8 *)(temp_r30) + 0x54) + (s32) (lbl_803877AC * (*( f32*)((u8 *)(self) + 0x200) * (lbl_803877B0 * fn_8015F068((s32) *( s16*)((u8 *)(self) + 0x1E6)))));
    temp_r27 = (s32) (lbl_803877AC * (*( f32*)((u8 *)(self) + 0x200) * (lbl_803877B4 * fn_8015F068((s32) *( s16*)((u8 *)(self) + 0x1E8))))) + *( s32*)((u8 *)(temp_r30) + 0x58) + *( s16*)((u8 *)(self) + 0x1F0) + *( s32*)((u8 *)(self) + 0x1FC);
    temp_r0 = *( u8*)((u8 *)(temp_r30) + 0x6C);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        fn_8015D2A4(temp_r28);
        fn_8015D484(temp_r31);
        fn_8015D660(temp_r27);
        break;
    case 1:                                         /* switch 1 */
        fn_8015D2A4(temp_r28);
        fn_8015D660(temp_r27);
        fn_8015D484(temp_r31);
        break;
    case 2:                                         /* switch 1 */
        fn_8015D484(temp_r31);
        fn_8015D2A4(temp_r28);
        fn_8015D660(temp_r27);
        break;
    case 3:                                         /* switch 1 */
        fn_8015D484(temp_r31);
        fn_8015D660(temp_r27);
        fn_8015D2A4(temp_r28);
        break;
    case 4:                                         /* switch 1 */
        fn_8015D660(temp_r27);
        fn_8015D2A4(temp_r28);
        fn_8015D484(temp_r31);
        break;
    case 5:                                         /* switch 1 */
        fn_8015D660(temp_r27);
        fn_8015D484(temp_r31);
        fn_8015D2A4(temp_r28);
        break;
    }
    fn_8015D8DC(*( f32*)((u8 *)(temp_r30) + 0x5C), *( f32*)((u8 *)(temp_r30) + 0x60), *( f32*)((u8 *)(temp_r30) + 0x64));
    fn_8015D25C(temp_r30);
    if ((u8) *( u8*)((u8 *)(self) + 0x154) == 2) {
        var_r30 = 0U;
        var_r28 = 0;
        do {
            temp_r3 = *(s16 *)((u8 *) &lbl_80227618 + var_r30 * 0x10);
            if (temp_r3 < 0) {
                fn_8015D214(self + 0x40);
            } else {
                fn_8015D214(*( M2C_UNK*)((u8 *)(self) + 0x168 + (temp_r3 * 4)));
            }
            temp_r26 = *( void**)((u8 *)((u8 *) self + var_r30 * 4) + 0x168);
            fn_8015D840(*( f32*)((u8 *)(temp_r26) + 0x40), *( f32*)((u8 *)(temp_r26) + 0x44), *( f32*)((u8 *)(temp_r26) + 0x48));
            switch (var_r30) {
                case 0:                             /* switch 2 */
                    temp_f1 = lbl_803877AC * (lbl_803877B8 * *( f32*)((u8 *)(self) + 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1 / lbl_803877BC), temp_f1, lbl_803877AC);
                    break;
                case 1:                             /* switch 2 */
                    temp_f1_2 = lbl_803877AC * (lbl_803877C0 * *( f32*)((u8 *)(self) + 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1_2 / lbl_803877BC), temp_f1_2, lbl_803877AC);
                    fn_8015D660(0x1AAAU);
                    break;
                case 2:                             /* switch 2 */
                    temp_f1_3 = lbl_803877AC * (lbl_803877C0 * *( f32*)((u8 *)(self) + 0x15C));
                    fn_8015D2A4((u32) (s32) (temp_f1_3 / lbl_803877BC), temp_f1_3, lbl_803877AC);
                    fn_8015D660(-0x1AAAU);
                    break;
                case 3:                             /* switch 2 */
                    if ((u8) *( u8*)((u8 *)(self) + 0x101) == 2) {
                        fn_8015D660(0U);
                    } else {
                        fn_8015D660(0xE38U);
                    }
                    break;
                case 4:                             /* switch 2 */
                    temp_f3 = *( f32*)((u8 *)(self) + 0x15C);
                    if (temp_f3 >= lbl_8038775C) {
                        temp_f1_4 = lbl_803877AC * ((lbl_80387780 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_4 / lbl_803877BC), temp_f1_4, lbl_803877AC);
                    } else {
                        temp_f1_5 = lbl_803877AC * ((lbl_803877C8 * temp_f3) - lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_5 / lbl_803877BC), temp_f1_5, lbl_803877AC);
                    }
                    break;
                case 5:                             /* switch 2 */
                    if ((u8) *( u8*)((u8 *)(self) + 0x101) == 2) {
                        fn_8015D660(0U);
                    } else {
                        fn_8015D660(-0xE38U);
                    }
                    break;
                case 6:                             /* switch 2 */
                    temp_f3_2 = *( f32*)((u8 *)(self) + 0x15C);
                    if (temp_f3_2 >= lbl_8038775C) {
                        temp_f1_6 = lbl_803877AC * ((lbl_803877CC * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_6 / lbl_803877BC), temp_f1_6, lbl_803877AC);
                    } else {
                        temp_f1_7 = lbl_803877AC * ((lbl_803877A0 * temp_f3_2) + lbl_803877C4);
                        fn_8015D660((u32) (s32) (temp_f1_7 / lbl_803877BC), temp_f1_7, lbl_803877AC);
                    }
                    break;
                case 7:                             /* switch 2 */
                    temp_f1_8 = lbl_803877AC * (lbl_803877C8 * *( f32*)((u8 *)(self) + 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_8 / lbl_803877BC), temp_f1_8, lbl_803877AC);
                    break;
                case 8:                             /* switch 2 */
                    temp_f1_9 = lbl_803877AC * fn_8003C180(0, lbl_803877C8 * *( f32*)((u8 *)(self) + 0x15C) + lbl_803877D0, lbl_803877A0, *( f32*)((u8 *)(self) + 0x204));
                    fn_8015D484((u32) (s32) (temp_f1_9 / lbl_803877BC), temp_f1_9, lbl_803877AC);
                    break;
                case 9:                             /* switch 2 */
                    temp_f1_10 = lbl_803877AC * (lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C));
                    fn_8015D484((u32) (s32) (temp_f1_10 / lbl_803877BC), temp_f1_10, lbl_803877AC);
                    break;
                case 10:                            /* switch 2 */
                    temp_f1_11 = lbl_803877AC * fn_8003C180(0, lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C) - lbl_803877D0, lbl_803877C8, *( f32*)((u8 *)(self) + 0x204));
                    fn_8015D484((u32) (s32) (temp_f1_11 / lbl_803877BC), temp_f1_11, lbl_803877AC);
                    break;
            }
            fn_8015D25C(temp_r26);
            var_r30 += 1;
            var_r28 += 4;
        } while ((s32) var_r30 < 0xC);
        return;
    }
    var_r30_2 = 0U;
    var_r28_2 = 0;
    do {
        temp_r3_2 = *(s16 *)((u8 *) &lbl_80227558 + var_r30_2 * 0x10);
        if (temp_r3_2 < 0) {
            fn_8015D214(self + 0x40);
        } else {
            fn_8015D214(*( M2C_UNK*)((u8 *)(self) + 0x168 + (temp_r3_2 * 4)));
        }
        temp_r26_2 = *( void**)((u8 *)((u8 *) self + var_r30_2 * 4) + 0x168);
        fn_8015D840(*( f32*)((u8 *)(temp_r26_2) + 0x40), *( f32*)((u8 *)(temp_r26_2) + 0x44), *( f32*)((u8 *)(temp_r26_2) + 0x48));
        switch (var_r30_2) {
            case 0:                                 /* switch 3 */
                temp_f1_12 = lbl_803877AC * (lbl_803877C8 * *( f32*)((u8 *)(self) + 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_12 / lbl_803877BC), temp_f1_12, lbl_803877AC);
                break;
            case 1:                                 /* switch 3 */
                temp_f1_13 = lbl_803877AC * (lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_13 / lbl_803877BC), temp_f1_13, lbl_803877AC);
                fn_8015D660(0xE38U);
                break;
            case 2:                                 /* switch 3 */
                temp_f1_14 = lbl_803877AC * (lbl_803877C8 * *( f32*)((u8 *)(self) + 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_14 / lbl_803877BC), temp_f1_14, lbl_803877AC);
                break;
            case 3:                                 /* switch 3 */
                temp_f1_15 = lbl_803877AC * (lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C));
                fn_8015D2A4((u32) (s32) (temp_f1_15 / lbl_803877BC), temp_f1_15, lbl_803877AC);
                fn_8015D660(-0xE38U);
                break;
            case 4:                                 /* switch 3 */
                if ((u8) *( u8*)((u8 *)(self) + 0x101) != 2) {
                    if ((u8) *( u8*)((u8 *)(self) + 0x154) == 1) {
                        fn_8015D660(0x71CU);
                    } else {
                        fn_8015D660(-0x71CU);
                    }
                }
                break;
            case 5:                                 /* switch 3 */
                if ((u8) *( u8*)((u8 *)(self) + 0x101) != 2) {
                    if ((u8) *( u8*)((u8 *)(self) + 0x154) == 1) {
                        fn_8015D660(-0x71CU);
                    } else {
                        fn_8015D660(0x71CU);
                    }
                }
                break;
            case 6:                                 /* switch 3 */
                if ((u8) *( u8*)((u8 *)(self) + 0x154) == 1) {
                    temp_f1_16 = lbl_803877AC * ((lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C)) - lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_16 / lbl_803877BC), temp_f1_16, lbl_803877A0, lbl_803877AC);
                } else {
                    temp_f1_17 = lbl_803877AC * ((lbl_803877A0 * *( f32*)((u8 *)(self) + 0x15C)) - lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_17 / lbl_803877BC), temp_f1_17, lbl_803877A0, lbl_803877AC);
                }
                break;
            case 7:                                 /* switch 3 */
                if ((u8) *( u8*)((u8 *)(self) + 0x154) == 1) {
                    temp_f2 = -*( f32*)((u8 *)(self) + 0x15C);
                    temp_f1_18 = lbl_803877AC * ((lbl_803877A0 * temp_f2) + lbl_803877D4);
                    fn_8015D484((u32) (s32) (temp_f1_18 / lbl_803877BC), temp_f1_18, temp_f2, lbl_803877A0, lbl_803877AC);
                } else {
                    temp_f2_2 = -*( f32*)((u8 *)(self) + 0x15C);
                    temp_f1_19 = lbl_803877AC * ((lbl_803877A0 * temp_f2_2) + lbl_803877D8);
                    fn_8015D484((u32) (s32) (temp_f1_19 / lbl_803877BC), temp_f1_19, temp_f2_2, lbl_803877A0, lbl_803877AC);
                }
                break;
            case 8:                                 /* switch 3 */
                temp_f0 = *( f32*)((u8 *)(self) + 0x15C);
                var_f1 = (temp_f0 > lbl_8038775C) ? lbl_8038775C : temp_f0;
                temp_f1_20 = lbl_803877AC * (lbl_803877DC * var_f1);
                fn_8015D660((u32) (s32) (temp_f1_20 / lbl_803877BC), temp_f1_20, lbl_803877AC);
                break;
            case 9:                                 /* switch 3 */
                temp_f0_2 = *( f32*)((u8 *)(self) + 0x15C);
                var_f1_2 = (temp_f0_2 > lbl_8038775C) ? lbl_8038775C : temp_f0_2;
                temp_f1_21 = lbl_803877AC * (lbl_803877D8 * var_f1_2);
                fn_8015D660((u32) (s32) (temp_f1_21 / lbl_803877BC), temp_f1_21, lbl_803877AC);
                break;
            case 10:                                /* switch 3 */
                temp_f0_3 = *( f32*)((u8 *)(self) + 0x15C);
                var_f1_3 = (temp_f0_3 > lbl_8038775C) ? lbl_8038775C : temp_f0_3;
                temp_f1_22 = lbl_803877AC * (lbl_803877D8 * var_f1_3);
                fn_8015D660((u32) (s32) (temp_f1_22 / lbl_803877BC), temp_f1_22, lbl_803877AC);
                break;
            case 11:                                /* switch 3 */
                temp_f0_4 = *( f32*)((u8 *)(self) + 0x15C);
                var_f1_4 = (temp_f0_4 > lbl_8038775C) ? lbl_8038775C : temp_f0_4;
                temp_f1_23 = lbl_803877AC * (lbl_803877DC * var_f1_4);
                fn_8015D660((u32) (s32) (temp_f1_23 / lbl_803877BC), temp_f1_23, lbl_803877AC);
                break;
            }
        fn_8015D25C(temp_r26_2);
        var_r30_2 += 1;
        var_r28_2 += 4;
    } while ((s32) var_r30_2 < 0xC);
}
