#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5F8;
extern const f32 lbl_8038A5FC;
extern f32 lbl_8038A600;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A664;
extern f32 lbl_8038A674;
extern f32 lbl_8038A678;
extern f32 lbl_8038A67C;
extern const f32 lbl_8038A680;
extern const f32 lbl_8038A684;
extern const f32 lbl_8038A688;
extern f32 lbl_8038A68C;
extern const f32 lbl_8038A690;
extern const f32 lbl_8038A694;

    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_spB8;
    extern M2C_UNK arg_sp5C;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_spD0;
    extern M2C_UNK arg_spB4;
    extern M2C_UNK arg_spCC;
    extern M2C_UNK arg_spC8;
    extern M2C_UNK arg_spC4;
    extern M2C_UNK arg_spC0;
    extern M2C_UNK arg_spBC;
u32 fn_801196B0(u32 arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, u32 arg_sp50, f32 arg_sp54, f32 arg_sp60, s16 arg_sp7C, s16 arg_sp80, f32 arg_sp84, f32 arg_sp88, f32 arg_sp8C, f32 arg_sp90, f32 arg_sp94, f32 arg_sp98, f32 arg_spA8, u32 arg_spAC, u32 arg_spB0) {
    void *self = arg_sp0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    f32 var_f3;
    s32 temp_cr0_eq;
    s32 temp_r3;
    u8 temp_r30;
    u32 *temp_r4;
    u32 temp_ret;
    u32 temp_ret_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r5;
    u8 temp_ret_2;
    u8 temp_ret_4;
    u8 *temp_r4_2;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x100 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x220) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x224) != (u32) *temp_r4)) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    fn_8011591C(arg0 + 0x100, arg0 + 0x90);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xE1);
    if ((temp_r0 == 0) || (temp_cr0_eq = temp_r0 == 5, (temp_cr0_eq != 0)) || (temp_cr0_eq != 0)) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x88);
    } else {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08;
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x100) * temp_f2;
  arg_sp44 = M2C_FIELD(arg0, f32 *, 0x104) * temp_f2;
         arg_sp40 = temp_f1;
        arg_sp48 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f2;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 3) {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0xE1);
        if (((temp_r0_2 == 1) || (temp_r0_2 == 2)) && (M2C_FIELD(arg0, u8 *, 0x17C) & 1)) {
            arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x170);
            arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x174);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp48 = temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x178);
            var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&arg_sp40, &arg_sp40);
            if (var_f31 < lbl_8038A608) {
                var_f31 = lbl_8038A608;
            }
            if (M2C_BITWISE(f32, fn_80063274(arg0 + 0x170, (u32) &arg_sp40, arg0 + 0x180, arg0, 0xFU, lbl_8038A5D4, var_f31)) > lbl_8038A5D8) {
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x19C);
                M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
            }
            M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        }
        M2C_FIELD(arg0, u8 *, 0x17C) = (u8) (M2C_FIELD(arg0, u8 *, 0x17C) + 1);
    }
    var_f1 = M2C_FIELD(arg0, f32 *, 0x84);
    if (var_f1 > lbl_8038A674) {
        M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) == 0) {
        temp_ret = fn_8002617C((s32) (s8) M2C_FIELD(arg0, u8 *, 0xEE));
        var_f1 = M2C_BITWISE(f32, temp_ret);
        if (temp_ret != 0) {
            M2C_FIELD(arg0, s16 *, 0xE2) = -1;
            M2C_FIELD(arg0, u8 *, 0xE0) = 1U;
        }
    }
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0xE0);
    if ((s32) temp_r0_3 != 3) {
        if ((s32) temp_r0_3 < 3) {
            if ((s32) temp_r0_3 != 1) {
                if ((s32) temp_r0_3 < 1) {
                    if ((s32) temp_r0_3 < 0) {

                    } else {
                        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0xE1);
                        if ((s32) temp_r0_4 != 2) {
                            if ((s32) temp_r0_4 < 2) {
                                if ((s32) temp_r0_4 != 0) {
                                    if ((s32) temp_r0_4 < 0) {

                                    } else {
                                        if (((M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x108)) + ((M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x100)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x104)))) < lbl_8038A5D8) {
                                            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A680;
                                        }
                                        ((s32)0);
                                        if (M2C_FIELD(arg0, f32 *, 0x84) == lbl_8038A684) {
                                            M2C_FIELD(arg0, u8 *, 0xE1) = 2U;
                                            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
                                            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
                                            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A664;
                                            M2C_FIELD(arg0, s32 *, 0x134) = 0x4000;
                                        }
                                        var_f1 = M2C_FIELD(arg0, f32 *, 0xA4);
                                        if (var_f1 < lbl_8038A664) {
                                            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (var_f1 + lbl_8038A608);
                                        }
                                        temp_f0 = M2C_FIELD(arg0, f32 *, 0xA4);
                                        M2C_FIELD(arg0, f32 *, 0xA0) = temp_f0;
                                        M2C_FIELD(arg0, f32 *, 0x9C) = temp_f0;
                                        temp_r3 = M2C_FIELD(arg0, s32 *, 0x134);
                                        if (temp_r3 < 0x4000) {
                                            var_f1 = lbl_8038A688 * lbl_80385B08;
                                            M2C_FIELD(arg0, s32 *, 0x134) = (s32) (temp_r3 + (s32) (lbl_8038A5F4 * (var_f1 / lbl_8038A5FC)));
                                        } else {
                                            M2C_FIELD(arg0, s32 *, 0x134) = 0x4000;
                                        }
                                    }
                                } else if ((s32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s32 *, 0x34) != 0) {
                                    temp_r5 = M2C_FIELD(arg0, u8 *, 0xED);
                                    if ((s8) temp_r5 == -1) {
                                        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + lbl_80385B08);
                                        var_f1 = M2C_FIELD(arg0, f32 *, 0xE8);
                                        if (var_f1 > lbl_8038A678) {
                                            M2C_FIELD(arg0, u8 *, 0xE0) = 5U;
                                            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_8038A5D8;
                                        }
                                    } else {
                                        fn_800371D8(arg0, (u32) M2C_FIELD(arg0, u8 *, 0xEE), (u32) temp_r5);
                                        var_f1 = lbl_8038A664;
                                        M2C_FIELD(arg0, f32 *, 0xE8) = var_f1;
                                        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
                                        M2C_FIELD(arg0, u8 *, 0xE1) = 5U;
                                    }
                                }
                            } else if ((s32) temp_r0_4 != 5) {

                            } else {
                                M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) - lbl_80385B08);
                                var_f1 = M2C_FIELD(arg0, f32 *, 0xE8);
                                if (!(var_f1 > lbl_8038A5D8)) {
                                    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A5D8;
                                    M2C_FIELD(arg0, u8 *, 0xE1) = 1U;
                                    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A67C;
                                    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x51U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4);
                                    fn_800D12C0((s32) arg0, 0xE, arg0 + 0x40, 0, 1);
                                    var_f1 = M2C_BITWISE(f32, fn_800911D4(0xB9U, arg0 + 0x80, 0U, arg0, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8));
                                }
                            }
                        } else {
                            fn_8001DA20((u32) (s8) M2C_FIELD(arg0, u8 *, 0xED), (u32) &arg_sp2C);
                            arg_sp20 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x120);
                            arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x124);
                            arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x128);
                            var_f3 = lbl_8038A68C;
                            temp_f0_2 = (f32) lbl_80385AF4 * M2C_BITWISE(f32, fn_8015ECE4(arg_sp34, arg_sp30, ((s32)0), ((s32)0)));
                            if (temp_f0_2 < var_f3) {

                            } else {
                                var_f3 = temp_f0_2;
                            }
                            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xF0);
                            if (temp_f1_3 < var_f3) {
                                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1_3 + lbl_8038A5F8);
                            } else {
                                M2C_FIELD(arg0, f32 *, 0xF0) = var_f3;
                            }
                            arg_sp20 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x80);
                            arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x84);
                            arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x88);
                            var_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(arg_sp34, arg_sp30, var_f3, ((s32)0)));
                            if (var_f1_2 < lbl_8038A5D4) {
                                var_f1_2 = lbl_8038A5D4;
                            } else if (var_f1_2 > lbl_8038A600) {
                                var_f1_2 = lbl_8038A600;
                            }
                            temp_r3_2 = (void *) (arg0 + 0x100);
                            temp_f3 = arg_sp2C - M2C_FIELD(arg0, f32 *, 0x80);
                            temp_f4 = lbl_80385B08 / var_f1_2;
                            arg_sp20 = temp_f3;
                            arg_sp24 = arg_sp30 - M2C_FIELD(arg0, f32 *, 0x84);
                            arg_sp28 = arg_sp34 - M2C_FIELD(arg0, f32 *, 0x88);
                            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x100);
                            M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((temp_f4 * (temp_f3 - temp_f1_4)) + temp_f1_4);
                            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x104);
                            M2C_FIELD(arg0, f32 *, 0x104) = (f32) ((temp_f4 * (arg_sp24 - temp_f1_5)) + temp_f1_5);
                            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x108);
                            M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((temp_f4 * (arg_sp28 - temp_f1_6)) + temp_f1_6);
                            fn_8015E904(temp_r3_2, temp_r3_2);
                            M2C_FIELD(arg0, f32 *, 0x120) = arg_sp2C;
                            M2C_FIELD(arg0, f32 *, 0x124) = arg_sp30;
                            M2C_FIELD(arg0, f32 *, 0x128) = arg_sp34;
                            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (M2C_FIELD(arg0, f32 *, 0xE4) - lbl_80385B08);
                            ((s32)0);
                            if (M2C_FIELD(arg0, f32 *, 0xE4) == lbl_8038A5D8) {
                                M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                                M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
                                M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_8038A5D8;
                            }
                            temp_ret_2 = fn_80115A60();
                            var_f1 = M2C_BITWISE(f32, temp_ret_2);
                            if (temp_ret_2 != 6) {
                                M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                            }
                        }
                    }
                } else {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0xE1) == 4) {
                        temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0xEE);
                        fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8);
                        fn_800CDEF4(0U, 0xEU, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        arg_sp50 = arg0;
                        arg_sp74 = 0xF70;
                        arg_sp78 = 0xE;
                        arg_sp70 = 1;
                        arg_sp78 = temp_r30;
                        arg_sp54 = M2C_FIELD(arg0, f32 *, 0x80);
                        arg_sp58 = M2C_FIELD(arg0, f32 *, 0x84);
                        temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x88);
                        arg_sp5C = temp_f1_7;
                        arg_sp60 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (0xE * 0x28)), s16 *, 6);
                        temp_ret_3 = fn_80025264((u32) &arg_sp50, temp_f1_7);
                        var_f1 = M2C_BITWISE(f32, temp_ret_3);
                        if (temp_ret_3 == 0) {
                            arg_sp7C = -1;
                            arg_spAC = 0U;
                            var_f1 = M2C_BITWISE(f32, fn_80065284((u32) &arg_sp54, (u32) &arg_sp7C, arg0, 0x1FFU, arg_sp60));
                            if (arg_spAC != 0U) {
                                arg_spB0 = arg_spAC;
                                arg_spB8 = arg_sp90;
                                arg_spBC = arg_sp94;
                                arg_spC0 = arg_sp98;
                                arg_spC4 = arg_sp84;
                                arg_spC8 = arg_sp88;
                                arg_spCC = arg_sp8C;
                                arg_spB4 = arg_spA8;
                                arg_spD0 = (s8) arg_sp80;
                                var_f1 = M2C_BITWISE(f32, fn_80025960((s32) &arg_sp50, (s32) &arg_spB0));
                            }
                        }
                    } else {
                        var_f1 = M2C_BITWISE(f32, fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4));
                    }
                    M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
                }
            } else if ((s16) M2C_FIELD(arg0, s16 *, 0xE2) < 0) {
                M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
                M2C_FIELD(arg0, s16 *, 0xE2) = 0;
                M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
            } else {
                M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
            }
        } else if ((s32) temp_r0_3 != 5) {

        } else {
            if ((((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || (temp_r4_2 = (u8 *)&lbl_802A2E54 + 0x14, (((u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0xEE)) == (u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0x17D))) == 0))) && ((s8) M2C_FIELD(arg0, u8 *, 0x17D) != (s8) M2C_FIELD(arg0, u8 *, 0xEE))) {
                /* add `extern f32 fn_80115A60(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_4 = fn_80115A60();
                var_f1 = M2C_BITWISE(f32, temp_ret_4);
                if (temp_ret_4 == 6) {
                    fn_8001DA20((u32) (s8) M2C_FIELD(arg0, u8 *, 0x17D), arg0 + 0x120);
                    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x120));
                    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x124));
                    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x128));
                    var_f1 = M2C_FIELD(arg0, f32 *, 0x124);
                    ((s32)0);
                    if (var_f1 == lbl_8038A690) {
                        temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x120);
                        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x128);
                        var_f1 = temp_f1_8 * temp_f1_8;
                        ((s32)0);
                        if (lbl_8038A694 == (var_f1 + (temp_f0_3 * temp_f0_3))) {
                            M2C_FIELD(arg0, u8 *, 0xED) = (u8) M2C_FIELD(arg0, u8 *, 0x17D);
                        }
                    }
                }
            }
            M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
            M2C_FIELD(arg0, u8 *, 0x17D) = (u8) (M2C_FIELD(arg0, u8 *, 0x17D) + 1);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x17D) >= 4) {
                M2C_FIELD(arg0, u8 *, 0x17D) = 0U;
            }
        }
        return fn_8008C92C(arg0 + 0x80, arg0 + 0x1F0, arg0 + 0x208, arg0 + 0x1E0, 0U, 6U, 0U, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
}
