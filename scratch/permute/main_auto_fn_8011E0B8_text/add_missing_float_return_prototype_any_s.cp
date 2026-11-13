#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8006F028(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8006F160(M2C_UNK);
extern "C" M2C_UNK fn_80106FBC(void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8025F9BC;
__declspec(section ".data") extern s32 lbl_8025FA5C;
extern "C" f32 lbl_80385B08;
extern "C" f32 lbl_8038A6D8;
extern "C" const f32 lbl_8038A6E0;
extern "C" const f32 lbl_8038A6E4;
extern "C" f32 lbl_8038A6EC;
extern "C" f32 lbl_8038A6F4;
extern "C" const f32 lbl_8038A6FC;
extern "C" const f32 lbl_8038A73C;
extern "C" const f32 lbl_8038A758;
extern "C" const f32 lbl_8038A778;
extern "C" f32 lbl_8038A77C;
extern "C" f32 lbl_8038A780;
extern "C" f32 lbl_8038A784;
extern "C" const f32 lbl_8038A788;
extern "C" const f32 lbl_8038A78C;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
extern "C" u32 fn_8011E0B8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, void *arg_sp0, s32 arg_sp10, M2C_UNK arg_sp14, f32 arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, M2C_UNK arg_sp60, s32 arg_spCC, f32 arg_spD0) {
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
    f32 var_f1_2;
    s32 *var_r30_2;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r4;
    s32 var_r26_2;
    s32 var_r30;
    s32 var_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r26;
    u32 var_r29_2;
    u32 var_r31;
    u8 temp_r0;
    u8 *var_r28;
    u8 *var_r28_2;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x140 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    var_r28 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
    fn_8001DA20(0U, (u32) &arg_sp50);
    fn_80106FBC(&arg_sp60);
    temp_f30 = lbl_8038A6D8;
    temp_f31 = lbl_8038A6E4;
    var_r29 = &lbl_8025F9BC;
    temp_f29 = lbl_8038A6E0;
    var_r26 = arg0;
    var_r30 = 0;
    do {
        arg_sp40 = arg_sp50 - M2C_FIELD(var_r28, f32 *, 0x70);
        arg_sp44 = arg_sp54 - M2C_FIELD(var_r28, f32 *, 0x74);
        arg_sp48 = arg_sp58 - M2C_FIELD(var_r28, f32 *, 0x78);
        temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(arg_sp58, arg_sp54, ((s32)0), ((s32)0)));
        if (temp_f1 < temp_f30) {
            var_f1 = -M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
        } else {
            var_f1 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
        }
        ((s32)0);
        if (var_f1 == temp_f31) {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 3U;
        } else {
            M2C_FIELD(var_r26, u8 *, 0xE0) = 5U;
        }
        temp_r0 = M2C_FIELD(var_r26, u8 *, 0xE0);
        if ((s8) temp_r0 != 4) {
            if ((s8) temp_r0 < 4) {
                if ((s8) temp_r0 < 3) {

                } else {
                    M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) ((lbl_8038A6E0 * lbl_80385B08) + M2C_FIELD(var_r26, f32 *, 0xD0));
                    if (M2C_FIELD(var_r26, f32 *, 0xD0) > lbl_8038A6EC) {
                        M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6EC;
                    }
                }
            } else if ((s8) temp_r0 < 6) {
                M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) -((lbl_8038A6E0 * lbl_80385B08) - M2C_FIELD(var_r26, f32 *, 0xD0));
                if (M2C_FIELD(var_r26, f32 *, 0xD0) < lbl_8038A6D8) {
                    M2C_FIELD(var_r26, f32 *, 0xD0) = (f32) lbl_8038A6D8;
                }
            }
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
    var_r30_2 = &lbl_8025FA5C;
    var_r29_2 = 0U;
    M2C_FIELD(var_r28, s32 *, 0x94) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x94));
    M2C_FIELD(var_r28, s32 *, 0x154) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x154));
    M2C_FIELD(var_r28, s32 *, 0x214) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x214));
    M2C_FIELD(var_r28, s32 *, 0x2D4) = (s32) ((lbl_8038A778 * lbl_80385B08) + (f32) M2C_FIELD(var_r28, s32 *, 0x2D4));
    var_r28_2 = var_r28 + 0x300;
    do {
        var_r3 = fn_8006F160(*var_r30_2);
        var_r31 = arg0;
        arg_sp10 = var_r3 + 1;
        var_r26_2 = 0;
loop_55:
        if (var_r26_2 < arg_sp10) {
            var_r3 = fn_8006F028((u32) var_r30_2[0], (u32) var_r26_2, (u32) &arg_sp30, (u32) &arg_sp14);
            if (var_r3 >= 0) {
                temp_f4 = arg_sp50 - arg_sp30;
                temp_f2 = arg_sp54 - arg_sp34;
                *((s32 *) &arg_sp20) = temp_f4;
                arg_sp24 = temp_f2;
                arg_sp28 = arg_sp58 - arg_sp38;
                temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(arg_sp58, temp_f2, arg_sp54, temp_f4));
                if (temp_f1_3 < lbl_8038A6D8) {
                    temp_ret = fn_8015ECE4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0));
                    var_r3 = temp_ret;
                    var_f1_2 = -M2C_BITWISE(f32, temp_ret);
                } else {
                    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret_2 = fn_8015ECE4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0));
                    var_f1_2 = M2C_BITWISE(f32, temp_ret_2);
                    var_r3 = temp_ret_2;
                }
                temp_r0_2 = *var_r30_2;
                if (temp_r0_2 < 0x13) {
                    if (temp_r0_2 != 0xE) {
                        if (temp_r0_2 >= 0xE) {
                            if (temp_r0_2 < 0x11) {

                            } else if (var_f1_2 < lbl_8038A77C) {
                                var_r3 = 0x10000;
                                temp_r4 = M2C_FIELD(var_r28_2, s32 *, 0x90);
                                if (temp_r4 < 0x8000) {
                                    var_r3 = temp_r4 ^ 0x80000000;
                                    M2C_FIELD(var_r28_2, s32 *, 0x90) = (s32) ((lbl_8038A73C * lbl_80385B08) + (f32) temp_r4);
                                }
                            } else {
                                temp_r0_3 = M2C_FIELD(var_r28_2, s32 *, 0x90);
                                if (temp_r0_3 > 0) {
                                    var_r3 = temp_r0_3 ^ 0x80000000;
                                    M2C_FIELD(var_r28_2, s32 *, 0x90) = (s32) -((lbl_8038A73C * lbl_80385B08) - (f32) temp_r0_3);
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(var_r28_2, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28_2, u8 *, 0xB1) | 4);
                        var_r3 = arg_spCC;
                        ((s32)0);
                        if ((((f32) arg_spD0 + var_r3) - lbl_8038A788) == lbl_8038A6D8) {
                            temp_f2_2 = M2C_FIELD(var_r31, f32 *, 0x138);
                            if (lbl_8038A758 > temp_f2_2) {
                                M2C_FIELD(var_r31, f32 *, 0x138) = (f32) ((lbl_8038A6F4 * lbl_80385B08) + temp_f2_2);
                            }
                        } else if (M2C_FIELD(var_r31, f32 *, 0x138) > lbl_8038A6FC) {
                            M2C_FIELD(var_r31, f32 *, 0x138) = (f32) lbl_8038A6FC;
                        }
                        M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) (arg_sp34 + M2C_FIELD(var_r31, f32 *, 0x138));
                    }
                } else if (temp_r0_2 != 0x15) {
                    if (temp_r0_2 < 0x15) {
                        if (var_f1_2 < lbl_8038A780) {
                            temp_f2_3 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_3 < lbl_8038A6D8) {
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) ((lbl_8038A784 * lbl_80385B08) + temp_f2_3);
                            }
                        } else {
                            temp_f2_4 = M2C_FIELD(var_r28_2, f32 *, 0x84);
                            if (temp_f2_4 > arg_sp34) {
                                M2C_FIELD(var_r28_2, f32 *, 0x84) = (f32) -((lbl_8038A784 * lbl_80385B08) - temp_f2_4);
                            }
                        }
                    }
                } else {
                    var_r3 = arg_spCC;
                    ((s32)0);
                    if ((((f32) var_r3 + arg_spD0) - lbl_8038A788) == lbl_8038A6D8) {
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
                    M2C_FIELD(var_r28_2, f32 *, 0x80) = (f32) (arg_sp30 - M2C_FIELD(var_r31, f32 *, 0xF8));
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
