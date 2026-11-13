#include "types.h"
extern u32 saved_reg_lr;

u64 fn_8015D214(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227558;
__declspec(section ".data") extern M2C_UNK lbl_80227618;
extern void *lbl_80385B10;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387768;
extern const f32 lbl_80387770;
extern f32 lbl_80387784;
extern f32 lbl_803877A0;
extern const f32 lbl_803877A4;
extern const f32 lbl_803877A8;

void fn_800493AC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    u32 sp20;
    s32 sp1C;
    u32 sp18;
    f32 sp10;
    f32 sp8;
    M2C_UNK *var_r0;
    M2C_UNK *var_r29_2;
    f32 *var_r28;
    f32 *var_r29;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    f32 var_f3;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r27_2;
    u32 *var_r27;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r28_2;
    u32 var_r30;
    void *temp_r31;
    u8 var_r25;

    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 sp14;
    u32 spC;
    var_f28 = saved_reg_f28;
    var_f29 = saved_reg_f29;
    var_f1 = farg0;
    temp_f27 = var_f1;
    if (((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) && (temp_f27 > lbl_8038775C) && ((void *) lbl_80385B10 != NULL)) {
        sp18 = 0U;
        var_r27 = &sp18;
        sp1C = 0;
        sp20 = 0U;
        if ((farg1 > lbl_8038775C) || (M2C_FIELD(arg0, f32 *, 0x284) > lbl_8038775C) || (M2C_FIELD(arg0, f32 *, 0x288) > lbl_8038775C)) {
            sp24 = M2C_FIELD(lbl_80385B10, f32 *, 0x100) - M2C_FIELD(arg0, f32 *, 0x70);
            sp28 = M2C_FIELD(lbl_80385B10, f32 *, 0x104) - M2C_FIELD(arg0, f32 *, 0x74);
            temp_f1 = M2C_FIELD(lbl_80385B10, f32 *, 0x108);
            sp2C = temp_f1 - M2C_FIELD(arg0, f32 *, 0x78);
            var_f1 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, lbl_8038775C, farg2, farg3));
        }
        temp_f31 = lbl_8038775C;
        M2C_FIELD(arg0, f32 *, 0x198) = temp_f27;
        if ((temp_f31 < farg1) != 0) {
            if (farg1 > lbl_80387770) {
                var_f0 = lbl_80387770;
            } else {
                var_f0 = farg1;
            }
            var_f29 = M2C_BITWISE(f32, fn_8003C180(0U, (var_f1 - lbl_803877A0) - lbl_803877A4, lbl_803877A0 + var_f1, lbl_80387770 - var_f0));
            temp_f28 = lbl_803877A4 + var_f29;
            if (lbl_8038775C > var_f29) {
                var_f29 = lbl_8038775C;
            }
            var_f0_2 = M2C_FIELD(lbl_80385B10, f32 *, 0x80);
            if (var_f0_2 > temp_f28) {

            } else {
                var_f0_2 = temp_f28;
            }
            var_f28 = var_f0_2;
            sp20 = 1U;
        } else {
            var_r30 = arg0;
            var_r29 = &sp10;
            var_r28 = &sp8;
            temp_f30 = lbl_803877A0 + var_f1;
            var_r26 = 0;
            temp_f26 = (var_f1 - lbl_803877A0) - lbl_803877A4;
            do {
                temp_f2 = M2C_FIELD(var_r30, f32 *, 0x284);
                if (temp_f2 > temp_f31) {
                    var_f3 = lbl_80387784 * M2C_BITWISE(f32, fn_8003C8C4(lbl_803877A8 * (temp_f2 / lbl_80387768)));
                    if (var_f3 > lbl_80387770) {
                        var_f3 = lbl_80387784 - var_f3;
                    }
                    *var_r29 = M2C_BITWISE(f32, fn_8003C180(0U, temp_f26, temp_f30, lbl_80387770 - var_f3));
                    temp_f1_2 = *var_r29;
                    var_f2 = lbl_8038775C;
                    *var_r28 = lbl_803877A4 + temp_f1_2;
                    if (var_f2 > temp_f1_2) {

                    } else {
                        var_f2 = temp_f1_2;
                    }
                    temp_f1_3 = *var_r28;
                    var_f0_3 = M2C_FIELD(lbl_80385B10, f32 *, 0x80);
                    *var_r29 = var_f2;
                    if (var_f0_3 > temp_f1_3) {

                    } else {
                        var_f0_3 = temp_f1_3;
                    }
                    *var_r28 = var_f0_3;
                    *var_r27 = 1U;
                }
                var_r26 += 1;
                var_r29 += 4;
                var_r28 += 4;
                var_r27 += 4;
                var_r30 += 4;
            } while (var_r26 < 2);
        }
        if (sp20 != 0U) {
            fn_80162610(1);
            temp_ret = fn_8016255C(0U, var_f29, var_f28);
            fn_801625C0(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
            var_r26_2 = 2;
        } else {
            var_r26_2 = -1;
        }
        fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), (s32) (u32) fn_8015D214((u8 *) arg0 + 0x40));
        if ((u8) M2C_FIELD(arg0, u8 *, 0x154) == 2) {
            var_r0 = &lbl_80227618;
        } else {
            var_r0 = &lbl_80227558;
        }
        var_r28_2 = arg0;
        var_r29_2 = var_r0;
        var_r27_2 = 0;
loop_56:
        if (var_r27_2 < 0xC) {
            temp_r31 = M2C_FIELD(var_r28_2, void **, 0x168);
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x68) > 0) {
                if (sp20 != 0U) {
                    var_r25 = 2;
                } else {
                    var_r25 = M2C_FIELD(var_r29_2, u8 *, 2);
                }
                if ((u32) (&sp18)[var_r25] != 0U) {
                    if (var_r26_2 != (s32) var_r25) {
                        if (var_r26_2 < 0) {
                            fn_80162610(1);
                        }
                        var_r26_2 = (s32) var_r25;
                        switch ((s32) var_r25) {    /* irregular */
                        case 2:
                            temp_ret_2 = fn_8016255C(0U, var_f29, var_f28);
                            fn_801625C0(temp_ret_2, (s32) (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
                            break;
                        case 0:
                            temp_ret_3 = fn_8016255C(0U, sp10, sp8);
                            fn_801625C0(temp_ret_3, (s32) (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */));
                            break;
                        case 1:
                            /* add `extern f32 fn_8016255C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_ret_4 = fn_8016255C(0U, sp14, spC);
                            fn_801625C0(temp_ret_4, (s32) (u32) (u64) temp_ret_4, M2C_ERROR(/* Read from unset register $r5 */));
                            break;
                        }
                    }
                } else if (var_r26_2 != (s32) var_r25) {
                    fn_8008ABB4();
                    fn_80162610(0);
                    var_r26_2 = -1;
                }
                fn_801621B0(M2C_FIELD(temp_r31, s32 *, 0x68), (s32) (u32) fn_8015D214(temp_r31));
            }
            var_r28_2 += 4;
            var_r29_2 += 0x10;
            var_r27_2 += 1;
            goto loop_56;
        }
        if (var_r26_2 >= 0) {
            fn_8008ABB4();
            fn_80162610(0);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x198) = (f32) lbl_8038775C;
    }
}
