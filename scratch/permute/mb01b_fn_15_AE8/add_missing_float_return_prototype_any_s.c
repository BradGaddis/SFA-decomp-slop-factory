#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_15_1ECC();                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_15_data_20;
__declspec(section ".data") extern f32 lbl_15_rodata_100;
__declspec(section ".data") extern f32 lbl_15_rodata_104;
__declspec(section ".data") extern f32 lbl_15_rodata_108;
__declspec(section ".data") extern f32 lbl_15_rodata_10C;
__declspec(section ".data") extern f32 lbl_15_rodata_110;
__declspec(section ".data") extern f32 lbl_15_rodata_114;
__declspec(section ".data") extern f32 lbl_15_rodata_118;
__declspec(section ".data") extern f32 lbl_15_rodata_120;
__declspec(section ".data") extern f32 lbl_15_rodata_124;
__declspec(section ".data") extern f32 lbl_15_rodata_128;
__declspec(section ".data") extern f32 lbl_15_rodata_12C;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_134;
__declspec(section ".data") extern f32 lbl_15_rodata_138;
__declspec(section ".data") extern f32 lbl_15_rodata_13C;
__declspec(section ".data") extern f32 lbl_15_rodata_140;
__declspec(section ".data") extern f32 lbl_15_rodata_144;
__declspec(section ".data") extern M2C_UNK lbl_15_rodata_B4;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_E8;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F0;
__declspec(section ".data") extern f32 lbl_15_rodata_F4;
__declspec(section ".data") extern f32 lbl_15_rodata_F8;
__declspec(section ".data") extern f32 lbl_15_rodata_FC;
extern volatile f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_15_AE8(void * __restrict arg0) {
    void *self = arg0;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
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
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f2;
    f32 var_f31;
    f32 var_f3;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_6;
    s16 temp_r0_8;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_7;
    u8 temp_r0;
    s32 var_r30;

    u32 saved_reg_f31;
    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_f25;
    *((s32 *) &var_f25) = saved_reg_f25;
    var_f26 = saved_reg_f26;
    var_f27 = saved_reg_f27;
    var_f28 = saved_reg_f28;
    var_f31 = saved_reg_f31;
    if ((u8) M2C_FIELD(self, u8 *, 0x130) != (u8) M2C_FIELD(self, u8 *, 0x12F)) {
        M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0x104) + lbl_15_rodata_E8);
        M2C_FIELD(self, u8 *, 0x130) = (u8) M2C_FIELD(self, u8 *, 0x12F);
        M2C_FIELD(self, s32 *, 0xC4) = 0x8002;
        if ((u8) M2C_FIELD(self, u8 *, 0x130) == 0xFF) {
            M2C_FIELD(self, s16 *, 0xF6) = 2;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x12D) = 0U;
            M2C_FIELD(self, s8 *, 0x138) = 1;
            M2C_FIELD(self, u8 *, 0x124) = 0xAU;
        }
    }
    if ((u8) M2C_FIELD(self, u8 *, 0x125) == 0) {
        temp_r0 = M2C_FIELD(self, u8 *, 0x124);
        switch (temp_r0) {                          /* switch 1 */
        case 0:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x144) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 1:                                     /* switch 1 */
            if (fn_800B4B2C() == 0) {
                M2C_FIELD(self, s8 *, 0x145) = 1;
                M2C_FIELD(self, s16 *, 0xF6) = 0;
                M2C_FIELD(self, s16 *, 0xF8) = 0;
                M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F0;
                M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
                M2C_FIELD(self, u8 *, 0x125) = 1U;
            }
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x138) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 3:                                     /* switch 1 */
        case 5:                                     /* switch 1 */
            M2C_FIELD(self, s8 *, 0x146) = 1;
            M2C_FIELD(self, s16 *, 0xF6) = 3;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F4;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 4:                                     /* switch 1 */
        case 6:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F8;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 7:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 4;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 8:                                     /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 0;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_F8;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x124) = 3U;
            break;
        case 10:                                    /* switch 1 */
        case 12:                                    /* switch 1 */
        case 14:                                    /* switch 1 */
        case 16:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 1;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_EC;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 11:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 5;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 13:                                    /* switch 1 */
        case 15:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 6;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            break;
        case 17:                                    /* switch 1 */
            M2C_FIELD(self, s16 *, 0xF6) = 4;
            M2C_FIELD(self, s16 *, 0xF8) = 0;
            M2C_FIELD(self, f32 *, 0xFC) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(self, u8 *, 0x124) = (u8) (M2C_FIELD(self, u8 *, 0x124) + 1);
            M2C_FIELD(self, u8 *, 0x125) = 1U;
            M2C_FIELD(self, u8 *, 0x124) = 0xAU;
            break;
        }
    }
    temp_r0_2 = M2C_FIELD(self, s16 *, 0xF6);
    if ((u32) temp_r0_2 <= 6U) {
        switch (temp_r0_2) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            M2C_FIELD(self, u8 *, 0x12D) = (u8) (M2C_FIELD(self, s32 *, 0xC4) == 0);
            if ((s16) M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) != 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8000;
                }
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
            }
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0xFC) == M2C_FIELD(self, f32 *, 0x104)) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1 = temp_f4 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2 = temp_f3 - M2C_FIELD(self, f32 *, 0x118);
            sp78 = lbl_15_rodata_C0;
            sp74 = temp_f1;
            sp70 = temp_f2;
            fn_8015ECE4(temp_f1, temp_f2, temp_f3, temp_f4);
            temp_f1_2 = fn_8003C370((s32) &lbl_15_rodata_108, (s32) &lbl_15_rodata_104, (s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_FC, ((s32)0));
            if (temp_f1_2 > lbl_15_rodata_C0) {
                if (temp_f1_2 > (lbl_15_rodata_10C * lbl_80385B00)) {

                }
                fn_8015E904(&sp70, &sp70);
                fn_8015E8DC(&sp70, &sp70, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp70);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp74);
                return;
            }
            break;
        case 1:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            if (M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) != 1) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8001;
                }
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
            }
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0xFC) == M2C_FIELD(self, f32 *, 0x104)) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_2 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_2 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_3 = temp_f4_2 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_2 = temp_f3_2 - M2C_FIELD(self, f32 *, 0x118);
            sp6C = lbl_15_rodata_C0;
            sp68 = temp_f1_3;
            sp64 = temp_f2_2;
            fn_8015ECE4(temp_f1_3, temp_f2_2, temp_f3_2, temp_f4_2);
            /* add `extern f32 fn_8003C370(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1_4 = fn_8003C370((s32) &lbl_15_rodata_108, (s32) &lbl_15_rodata_104, (s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_FC, ((s32)0));
            if (temp_f1_4 > lbl_15_rodata_C0) {
                if (temp_f1_4 > (lbl_15_rodata_10C * lbl_80385B00)) {

                }
                fn_8015E904(&sp64, &sp64);
                fn_8015E8DC(&sp64, &sp64, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp64);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp68);
                return;
            }
            break;
        case 2:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            if ((s16) M2C_FIELD(self, s16 *, 0xF8) == 0) {
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8009;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
            } else if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 1) {
                M2C_FIELD(self, u8 *, 0x125) = 0U;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f1_5 = lbl_15_rodata_C0 - M2C_FIELD(self, f32 *, 0x118);
            sp60 = lbl_15_rodata_C0;
            sp5C = lbl_15_rodata_C0 - M2C_FIELD(self, f32 *, 0x11C);
            sp58 = temp_f1_5;
            fn_8015ECE4(temp_f1_5, lbl_15_rodata_C0, ((s32)0), ((s32)0));
            temp_f1_6 = fn_8003C370((s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_C0, ((s32)0), ((s32)0), ((s32)0));
            if (temp_f1_6 > lbl_15_rodata_C0) {
                if (temp_f1_6 > (lbl_15_rodata_110 * lbl_80385B00)) {

                }
                fn_8015E904(&sp58, &sp58);
                fn_8015E8DC(&sp58, &sp58, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp58);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp5C);
                return;
            }
            break;
        case 3:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            M2C_FIELD(self, u8 *, 0x12D) = (u8) (M2C_FIELD(self, s32 *, 0xC4) == 0);
            temp_r0_3 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r0_3) {                    /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                M2C_FIELD(self, s32 *, 0x108) = 0;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                /* fallthrough */
            case 1:                                 /* switch 3 */
                M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x100) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0x100) == lbl_15_rodata_C0) {
                    M2C_FIELD(self, u8 *, 0x126) = (u8) (M2C_FIELD(self, u8 *, 0x126) | (0x11 << M2C_FIELD(self, s32 *, 0x108)));
                    M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
                    if ((s32) M2C_FIELD(self, s32 *, 0x108) < 4) {
                        M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_114;
                    } else {
                        M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_EC;
                        M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    }
                }
                break;
            case 2:                                 /* switch 3 */
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0xFC) == M2C_FIELD(self, f32 *, 0x104)) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_3 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_3 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_7 = temp_f4_3 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_3 = temp_f3_3 - M2C_FIELD(self, f32 *, 0x118);
            *((s32 *) &sp54) = lbl_15_rodata_C0;
            sp50 = temp_f1_7;
            sp4C = temp_f2_3;
            fn_8015ECE4(temp_f1_7, temp_f2_3, temp_f3_3, temp_f4_3);
            temp_f1_8 = fn_8003C370((s32) &lbl_15_rodata_108, (s32) &lbl_15_rodata_104, (s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_FC, ((s32)0));
            if (temp_f1_8 > lbl_15_rodata_C0) {
                if (temp_f1_8 > (lbl_15_rodata_10C * lbl_80385B00)) {

                }
                fn_8015E904(&sp4C, &sp4C);
                fn_8015E8DC(&sp4C, &sp4C, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp4C);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp50);
                return;
            }
            break;
        case 4:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            M2C_FIELD(self, u8 *, 0x12D) = 0U;
            temp_r3 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r3) {                      /* switch 4; irregular */
            default:                                /* switch 4 */
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (temp_r3 + 1);
                break;
            case 3:                                 /* switch 4 */
                temp_r0_4 = M2C_FIELD(self, s32 *, 0xC4);
                if ((temp_r0_4 == 0) || (temp_r0_4 == 1)) {
                    M2C_FIELD(self, u8 *, 0x127) = 1U;
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8003;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 4:                                 /* switch 4 */
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 4) {
                    if ((u8) M2C_FIELD(self, u8 *, 0x131) >= 8U) {
                        M2C_FIELD(self, s8 *, 0x12C) = 1;
                    }
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 5:                                 /* switch 4 */
                if ((u8) M2C_FIELD(self, u8 *, 0x127) == 0) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8005;
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 6:                                 /* switch 4 */
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 0) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_r3_2 = M2C_FIELD(self, s16 *, 0xF8);
            temp_r0_5 = 2 & ((s32) ~((temp_r3_2 - 2) | (2 - temp_r3_2)) >> 0x1F);
            switch (temp_r0_5) {                    /* switch 5; irregular */
            case 0:                                 /* switch 5 */
                var_f27 = lbl_15_rodata_C0;
                var_f31 = lbl_15_rodata_118;
                var_f26 = var_f27;
                var_f25 = var_f27;
                break;
            case 1:                                 /* switch 5 */
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f27 = lbl_15_rodata_C0;
                var_f31 = lbl_15_rodata_100;
                break;
            case 2:                                 /* switch 5 */
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f27 = lbl_15_rodata_C0;
                var_f31 = lbl_15_rodata_118;
                break;
            case 3:                                 /* switch 5 */
                var_f27 = lbl_15_rodata_C0;
                var_f25 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f31 = lbl_15_rodata_120;
                break;
            }
            temp_f1_9 = var_f26 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_4 = var_f25 - M2C_FIELD(self, f32 *, 0x118);
            sp44 = temp_f1_9;
            sp40 = temp_f2_4;
            sp48 = var_f27 - lbl_15_rodata_C0;
            temp_f1_10 = fn_8003C370((s32) &lbl_15_rodata_100, (s32) (u32) (u64) fn_8015ECE4(temp_f1_9, temp_f2_4, ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
            if (temp_f1_10 > lbl_15_rodata_C0) {
                ((s32)0);
                if ((var_f31 == lbl_15_rodata_C0) && (temp_f1_10 > (lbl_15_rodata_124 * var_f31 * lbl_80385B00))) {

                }
                fn_8015E904(&sp40, &sp40);
                fn_8015E8DC(&sp40, &sp40, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp40);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp44);
                return;
            }
            break;
        case 5:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 0;
            temp_r0_6 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r0_6) {                    /* switch 6; irregular */
            case 0:                                 /* switch 6 */
                M2C_FIELD(self, s32 *, 0xC4) = 0x8006;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                break;
            case 1:                                 /* switch 6 */
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0xFC) == lbl_15_rodata_F0) {
                    M2C_FIELD(self, s8 *, 0x149) = 1;
                    M2C_FIELD(self, s8 *, 0x128) = 1;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    sp7C = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 0);
                    sp80 = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 4);
                    sp84 = M2C_FIELD(&lbl_15_rodata_B4, s32 *, 8);
                    fn_800D335C((u32) &sp20, (u32) &lbl_80386170, 0U, 0xCCU, (u32) &sp7C, 0U, 0U, 1U, lbl_15_rodata_EC);
                    sp18 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp1C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2718(&sp18, (s32) &lbl_15_rodata_128);
                    sp10 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp14 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D22B4(&sp10, (s32) &lbl_15_rodata_12C, (s32) &lbl_15_rodata_C0);
                    sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D235C(&sp8);
                }
                break;
            case 2:                                 /* switch 6 */
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0xFC) == lbl_15_rodata_134) {
                    M2C_FIELD(self, s8 *, 0x128) = 2;
                }
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 7) {
                    var_r30 = 0;
                    do {
                        fn_15_1ECC(self, var_r30);
                        var_r30 += 1;
                    } while (var_r30 < 0x1E);
                    if ((u8) M2C_FIELD(self, u8 *, 0xF5) != 0) {
                        fn_800547E8(M2C_FIELD(self, s32 *, 0xC8), (s32) &lbl_15_data_20, 1, ((s32)0));
                    }
                    M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                    fn_80091E9C(0x58U, 0U, 0U, 0U, lbl_15_rodata_EC, lbl_15_rodata_C0);
                }
                break;
            case 3:                                 /* switch 6 */
                var_f3 = lbl_15_rodata_EC;
                M2C_FIELD(self, f32 *, 0x100) = (f32) ((lbl_80385B08 * lbl_15_rodata_130) + M2C_FIELD(self, f32 *, 0x100));
                temp_f0 = M2C_FIELD(self, f32 *, 0x100);
                if (temp_f0 > var_f3) {

                } else {
                    var_f3 = temp_f0;
                }
                M2C_FIELD(self, f32 *, 0x100) = var_f3;
                M2C_FIELD(self, f32 *, 0x110) = fn_8003C180(1, (s32) &lbl_15_rodata_138, (s32) &lbl_15_rodata_C0, ((s32)0));
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0x100) == lbl_15_rodata_EC) {
                    M2C_FIELD(self, s8 *, 0x14A) = 1;
                    M2C_FIELD(self, s8 *, 0x12C) = 1;
                    M2C_FIELD(self, s8 *, 0x12E) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 4:                                 /* switch 6 */
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0xFC) == lbl_15_rodata_13C) {
                    M2C_FIELD(self, s32 *, 0xC4) = 0x8008;
                    if ((u8) M2C_FIELD(self, u8 *, 0xF5) != 0) {
                        fn_800547D4((void *) M2C_FIELD(self, s32 *, 0xC8), 1, (s32) &lbl_15_rodata_F8);
                    }
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s8 *, 0x12E) = 0;
                    M2C_FIELD(self, s8 *, 0x14B) = 1;
                    M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_15_rodata_C0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 5:                                 /* switch 6 */
                var_f2 = lbl_15_rodata_EC;
                M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x100) + lbl_80385B08);
                temp_f0_2 = M2C_FIELD(self, f32 *, 0x100);
                if (temp_f0_2 > var_f2) {

                } else {
                    var_f2 = temp_f0_2;
                }
                M2C_FIELD(self, f32 *, 0x100) = var_f2;
                M2C_FIELD(self, f32 *, 0x110) = fn_8003C180(1, (s32) &lbl_15_rodata_C0, (s32) &lbl_15_rodata_138, ((s32)0));
                if ((s32) M2C_FIELD(self, s32 *, 0xC4) == 1) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_r3_3 = M2C_FIELD(self, s16 *, 0xF8);
            temp_r0_7 = 3 & ((s32) ~((temp_r3_3 - 5) | (5 - temp_r3_3)) >> 0x1F);
            switch (temp_r0_7) {                    /* switch 7; irregular */
            case 0:                                 /* switch 7 */
                var_f25 = lbl_15_rodata_C0;
                var_f28 = lbl_15_rodata_118;
                var_f26 = var_f25;
                var_f27 = var_f25;
                break;
            case 1:                                 /* switch 7 */
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f25 = lbl_15_rodata_C0;
                var_f28 = lbl_15_rodata_100;
                break;
            case 2:                                 /* switch 7 */
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f25 = lbl_15_rodata_C0;
                var_f28 = lbl_15_rodata_118;
                break;
            case 3:                                 /* switch 7 */
                var_f25 = lbl_15_rodata_C0;
                var_f27 = -M2C_FIELD(self, f32 *, 0xD0);
                var_f26 = M2C_FIELD(self, f32 *, 0xD4);
                var_f28 = lbl_15_rodata_120;
                break;
            }
            temp_f1_11 = var_f26 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_5 = var_f27 - M2C_FIELD(self, f32 *, 0x118);
            sp38 = temp_f1_11;
            sp34 = temp_f2_5;
            sp3C = var_f25 - lbl_15_rodata_C0;
            temp_f1_12 = fn_8003C370((s32) &lbl_15_rodata_100, (s32) (u32) (u64) fn_8015ECE4(temp_f1_11, temp_f2_5, ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
            if (temp_f1_12 > lbl_15_rodata_C0) {
                ((s32)0);
                if ((var_f28 == lbl_15_rodata_C0) && (temp_f1_12 > (lbl_15_rodata_124 * var_f28 * lbl_80385B00))) {

                }
                fn_8015E904(&sp34, &sp34);
                fn_8015E8DC(&sp34, &sp34, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp34);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp38);
                return;
            }
            break;
        case 6:                                     /* switch 2 */
            M2C_FIELD(self, s8 *, 0x12A) = 1;
            temp_r0_8 = M2C_FIELD(self, s16 *, 0xF8);
            switch (temp_r0_8) {                    /* switch 8; irregular */
            case 0:                                 /* switch 8 */
                M2C_FIELD(self, s8 *, 0x14C) = 1;
                M2C_FIELD(self, s8 *, 0x12C) = 1;
                M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                break;
            case 1:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_130) {
                    M2C_FIELD(self, s8 *, 0x129) = 1;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 2:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_140) {
                    M2C_FIELD(self, s8 *, 0x12C) = 0;
                    M2C_FIELD(self, s16 *, 0xF8) = (s16) (M2C_FIELD(self, s16 *, 0xF8) + 1);
                }
                break;
            case 3:                                 /* switch 8 */
                if (M2C_FIELD(self, f32 *, 0xFC) > lbl_15_rodata_144) {
                    M2C_FIELD(self, u8 *, 0x125) = 0U;
                }
                break;
            }
            M2C_FIELD(self, f32 *, 0xFC) = (f32) (M2C_FIELD(self, f32 *, 0xFC) + lbl_80385B08);
            temp_f4_4 = M2C_FIELD(self, f32 *, 0xD4);
            temp_f3_4 = -M2C_FIELD(self, f32 *, 0xD0);
            temp_f1_13 = temp_f4_4 - M2C_FIELD(self, f32 *, 0x11C);
            temp_f2_6 = temp_f3_4 - M2C_FIELD(self, f32 *, 0x118);
            sp30 = lbl_15_rodata_C0;
            sp2C = temp_f1_13;
            sp28 = temp_f2_6;
            fn_8015ECE4(temp_f1_13, temp_f2_6, temp_f3_4, temp_f4_4);
            temp_f1_14 = fn_8003C370((s32) &lbl_15_rodata_108, (s32) &lbl_15_rodata_104, (s32) &lbl_15_rodata_100, (s32) &lbl_15_rodata_FC, ((s32)0));
            if (temp_f1_14 > lbl_15_rodata_C0) {
                if (temp_f1_14 > (lbl_15_rodata_10C * lbl_80385B00)) {

                }
                fn_8015E904(&sp28, &sp28);
                fn_8015E8DC(&sp28, &sp28, ((s32)0));
                M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + sp28);
                M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + sp2C);
            }
            break;
        }
    }
}
