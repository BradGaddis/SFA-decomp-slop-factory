#include "types.h"
extern u32 saved_reg_r19;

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

u32 fn_801196B0(u32 arg0) {
    s8 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    u32 spB0;
    u32 spAC;
    s16 sp7C;
    s8 sp7A;
    s16 sp78;
    s32 sp74;
    s8 sp70;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    u32 sp50;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp18;
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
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
    s8 temp_r30;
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
    void *temp_r3_2;
    u8 *temp_r4_2;

    u32 sp34;
    u32 sp30;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 sp82;
    u32 spA8;
    u32 sp8C;
    u32 sp88;
    u32 sp84;
    u32 sp98;
    u32 sp94;
    u32 sp90;
    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(((u8 *)0), s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(((u8 *)0), s32 *, -0x1C) = (s32) saved_reg_r29;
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
        sp40 = temp_f1;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x104) * temp_f2;
        sp44 = temp_f0;
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f2;
        sp48 = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f1);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f0);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_2);
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 3) {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0xE1);
        if (((temp_r0_2 == 1) || (temp_r0_2 == 2)) && (M2C_FIELD(arg0, u8 *, 0x17C) & 1)) {
            sp40 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x170);
            sp44 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x174);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
            sp48 = temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x178);
            var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&sp40, &sp40);
            if (var_f31 < lbl_8038A608) {
                var_f31 = lbl_8038A608;
            }
            if (M2C_BITWISE(f32, fn_80063274(arg0 + 0x170, (u32) &sp40, arg0 + 0x180, arg0, 0xFU, lbl_8038A5D4, var_f31)) > lbl_8038A5D8) {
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
    switch ((s32) temp_r0_3) {                      /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0xE1);
        switch ((s32) temp_r0_4) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if ((s32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s32 *, 0x34) != 0) {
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
            break;
        case 5:                                     /* switch 2 */
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) - lbl_80385B08);
            var_f1 = M2C_FIELD(arg0, f32 *, 0xE8);
            if (!(var_f1 > lbl_8038A5D8)) {
                M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A5D8;
                M2C_FIELD(arg0, u8 *, 0xE1) = 1U;
                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A67C;
                fn_800D335C((u32) &sp18, 0U, 0U, 0x51U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4);
                fn_800D12C0((s32) arg0, 0xE, arg0 + 0x40, 0, 1);
                var_f1 = M2C_BITWISE(f32, fn_800911D4(0xB9U, arg0 + 0x80, 0U, arg0, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8));
            }
            break;
        case 1:                                     /* switch 2 */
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
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0xA4);
            M2C_FIELD(arg0, f32 *, 0xA0) = temp_f0_3;
            M2C_FIELD(arg0, f32 *, 0x9C) = temp_f0_3;
            temp_r3 = M2C_FIELD(arg0, s32 *, 0x134);
            if (temp_r3 < 0x4000) {
                var_f1 = lbl_8038A688 * lbl_80385B08;
                M2C_FIELD(arg0, s32 *, 0x134) = (s32) (temp_r3 + (s32) (lbl_8038A5F4 * (var_f1 / lbl_8038A5FC)));
            } else {
                M2C_FIELD(arg0, s32 *, 0x134) = 0x4000;
            }
            break;
        case 2:                                     /* switch 2 */
            fn_8001DA20((u32) (s8) M2C_FIELD(arg0, u8 *, 0xED), (u32) &sp2C);
            sp20 = sp2C - M2C_FIELD(arg0, f32 *, 0x120);
            sp24 = sp30 - M2C_FIELD(arg0, f32 *, 0x124);
            sp28 = sp34 - M2C_FIELD(arg0, f32 *, 0x128);
            var_f3 = lbl_8038A68C;
            temp_f0_4 = (f32) lbl_80385AF4 * M2C_BITWISE(f32, fn_8015ECE4(sp34, sp30, ((s32)0), ((s32)0)));
            if (temp_f0_4 < var_f3) {

            } else {
                var_f3 = temp_f0_4;
            }
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xF0);
            if (temp_f1_3 < var_f3) {
                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1_3 + lbl_8038A5F8);
            } else {
                M2C_FIELD(arg0, f32 *, 0xF0) = var_f3;
            }
            sp20 = sp2C - M2C_FIELD(arg0, f32 *, 0x80);
            sp24 = sp30 - M2C_FIELD(arg0, f32 *, 0x84);
            sp28 = sp34 - M2C_FIELD(arg0, f32 *, 0x88);
            var_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(sp34, sp30, var_f3, ((s32)0)));
            if (var_f1_2 < lbl_8038A5D4) {
                var_f1_2 = lbl_8038A5D4;
            } else if (var_f1_2 > lbl_8038A600) {
                var_f1_2 = lbl_8038A600;
            }
            temp_r3_2 = (void *) (arg0 + 0x100);
            temp_f3 = sp2C - M2C_FIELD(arg0, f32 *, 0x80);
            temp_f4 = lbl_80385B08 / var_f1_2;
            sp20 = temp_f3;
            temp_f0_5 = sp30 - M2C_FIELD(arg0, f32 *, 0x84);
            sp24 = temp_f0_5;
            temp_f0_6 = sp34 - M2C_FIELD(arg0, f32 *, 0x88);
            sp28 = temp_f0_6;
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x100);
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) ((temp_f4 * (temp_f3 - temp_f1_4)) + temp_f1_4);
            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x104);
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) ((temp_f4 * (temp_f0_5 - temp_f1_5)) + temp_f1_5);
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x108);
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) ((temp_f4 * (temp_f0_6 - temp_f1_6)) + temp_f1_6);
            fn_8015E904(temp_r3_2, temp_r3_2);
            M2C_FIELD(arg0, f32 *, 0x120) = sp2C;
            M2C_FIELD(arg0, f32 *, 0x124) = sp30;
            M2C_FIELD(arg0, f32 *, 0x128) = sp34;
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
            break;
        }
block_87:
    default:                                        /* switch 1 */
        return fn_8008C92C(arg0 + 0x80, arg0 + 0x1F0, arg0 + 0x208, arg0 + 0x1E0, 0U, 6U, 0U, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    case 1:                                         /* switch 1 */
        if ((s16) M2C_FIELD(arg0, s16 *, 0xE2) < 0) {
            M2C_FIELD(arg0, u8 *, 0xE0) = 2U;
            M2C_FIELD(arg0, s16 *, 0xE2) = 0;
            M2C_FIELD(arg0, u8 *, 0xE1) = 4U;
        } else {
            M2C_FIELD(arg0, u8 *, 0xE0) = 0U;
        }
        goto block_87;
    case 2:                                         /* switch 1 */
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE1) == 4) {
            temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0xEE);
            fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, 0xEU, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            sp50 = arg0;
            sp74 = 0xF70;
            sp78 = 0xE;
            sp70 = 1;
            sp7A = temp_r30;
            sp54 = M2C_FIELD(arg0, f32 *, 0x80);
            sp58 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x88);
            sp5C = temp_f1_7;
            sp60 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (0xE * 0x28)), s16 *, 6);
            temp_ret_3 = fn_80025264((u32) &sp50, temp_f1_7);
            var_f1 = M2C_BITWISE(f32, temp_ret_3);
            if (temp_ret_3 == 0) {
                sp7C = -1;
                spAC = 0U;
                var_f1 = M2C_BITWISE(f32, fn_80065284((u32) &sp54, (u32) &sp7C, arg0, 0x1FFU, sp60));
                if (spAC != 0U) {
                    spB0 = spAC;
                    spB8 = sp90;
                    spBC = sp94;
                    spC0 = sp98;
                    spC4 = sp84;
                    spC8 = sp88;
                    spCC = sp8C;
                    spB4 = spA8;
                    spD0 = (s8) sp82;
                    var_f1 = M2C_BITWISE(f32, fn_80025960((u32) &sp50, (u32) &spB0));
                }
            }
        } else {
            var_f1 = M2C_BITWISE(f32, fn_800D335C((u32) &sp10, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A5D4));
        }
        M2C_FIELD(arg0, u8 *, 0xE0) = 3U;
        goto block_87;
    case 3:                                         /* switch 1 */
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    case 5:                                         /* switch 1 */
        if ((((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || (temp_r4_2 = (u8 *)&lbl_802A2E54 + 0x14, (((u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0xEE)) == (u8) *(temp_r4_2 + (s8) M2C_FIELD(arg0, u8 *, 0x17D))) == 0))) && ((s8) M2C_FIELD(arg0, u8 *, 0x17D) != (s8) M2C_FIELD(arg0, u8 *, 0xEE))) {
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
                    temp_f0_7 = M2C_FIELD(arg0, f32 *, 0x128);
                    var_f1 = temp_f1_8 * temp_f1_8;
                    ((s32)0);
                    if (lbl_8038A694 == (var_f1 + (temp_f0_7 * temp_f0_7))) {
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
        goto block_87;
    }
}
