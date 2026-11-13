#include "types.h"

u64 fn_8006F160(u32, u32, f32);                     /* extern */
M2C_UNK fn_80106FBC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025F9BC;
__declspec(section ".data") extern u32 lbl_8025FA5C;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E0;
extern const f32 lbl_8038A6E4;
extern f32 lbl_8038A6EC;
extern f32 lbl_8038A6F4;
extern const f32 lbl_8038A6FC;
extern const f64 lbl_8038A710;
extern const f32 lbl_8038A73C;
extern const f32 lbl_8038A758;
extern f32 lbl_8038A778;
extern f32 lbl_8038A77C;
extern f32 lbl_8038A780;
extern const f32 lbl_8038A784;
extern const f32 lbl_8038A788;
extern const f32 lbl_8038A78C;

u32 fn_8011E0B8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp60;
    f32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp14;
    s32 sp10;
    M2C_UNK *var_r29;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 var_f1;
    f64 var_f1_2;
    s32 var_r26_2;
    s32 var_r30;
    u32 *var_r30_2;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r26;
    u32 var_r29_2;
    u32 var_r31;
    u32 var_r4;
    u64 temp_ret;
    u64 var_r3;
    u8 temp_r0;
    u8 *var_r28;
    u8 *var_r28_2;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 sp54;
    u32 sp58;
    u32 saved_reg_lr;
    u32 sp34;
    u32 sp38;
    u32 spCC;
    u32 spD0;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    var_r28 = M2C_FIELD(arg0, void **, 0xC0);
    fn_8001DA20(0U, (u32) &sp50);
    fn_80106FBC(&sp60);
    temp_f30 = lbl_8038A6D8;
    temp_f31 = lbl_8038A6E4;
    var_r29 = &lbl_8025F9BC;
    temp_f29 = lbl_8038A6E0;
    var_r26 = arg0;
    var_r30 = 0;
    do {
        sp40 = sp50 - M2C_FIELD(var_r28, f32 *, 0x70);
        sp44 = sp54 - M2C_FIELD(var_r28, f32 *, 0x74);
        sp48 = sp58 - M2C_FIELD(var_r28, f32 *, 0x78);
        temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(sp58, sp54, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        if (temp_f1 < temp_f30) {
            var_f1 = -M2C_BITWISE(f32, fn_8015ECE4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        } else {
            var_f1 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (var_f1 == temp_f31) {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 3U;
        } else {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 5U;
        }
        temp_r0 = M2C_FIELD(var_r26, u8 *, 0xE0);
        switch ((s8) temp_r0) {                     /* irregular */
        case 4:
            break;
        case 5:
            M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) -((lbl_8038A6E0 * lbl_80385B08) - M2C_FIELD(var_r26, f32 *, 0xD0));
            if (M2C_FIELD(var_r26, f32 *, 0xD0) < lbl_8038A6D8) {
                M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6D8;
            }
            break;
        case 3:
            M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) ((lbl_8038A6E0 * lbl_80385B08) + M2C_FIELD(var_r26, f32 *, 0xD0));
            if (M2C_FIELD(var_r26, f32 *, 0xD0) > lbl_8038A6EC) {
                M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6EC;
            }
            break;
        }
        var_r30 += 1;
        M2C_FIELD(var_r28, f32 *, 0x80) = (f32) ((temp_f29 * M2C_FIELD(var_r29, f32 *, 8)) + M2C_FIELD(var_r26, f32 *, 0xD0));
        temp_f1_2 = M2C_FIELD(var_r29, f32 *, 0x1C);
        var_r29 += 0x28;
        temp_f0 = M2C_FIELD(var_r26, f32 *, 0xD0);
        var_r26 += 0x14;
        M2C_FIELD(var_r28, f32 *, 0x140) = (f32) ((temp_f29 * temp_f1_2) - temp_f0);
        var_r28 += 0x180;
    } while (var_r30 < 2);
    var_r4 = 0x43300000;
    var_f1_2 = lbl_8038A710;
    var_r30_2 = &lbl_8025FA5C;
    var_r29_2 = 0U;
    M2C_FIELD(var_r28, s32 *, 0x94) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x94));
    M2C_FIELD(var_r28, s32 *, 0x154) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x154));
    M2C_FIELD(var_r28, s32 *, 0x214) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x214));
    M2C_FIELD(var_r28, s32 *, 0x2D4) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x2D4));
    var_r28_2 = var_r28 + 0x300;
    do {
        temp_ret = fn_8006F160(*var_r30_2, var_r4, (f32) var_f1_2);
        var_f1_2 = M2C_BITWISE(f64, temp_ret);
        var_r3 = temp_ret;
        var_r4 = (u32) temp_ret;
        var_r31 = arg0;
        sp10 = var_r3 + 1;
        var_r26_2 = 0;
loop_55:
        if (var_r26_2 < sp10) {
            temp_ret_2 = fn_8006F028(*var_r30_2, (u32) var_r26_2, (u32) &sp30, (u32) &sp14);
            var_f1_2 = M2C_BITWISE(f64, temp_ret_2);
            var_r3 = temp_ret_2;
            var_r4 = (u32) (u64) temp_ret_2;
            if ((s32) var_r3 >= 0) {
                temp_f4 = sp50 - sp30;
                temp_f2 = sp54 - sp34;
                sp20 = temp_f4;
                sp24 = temp_f2;
                sp28 = sp58 - sp38;
                temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(sp58, temp_f2, sp54, temp_f4));
                if (temp_f1_3 < lbl_8038A6D8) {
                    temp_ret_3 = fn_8015ECE4(temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    var_r3 = temp_ret_3;
                    var_r4 = (u32) (u64) temp_ret_3;
                    var_f1_2 = -M2C_BITWISE(f32, temp_ret_3);
                } else {
                    temp_ret_4 = fn_8015ECE4(temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    var_f1_2 = M2C_BITWISE(f64, temp_ret_4);
                    var_r3 = temp_ret_4;
                    var_r4 = (u32) (u64) temp_ret_4;
                }
                temp_r0_2 = *var_r30_2;
                if ((s32) temp_r0_2 < 0x13) {
                    if ((s32) temp_r0_2 != 0xE) {
                        if ((s32) temp_r0_2 >= 0xE) {
                            if ((s32) temp_r0_2 < 0x11) {

                            } else if ((f32) var_f1_2 < lbl_8038A77C) {
                                var_r3 = 0x10000;
                                var_r4 = M2C_FIELD(var_r28_2, u32 *, 0x90);
                                if ((s32) var_r4 < 0x8000) {
                                    var_r3 = var_r4 ^ 0x80000000;
                                    var_f1_2 = lbl_8038A710;
                                    M2C_FIELD(var_r28_2, u32 *, 0x90) = (u32) (s32) ((lbl_8038A73C * lbl_80385B08) + (f32) var_r4);
                                }
                            } else {
                                temp_r0_3 = M2C_FIELD(var_r28_2, u32 *, 0x90);
                                if ((s32) temp_r0_3 > 0) {
                                    var_r3 = temp_r0_3 ^ 0x80000000;
                                    var_f1_2 = lbl_8038A710;
                                    M2C_FIELD(var_r28_2, u32 *, 0x90) = (u32) (s32) -((lbl_8038A73C * lbl_80385B08) - (f32) temp_r0_3);
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(var_r28_2, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28_2, u8 *, 0xB1) | 4);
                        var_r3 = (u64) spCC;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if ((((f32) var_r3 + spD0) - lbl_8038A788) == lbl_8038A6D8) {
                            temp_f2_2 = M2C_FIELD(var_r31, f32 *, 0x138);
                            if (temp_f2_2 < lbl_8038A758) {
                                M2C_FIELD(var_r31, f32 *, 0x138) = (f32) ((lbl_8038A6F4 * lbl_80385B08) + temp_f2_2);
                            }
                        } else if (M2C_FIELD(var_r31, f32 *, 0x138) > lbl_8038A6FC) {
                            M2C_FIELD(var_r31, f32 *, 0x138) = (f32) lbl_8038A6FC;
                        }
                        var_f1_2 = (f64) sp34;
                        M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) ((f32) var_f1_2 + M2C_FIELD(var_r31, f32 *, 0x138));
                    }
                } else if ((s32) temp_r0_2 != 0x15) {
                    if ((s32) temp_r0_2 < 0x15) {
                        if ((f32) var_f1_2 < lbl_8038A780) {
                            temp_f2_3 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_3 < lbl_8038A6D8) {
                                var_f1_2 = (f64) lbl_8038A784;
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) (((f32) var_f1_2 * lbl_80385B08) + temp_f2_3);
                            }
                        } else {
                            temp_f2_4 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_4 > sp34) {
                                var_f1_2 = (f64) lbl_8038A784;
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) -(((f32) var_f1_2 * lbl_80385B08) - temp_f2_4);
                            }
                        }
                    }
                } else {
                    var_r3 = (u64) spCC;
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if ((((f32) var_r3 + spD0) - lbl_8038A788) == lbl_8038A6D8) {
                        temp_f2_5 = M2C_FIELD(var_r31, f32 *, 0xF8);
                        if (temp_f2_5 < lbl_8038A78C) {
                            M2C_FIELD(var_r31, f32 *, 0xF8) = (f32) ((lbl_8038A78C * lbl_80385B08) + temp_f2_5);
                        }
                    } else {
                        temp_f2_6 = M2C_FIELD(var_r31, f32 *, 0xF8);
                        if (temp_f2_6 > lbl_8038A6D8) {
                            M2C_FIELD(var_r31, f32 *, 0xF8) = (f32) -((lbl_8038A78C * lbl_80385B08) - temp_f2_6);
                        }
                    }
                    var_f1_2 = (f64) sp30;
                    M2C_FIELD(var_r28_2, f32 *, 0x80) = (f32) ((f32) var_f1_2 - M2C_FIELD(var_r31, f32 *, 0xF8));
                }
                var_r28_2 += 0xC0;
            }
            var_r31 += 4;
            var_r26_2 += 1;
            goto loop_55;
        }
        var_r29_2 += 1;
        var_r30_2 += 4;
    } while (var_r29_2 < 6U);
    return (u32) var_r3;
}
