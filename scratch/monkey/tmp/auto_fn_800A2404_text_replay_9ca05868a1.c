#include "types.h"

M2C_UNK fn_8015D214(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80225830;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80386000;
extern s32 lbl_80386004;
extern u8 *lbl_80386018;
extern const f32 lbl_80388BC0;
extern const f32 lbl_80388BC8;
extern const f32 lbl_80388BD0;
extern f32 lbl_80388BE0;
extern f32 lbl_80388BE4;
extern const f32 lbl_80388BE8;
extern const f32 lbl_80388BEC;
extern const f32 lbl_80388BF0;
extern const f32 lbl_80388BF4;
extern f32 lbl_80388BF8;
extern f32 lbl_80388BFC;
extern f32 lbl_80388C00;
extern const f32 lbl_80388C04;

u32 fn_800A2404(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp90;
    f32 sp78;
    s32 sp74;
    s32 sp70;
    f32 sp6C;
    s32 sp68;
    f32 sp58;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    s32 sp30;
    f32 sp20;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 var_r28;
    s32 var_r7;
    u32 *var_r31_2;
    u32 *var_r4_2;
    u32 *var_r4_3;
    u32 temp_r26;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_ctr_2;
    u32 var_r0;
    u32 var_r29;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    u8 var_ctr;
    u8 var_r3_2;
    u8 var_r5;
    void *temp_r28;
    void *temp_r4;
    void *temp_r4_2;
    u8 *var_r4;
    u8 *var_r6;

    u32 sp60;
    u32 sp50;
    u32 sp54;
    u32 sp28;
    u32 sp18;
    u32 sp1C;
    u32 saved_reg_r28;
    u32 sp5C;
    u32 sp24;
    u32 sp98;
    u32 sp80;
    u32 sp94;
    u32 sp7C;
    var_r28 = saved_reg_r28;
    var_r3 = arg0;
    temp_r26 = var_r3;
    var_r31 = 0U;
    var_r30 = 0U;
    var_r29 = 0;
    if ((void *) lbl_80386018 != NULL) {
        temp_r3 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4;
        if (temp_r3 != 0) {
            return temp_r3;
        }
        if ((s32) arg1 != 2) {
            goto block_6;
        }
        var_r3 = (u32) M2C_FIELD(temp_r26, u8 *, 0x100);
        if (var_r3 != 2) {
block_6:
            if ((s32) arg2 < 4) {
                var_r6 = lbl_80386018;
                var_r7 = 0;
                var_r3_2 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
                var_ctr = var_r3_2;
                if ((s32) var_r3_2 > 0) {
loop_8:
                    if (((u32) M2C_FIELD(var_r6, u32 *, 0xD0) == arg2) || (var_r3_2 = (u8) M2C_FIELD(var_r6, s32 *, 0xC0), ((var_r3_2 == 0) != 0))) {
                        var_r28 = var_r7;
                        var_r3_2 = (u8) (lbl_80386018 + (var_r7 * 4));
                        M2C_FIELD(var_r3_2, u32 *, 0xD0) = arg2;
                    } else {
                        var_r6 += 4;
                        var_r7 += 1;
                        var_ctr -= 1;
                        if (var_ctr != 0) {
                            goto loop_8;
                        }
                    }
                }
                if (var_r7 >= (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) {
                    return (u32) var_r3_2;
                }
                goto block_20;
            }
            var_r5 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
            var_r3 = 4 - var_r5;
            var_r4 = lbl_80386018 + (var_r5 * 4);
            var_ctr_2 = var_r3;
            if ((s32) var_r5 < 4) {
loop_15:
                if (((u32) M2C_FIELD(var_r4, u32 *, 0xD0) == (u32) M2C_ERROR(/* Read from unset register $r6 */)) || (var_r3 = M2C_FIELD(var_r4, u32 *, 0xC0), ((var_r3 == 0) != 0))) {
                    var_r28 = (s32) var_r5;
                    var_r3 = (u32) (lbl_80386018 + (var_r5 * 4));
                    M2C_FIELD(var_r3, s32 *, 0xD0) = (s32) M2C_ERROR(/* Read from unset register $r6 */);
                } else {
                    var_r4 += 4;
                    var_r5 += 1;
                    var_ctr_2 -= 1;
                    if (var_ctr_2 != 0) {
                        goto loop_15;
                    }
                }
            }
            if ((s32) var_r5 < 4) {
block_20:
                temp_ret = fn_80016560(4U, 0U, -0x100U);
                var_f1 = M2C_BITWISE(f32, temp_ret);
                var_r3 = temp_ret;
                if ((s32) arg1 != 1) {
                    var_r31 = 1U;
                    goto block_29;
                }
                var_r4_2 = M2C_FIELD(temp_r26, u32 **, 0xC0);
                if ((var_r4_2 != NULL) && (var_r3 = *var_r4_2, ((var_r3 == (u32) M2C_FIELD(temp_r26, u32 *, 0xC4)) != 0))) {

                } else {
                    var_r4_2 = NULL;
                }
                if (var_r4_2 != NULL) {
                    if ((s32) M2C_FIELD(temp_r26, s32 *, 0xC8) == 0) {
                        var_r31 = 1U;
                    }
block_29:
                    if (var_r31 != 0U) {
                        fn_801966C4(var_r28 + 0x10100010);
                        fn_801966B8(0, 0);
                        temp_ret_2 = fn_80176098(lbl_80388BC0, lbl_80388BC0, lbl_80388BC0, lbl_80388BC0);
                        temp_ret_3 = fn_80176218(3U, (u32) (u64) temp_ret_2, M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_3);
                        var_r3 = temp_ret_3;
                    }
                    switch ((s32) arg1) {           /* irregular */
                    case 0:
                        var_r3 = fn_800A33BC(temp_r26, (u32) var_r28, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                        var_r29 = var_r3;
                        break;
                    case 1:
                        var_r31_2 = M2C_FIELD(temp_r26, u32 **, 0xC0);
                        if ((var_r31_2 != NULL) && (var_r3 = *var_r31_2, ((var_r3 == (u32) M2C_FIELD(temp_r26, u32 *, 0xC4)) != 0))) {

                        } else {
                            var_r31_2 = NULL;
                        }
                        if (var_r31_2 == NULL) {
                            var_r0 = 0;
                        } else {
                            M2C_FIELD((lbl_80386018 + (var_r28 * 4)), s32 *, 0xC0) = 1;
                            fn_8008C92C((u32) (var_r31_2 + 0x80), (u32) &sp90, (u32) &sp4C, (u32) &sp58, temp_r26, 0x40U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                            var_f1_2 = -(((sp60 + (sp58 + sp5C)) * lbl_80388BD0) - (sp98 + (sp94 + sp90))) / lbl_80388BE0;
                            if (var_f1_2 < lbl_80388BC0) {
                                var_f1_2 = lbl_80388BC0;
                            }
                            M2C_FIELD(lbl_80386018, f32 *, 0x44) = var_f1_2;
                            fn_8015D1C4();
                            fn_8017703C(lbl_80388BC8, lbl_80388BC8, (f32) lbl_80386000 - lbl_80388BE4, (f32) lbl_80386004 - lbl_80388BE4, lbl_80388BC0, lbl_80388BC8);
                            fn_8018079C(lbl_80388BE8, lbl_80388BEC, lbl_80388BE8, lbl_80388BEC, lbl_80388BC8, lbl_80388BF0);
                            temp_r29 = var_r28 * 0xC;
                            M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x90) = (f32) M2C_FIELD(var_r31_2, f32 *, 0x80);
                            M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x94) = (f32) (lbl_80388BF4 + M2C_FIELD(var_r31_2, f32 *, 0x84));
                            M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x98) = (f32) M2C_FIELD(var_r31_2, f32 *, 0x88);
                            temp_r4 = lbl_80386018 + temp_r29;
                            sp40 = -((lbl_80388BF8 * sp4C) - M2C_FIELD(temp_r4, f32 *, 0x90));
                            sp44 = -((lbl_80388BF8 * sp50) - M2C_FIELD(temp_r4, f32 *, 0x94));
                            sp48 = -((lbl_80388BF8 * sp54) - M2C_FIELD(temp_r4, f32 *, 0x98));
                            fn_801969D8((u32) var_r28, (u32) temp_r4);
                            fn_80196A5C((u32) var_r28, (u32) (u64) fn_80196B20(var_r28, var_r28 + 0x10100010), lbl_80388BE8, lbl_80388BEC, lbl_80388BEC, lbl_80388BE8, lbl_80388BC8, lbl_80388BF0, M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            if (((f32) fabs(sp4C) < lbl_80388BFC) && ((f32) fabs(sp54) < lbl_80388BFC)) {
                                (void *) fn_801800C4((u32) &sp40, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x80));
                                fn_80196A1C(var_r28, (s32) &sp40, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x80));
                            } else {
                                (void *) fn_801800C4((u32) &sp40, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x70));
                                (void *) (void *) fn_80196A1C(var_r28, (s32) &sp40, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x70));
                            }
                            (u8 *) fn_8015D214((u8 *) temp_r26 + 0x40);
                            sp68 = M2C_FIELD(lbl_80386018, s32 *, 0x40);
                            sp6C = M2C_FIELD(lbl_80386018, f32 *, 0x44);
                            sp70 = M2C_FIELD(lbl_80386018, s32 *, 0x48);
                            sp74 = M2C_FIELD(lbl_80386018, s32 *, 0x4C);
                            var_r3 = fn_80162378((u32) M2C_FIELD(((u8 *)&lbl_80225830 + (M2C_FIELD(temp_r26, s32 *, 0xC8) * 2)), s16 *, 0x1A), (u32) &sp68);
                            var_r0 = 1;
                        }
                        var_r29 = var_r0;
                        break;
                    case 2:
                        var_r3 = fn_800A3098(temp_r26, (u32) var_r28, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                        var_r29 = var_r3;
                        break;
                    case 3:
                        M2C_FIELD((lbl_80386018 + (var_r28 * 4)), s32 *, 0xC0) = 1;
                        fn_8008C92C(temp_r26 + 0x80, (u32) &sp78, (u32) &sp14, (u32) &sp20, 0U, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                        var_f1_3 = -(((sp28 + (sp20 + sp24)) * lbl_80388BD0) - (sp80 + (sp78 + sp7C))) / lbl_80388BE0;
                        if (var_f1_3 < lbl_80388BC0) {
                            var_f1_3 = lbl_80388BC0;
                        }
                        M2C_FIELD(lbl_80386018, f32 *, 0x44) = var_f1_3;
                        fn_8015D1C4();
                        fn_8017703C(lbl_80388BC8, lbl_80388BC8, (f32) lbl_80386000 - lbl_80388BE4, (f32) lbl_80386004 - lbl_80388BE4, lbl_80388BC0, lbl_80388BC8);
                        fn_8018079C(lbl_80388C00, lbl_80388C04, lbl_80388C00, lbl_80388C04, lbl_80388BC8, lbl_80388BF0);
                        temp_r29_2 = var_r28 * 0xC;
                        M2C_FIELD((lbl_80386018 + temp_r29_2), f32 *, 0x90) = (f32) M2C_FIELD(temp_r26, f32 *, 0x80);
                        M2C_FIELD((lbl_80386018 + temp_r29_2), f32 *, 0x94) = (f32) M2C_FIELD(temp_r26, f32 *, 0x84);
                        temp_r4_2 = lbl_80386018 + temp_r29_2;
                        M2C_FIELD(temp_r4_2, f32 *, 0x98) = (f32) M2C_FIELD(temp_r26, f32 *, 0x88);
                        sp8 = -((lbl_80388BF8 * sp14) - M2C_FIELD(temp_r26, f32 *, 0x80));
                        spC = -((lbl_80388BF8 * sp18) - M2C_FIELD(temp_r26, f32 *, 0x84));
                        sp10 = -((lbl_80388BF8 * sp1C) - M2C_FIELD(temp_r26, f32 *, 0x88));
                        fn_801969D8((u32) var_r28, (u32) temp_r4_2);
                        fn_80196A5C((u32) var_r28, (u32) (u64) fn_80196B20(var_r28, var_r28 + 0x10100010), lbl_80388C00, lbl_80388C04, lbl_80388C04, lbl_80388C00, lbl_80388BC8, lbl_80388BF0, M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        if (((f32) fabs(sp14) < lbl_80388BFC) && ((f32) fabs(sp1C) < lbl_80388BFC)) {
                            fn_801800C4((u32) &sp8, (u32) (lbl_80386018 + (temp_r29_2 + 0x90)), (u32) (lbl_80386018 + 0x80));
                            fn_80196A1C(var_r28, (s32) &sp8, (s32) (lbl_80386018 + (temp_r29_2 + 0x90)), (s32) (lbl_80386018 + 0x80));
                        } else {
                            (void *) fn_801800C4((u32) &sp8, (u32) (lbl_80386018 + (temp_r29_2 + 0x90)), (u32) (lbl_80386018 + 0x70));
                            (void *) (void *) fn_80196A1C(var_r28, (s32) &sp8, (s32) (lbl_80386018 + (temp_r29_2 + 0x90)), (s32) (lbl_80386018 + 0x70));
                        }
                        temp_r28 = (void *) (temp_r26 + 0x40);
                        fn_8015D214(temp_r28);
                        sp30 = M2C_FIELD(lbl_80386018, s32 *, 0x40);
                        sp34 = M2C_FIELD(lbl_80386018, f32 *, 0x44);
                        sp38 = M2C_FIELD(lbl_80386018, s32 *, 0x48);
                        sp3C = M2C_FIELD(lbl_80386018, s32 *, 0x4C);
                        var_r3 = fn_80162378(M2C_FIELD(temp_r28, u32 *, 0x68), (u32) &sp30);
                        var_r29 = 1;
                        break;
                    }
                    if ((s32) arg1 != 1) {
                        var_r30 = 1U;
                        goto block_70;
                    }
                    var_r4_3 = M2C_FIELD(temp_r26, u32 **, 0xC0);
                    if ((var_r4_3 != NULL) && (var_r3 = *var_r4_3, ((var_r3 == (u32) M2C_FIELD(temp_r26, u32 *, 0xC4)) != 0))) {

                    } else {
                        var_r4_3 = NULL;
                    }
                    if (var_r4_3 != NULL) {
                        if ((s32) M2C_FIELD(temp_r26, s32 *, 0xC8) == 0xC) {
                            var_r30 = 1U;
                        }
block_70:
                        if (var_r30 != 0U) {
                            fn_80177900(0x10002U);
                            fn_80196720();
                            fn_80177900(0x10002U);
                            if ((s32) var_r29 != 0) {
                                M2C_FIELD(lbl_80386018, s32 *, 0x38) = (s32) (M2C_FIELD(lbl_80386018, s32 *, 0x38) + 1);
                            }
                        }
                        var_r3 = fn_80016388(4U, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
            }
            /* Duplicate return node #74. Try simplifying control flow for better match */
                }
        /* Duplicate return node #74. Try simplifying control flow for better match */
        }
}
