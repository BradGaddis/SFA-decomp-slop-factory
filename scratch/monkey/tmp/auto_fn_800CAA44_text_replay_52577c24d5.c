#include "types.h"
extern u32 saved_reg_r25;

M2C_UNK fn_800D5B94(u32 *, f32 *, f32 *);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern f32 lbl_803855D8;
extern f32 lbl_803855DC;
extern f32 lbl_803855E0;
extern f32 lbl_803855E4;
extern u32 lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;
extern const f32 lbl_8038938C;
extern const f32 lbl_803893A8;
extern const f32 lbl_803893AC;
extern const f32 lbl_803893B0;
extern f32 lbl_803893B4;
extern const f32 lbl_803893B8;
extern s32 lbl_8038B69C;

extern M2C_UNK unkspD;
extern M2C_UNK unkspE;
extern M2C_UNK unkspF;
u32 fn_800CAA44(u32 arg0, f32 farg0) {
    s32 sp98;
    f32 sp94;
    s32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    u32 sp74;
    u32 *sp70;                                      /* compiler-managed */
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    s32 spC;                                        /* compiler-managed */
    s32 sp8;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r4_5;
    u16 temp_r30;
    u16 temp_r30_2;
    u16 temp_r30_3;
    u32 *var_r3_10;
    u32 *var_r3_11;
    u32 *var_r3_12;
    u32 *var_r3_14;
    u32 *var_r3_16;
    u32 *var_r3_20;
    u32 *var_r3_22;
    u32 *var_r3_3;
    u32 *var_r3_6;
    u32 temp_r28;
    u32 temp_r28_2;
    u32 temp_r28_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r0;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r29;
    u32 var_r29_2;
    u32 var_r29_3;
    u32 var_r3;
    u32 var_r4;
    u32 var_r5_2;
    u8 var_r3_13;
    u8 var_r3_15;
    u8 var_r3_17;
    u8 var_r3_18;
    u8 var_r3_19;
    u8 var_r3_21;
    u8 var_r3_2;
    u8 var_r3_4;
    u8 var_r3_5;
    u8 var_r3_7;
    u8 var_r3_8;
    u8 var_r3_9;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5;

    sp70 = NULL;
    sp74 = -1U;
    if (arg0 != 0) {
        var_r4 = arg0;
    } else {
        var_r4 = (u32) &lbl_802D2700;
    }
    sp94 = M2C_FIELD(var_r4, f32 *, 4);
    sp90 = (int) ((int) ((int) (M2C_FIELD(var_r4, s32 *, 0))));
    sp98 = (int) ((int *)((int)((int *)((int *)((int *)((int *)((int *)(M2C_FIELD(var_r4, s32 *, 8)))))))));
    sp94 += farg0;
    if (&sp70 != NULL) {
        sp70 = NULL;
        sp74 = -1U;
    }
    temp_r28 = lbl_80386178;
    if (temp_r28 != 0) {
        temp_r30 = M2C_FIELD(&lbl_802D3FE0, u16 *, 0x34E);
        temp_ret = fn_8003D1D4((u32) &lbl_802B2900, temp_r28, -1U, 0x400U);
        temp_r3 = temp_ret;
        var_r29 = temp_r3;
        if (var_r29 == 0) {
            var_r29 = 0;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (temp_r30 * 4), temp_r28 + 0x58, temp_r28 + 0x38, 1U, M2C_BITWISE(f32, temp_ret));
            if ((u8) M2C_FIELD(var_r29, u8 *, 0x1D6) == 0) {
                if (var_r29 != 0) {
                    fn_800D65BC(var_r29);
                }
                var_r29 = 0;
            }
        }
        if (var_r29 != 0) {
            if (&sp70 != NULL) {
                sp70 = (unsigned int *) ((int)((unsigned int *)(var_r29)));
                if (var_r29 != 0) {
                    var_r0 = M2C_FIELD(var_r29, u32 *, 0);
                } else {
                    var_r0 = -1U;
                }
                sp74 = var_r0;
            }
            fn_800D56C4(var_r29);
            M2C_FIELD(var_r29, u32 *, 0x1AC) = (u32) lbl_80386178;
            temp_r3_2 = M2C_FIELD(var_r29, u32 *, 0x1AC);
            if (temp_r3_2 != 0) {
                var_r0_2 = M2C_FIELD(temp_r3_2, M2C_UNK *, 0);
            } else {
                var_r0_2 = -1;
            }
            M2C_FIELD(var_r29, s32 *, 0x1B0) = var_r0_2;
            fn_800D637C((void *) var_r29, &sp90);
            fn_800D631C((void *) var_r29, 0, 0);
            fn_800D624C((void *) var_r29, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r29, u8 *, 0x46) = (u8) (M2C_FIELD(var_r29, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34(var_r29, 0U);
            }
            fn_800D59A0((void *) var_r29, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(var_r29, u16 *, 0x44) = (u16) (M2C_FIELD(var_r29, u16 *, 0x44) | 0x100);
        }
    }
    var_r3_2 = 0;
    sp68 = (u32 *) sp70;
    sp6C = sp74;
    if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
        var_r3_2 = 1;
    }
    if (var_r3_2 != 0) {
        var_r4_2 = 0;
        sp78 = lbl_8038938C;
        sp7C = lbl_803893A8;
        sp80 = lbl_8038938C;
        sp84 = lbl_8038938C;
        sp88 = lbl_803893AC;
        sp8C = lbl_8038938C;
        if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
            var_r4_2 = 1;
        }
        if (var_r4_2 != 0) {
            var_r3_3 = sp68;
        } else {
            var_r3_3 = NULL;
        }
        fn_800D5B94(var_r3_3, &sp78, &sp84);
    }
    var_r3_4 = 0;
    sp60 = (u32 *) sp70;
    sp64 = sp74;
    if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
        var_r3_4 = 1;
    }
    if (var_r3_4 != 0) {
        var_r4_3 = 0;
        if ((sp60 != NULL) && ((u32) *sp60 == sp64)) {
            var_r4_3 = 1;
        }
        if (var_r4_3 != 0) {

        }
        fn_800D5B64(lbl_803855DC);
    }
    if ((u32) lbl_8038617C == 0U) {
        var_r3_5 = 0;
        sp58 = (u32 *) sp70;
        sp5C = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_5 = 1;
        }
        if (var_r3_5 != 0) {
            var_r4_4 = 0;
            if ((sp58 != NULL) && ((u32) *sp58 == sp5C)) {
                var_r4_4 = 1;
            }
            if (var_r4_4 != 0) {
                var_r3_6 = sp58;
            } else {
                var_r3_6 = NULL;
            }
            M2C_FIELD(var_r3_6, s16 *, 0x4A) = 4;
        }
    }
    var_r4_5 = 0x1A8;
    if ((u32) lbl_8038617C != 0U) {
        var_r4_5 = 0x1A9;
    }
    if (&sp70 != NULL) {
        sp70 = NULL;
        sp74 = -1U;
    }
    temp_r28_2 = lbl_80386178;
    if (temp_r28_2 != 0) {
        temp_r30_2 = *((u8 *)&lbl_802D3FE0 + (var_r4_5 * 2));
        temp_ret_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r28_2, -1U, 0x400U);
        temp_r3_3 = temp_ret_2;
        var_r29_2 = temp_r3_3;
        if (var_r29_2 == 0) {
            var_r29_2 = 0;
        } else {
            fn_800D664C(temp_r3_3, lbl_803862B4 + (temp_r30_2 * 4), temp_r28_2 + 0x58, temp_r28_2 + 0x38, 1U, M2C_BITWISE(f32, temp_ret_2));
            if ((u8) M2C_FIELD(var_r29_2, u8 *, 0x1D6) == 0) {
                if (var_r29_2 != 0) {
                    fn_800D65BC(var_r29_2);
                }
                var_r29_2 = 0;
            }
        }
        if (var_r29_2 != 0) {
            if (&(unsigned int *) sp70 != NULL) {
                sp70 = (unsigned int *) (var_r29_2);
                if (var_r29_2 != 0) {
                    var_r0_3 = M2C_FIELD(var_r29_2, u32 *, 0);
                } else {
                    var_r0_3 = -1U;
                }
                sp74 = var_r0_3;
            }
            fn_800D56C4(var_r29_2);
            M2C_FIELD(var_r29_2, u32 *, 0x1AC) = (u32) lbl_80386178;
            temp_r3_4 = M2C_FIELD(var_r29_2, u32 *, 0x1AC);
            if (temp_r3_4 != 0) {
                var_r0_4 = M2C_FIELD(temp_r3_4, M2C_UNK *, 0);
            } else {
                var_r0_4 = -1;
            }
            M2C_FIELD(var_r29_2, s32 *, 0x1B0) = var_r0_4;
            fn_800D637C((void *) var_r29_2, (void *) arg0);
            fn_800D631C((void *) var_r29_2, 0, 0);
            fn_800D624C((void *) var_r29_2, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r29_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r29_2, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34(var_r29_2, 0U);
            }
            fn_800D59A0((void *) var_r29_2, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(var_r29_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r29_2, u16 *, 0x44) | 0x100);
        }
    }
    var_r3_7 = 0;
    sp50 = (u32 *) sp70;
    var_f1 = lbl_803855D8 * lbl_803855E0;
    sp54 = sp74;
    if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
        var_r3_7 = 1;
    }
    if (var_r3_7 != 0) {
        if (var_f1 < lbl_8038938C) {
            var_f1 = lbl_8038938C;
        }
        var_r4_6 = 0;
        if ((sp50 != NULL) && ((u32) *sp50 == sp54)) {
            var_r4_6 = 1;
        }
        if (var_r4_6 != 0) {

        }
        fn_800D5B80(var_f1);
    }
    var_r3_8 = 0;
    sp48 = (u32 *) sp70;
    sp4C = sp74;
    if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
        var_r3_8 = 1;
    }
    if (var_r3_8 != 0) {
        var_r4_7 = 0;
        if ((sp48 != NULL) && ((u32) *sp48 == sp4C)) {
            var_r4_7 = 1;
        }
        if (var_r4_7 != 0) {

        }
        fn_800D5B64(lbl_803855E0);
    }
    var_r3_9 = 0;
    sp40 = (u32 *) sp70;
    sp44 = sp74;
    if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
        var_r3_9 = 1;
    }
    if (var_r3_9 != 0) {
        var_r4_8 = 0;
        if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
            var_r4_8 = 1;
        }
        if (var_r4_8 != 0) {
            var_r3_10 = sp40;
        } else {
            var_r3_10 = NULL;
        }
        if ((u16) **M2C_FIELD(var_r3_10, u16 ***, 0x38) == 0x2A5) {
            var_r4_9 = 0;
            if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
                var_r4_9 = 1;
            }
            if (var_r4_9 != 0) {
                var_r3_11 = sp40;
            } else {
                var_r3_11 = NULL;
            }
            if ((s32) M2C_FIELD(var_r3_11, u8 *, 0x1D6) > 0) {
                var_r4_10 = 0;
                if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
                    var_r4_10 = 1;
                }
                if (var_r4_10 != 0) {
                    var_r3_12 = sp40;
                } else {
                    var_r3_12 = NULL;
                }
                fn_800D8FC8(M2C_FIELD(var_r3_12, void **, 0x1D8), 0x1FBA, (s32) sp70);
            }
        }
    }
    if ((u32) lbl_8038617C != 0U) {
        var_r3_13 = 0;
        sp38 = (u32 *) sp70;
        sp3C = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_13 = 1;
        }
        if (var_r3_13 != 0) {
            var_r4_11 = 0;
            if ((sp38 != NULL) && ((u32) *sp38 == sp3C)) {
                var_r4_11 = 1;
            }
            if (var_r4_11 != 0) {
                var_r3_14 = sp38;
            } else {
                var_r3_14 = NULL;
            }
            fn_800D5810((u32) var_r3_14, 1U, lbl_803893B0);
        }
    }
    if ((u32) lbl_8038617C == 0U) {
        var_r3_15 = 0;
        sp30 = (u32 *) sp70;
        sp34 = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_15 = 1;
        }
        if (var_r3_15 != 0) {
            var_r4_12 = 0;
            if ((sp30 != NULL) && ((u32) *sp30 == sp34)) {
                var_r4_12 = 1;
            }
            if (var_r4_12 != 0) {
                var_r3_16 = sp30;
            } else {
                var_r3_16 = NULL;
            }
            M2C_FIELD(var_r3_16, s16 *, 0x4A) = 4;
        }
    }
    if ((u32) lbl_8038617C != 0U) {
        var_f31 = lbl_803893B4;
    } else {
        var_f31 = lbl_803893B8;
    }
    if (&sp70 != NULL) {
        sp70 = NULL;
        sp74 = -1U;
    }
    temp_r28_3 = lbl_80386178;
    if (temp_r28_3 != 0) {
        temp_r30_3 = M2C_FIELD(&lbl_802D3FE0, u16 *, 0x53A);
        temp_ret_3 = fn_8003D1D4((u32) &lbl_802B2900, temp_r28_3, -1U, 0x400U);
        temp_r3_5 = temp_ret_3;
        var_r29_3 = temp_r3_5;
        if (var_r29_3 == 0) {
            var_r29_3 = 0;
        } else {
            fn_800D664C(temp_r3_5, lbl_803862B4 + (temp_r30_3 * 4), temp_r28_3 + 0x58, temp_r28_3 + 0x38, 1U, M2C_BITWISE(f32, temp_ret_3));
            if ((u8) M2C_FIELD(var_r29_3, u8 *, 0x1D6) == 0) {
                if (var_r29_3 != 0) {
                    fn_800D65BC(var_r29_3);
                }
                var_r29_3 = 0;
            }
        }
        if (var_r29_3 != 0) {
            if (&(unsigned int *) sp70 != NULL) {
                sp70 = (unsigned int *) (var_r29_3);
                if (var_r29_3 != 0) {
                    var_r0_5 = M2C_FIELD(var_r29_3, u32 *, 0);
                } else {
                    var_r0_5 = -1U;
                }
                sp74 = var_r0_5;
            }
            fn_800D56C4(var_r29_3);
            M2C_FIELD(var_r29_3, u32 *, 0x1AC) = (u32) lbl_80386178;
            temp_r3_6 = M2C_FIELD(var_r29_3, u32 *, 0x1AC);
            if (temp_r3_6 != 0) {
                var_r0_6 = M2C_FIELD(temp_r3_6, M2C_UNK *, 0);
            } else {
                var_r0_6 = -1;
            }
            M2C_FIELD(var_r29_3, s32 *, 0x1B0) = var_r0_6;
            fn_800D637C((void *) var_r29_3, (void *) arg0);
            fn_800D631C((void *) var_r29_3, 0, 0);
            fn_800D624C((void *) var_r29_3, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r29_3, u8 *, 0x46) = (u8) (M2C_FIELD(var_r29_3, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34(var_r29_3, 0U);
            }
            fn_800D59A0((void *) var_r29_3, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(var_r29_3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r29_3, u16 *, 0x44) | 0x100);
        }
    }
    var_r3 = (unsigned int) (sp70);
    var_r4_13 = 0;
    if (var_r3 != 0) {
        var_r3 = M2C_FIELD(var_r3, M2C_UNK *, 0);
        if (var_r3 == sp74) {
            var_r4_13 = 1;
        }
    }
    if (var_r4_13 != 0) {
        var_r3_17 = 0;
        sp28 = (u32 *) sp70;
        var_f1_2 = var_f31 * (lbl_803855D8 * lbl_803855E4);
        sp2C = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_17 = 1;
        }
        if (var_r3_17 != 0) {
            if (var_f1_2 < lbl_8038938C) {
                var_f1_2 = lbl_8038938C;
            }
            var_r4_14 = 0;
            if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                var_r4_14 = 1;
            }
            if (var_r4_14 != 0) {

            }
            fn_800D5B80(var_f1_2);
        }
        var_r3_18 = 0;
        sp20 = (u32 *) sp70;
        sp24 = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_18 = 1;
        }
        if (var_r3_18 != 0) {
            var_r4_15 = 0;
            if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                var_r4_15 = 1;
            }
            if (var_r4_15 != 0) {

            }
            fn_800D5B64(lbl_803855E4 * var_f31);
        }
        spC = lbl_8038B69C;
        spC = 0x1E;
        var_r3_19 = 0;
        unkspD = 0x32;
        unkspE = 0xFF;
        unkspF = 0x64;
        sp10 = (u32 *) sp70;
        sp14 = sp74;
        if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
            var_r3_19 = 1;
        }
        if (var_r3_19 != 0) {
            var_r5 = 0;
            sp8 = (s32) spC;
            if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                var_r5 = 1;
            }
            if (var_r5 != 0) {
                var_r3_20 = sp10;
            } else {
                var_r3_20 = NULL;
            }
            fn_800D5908((u32) var_r3_20, (u32) &sp8, -1U);
        }
        if ((u32) lbl_8038617C == 0U) {
            var_r3_21 = 0;
            sp18 = (u32 *) sp70;
            sp1C = sp74;
            if ((sp70 != 0) && ((u32) *sp70 == sp74)) {
                var_r3_21 = 1;
            }
            if (var_r3_21 != 0) {
                var_r4_16 = 0;
                if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                    var_r4_16 = 1;
                }
                if (var_r4_16 != 0) {
                    var_r3_22 = sp18;
                } else {
                    var_r3_22 = NULL;
                }
                M2C_FIELD(var_r3_22, s16 *, 0x4A) = 4;
            }
        }
        var_r5_2 = (unsigned int) (sp70);
        var_r4_17 = 0;
        if ((var_r5_2 != 0) && ((u32) M2C_FIELD(var_r5_2, M2C_UNK *, 0) == sp74)) {
            var_r4_17 = 1;
        }
        if (var_r4_17 != 0) {

        } else {
            var_r5_2 = 0;
        }
        var_r3 = M2C_FIELD(var_r5_2, u32 *, 0x1D8);
        M2C_FIELD(var_r3, s32 *, 0x1C) = 1;
        M2C_FIELD(var_r3, s32 *, 0x10) = 1;
    }
    return var_r3;
}
