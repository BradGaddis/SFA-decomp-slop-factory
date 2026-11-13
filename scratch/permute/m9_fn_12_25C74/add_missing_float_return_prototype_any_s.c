#include "types.h"

M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
f32 fn_8001475C(void *, void *);                    /* extern */
extern void fn_12_23460();
extern void fn_12_23464();
extern void fn_12_23468();
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2D4;
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_CF8;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern const f32 lbl_12_rodata_D54;
__declspec(section ".data") extern const f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f64 lbl_12_rodata_D68;
__declspec(section ".data") extern f32 lbl_12_rodata_D80;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern f32 lbl_12_rodata_DA0;
__declspec(section ".data") extern f32 lbl_12_rodata_DA4;
__declspec(section ".data") extern f32 lbl_12_rodata_DC0;
__declspec(section ".data") extern f32 lbl_12_rodata_E44;
__declspec(section ".data") extern f32 lbl_12_rodata_E4C;
__declspec(section ".data") extern f32 lbl_12_rodata_E8C;
__declspec(section ".data") extern f32 lbl_12_rodata_E94;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_EC0;
__declspec(section ".data") extern f32 lbl_12_rodata_EC4;
__declspec(section ".data") extern f32 lbl_12_rodata_ECC;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern M2C_UNK lbl_80386170;

void fn_12_25C74(u8 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    s16 spB4;
    s16 spB2;
    s16 spB0;
    u16 spAC;
    s32 spA8;                                       /* compiler-managed */
    M2C_UNK spA0;
    M2C_UNK unkspAA;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    M2C_UNK sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    M2C_UNK sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    void *temp_r3_3;
    M2C_UNK sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    f32 temp_f1_4;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 sp20;
    f32 temp_f2;
    f32 var_f1;
    f64 var_f1_2;
    s16 temp_r0;
    s16 temp_r3_12;
    s32 temp_r30;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6_2;
    s32 temp_ret;
    s32 var_r27;
    s32 var_r28;
    s32 var_r30;
    u32 *temp_r3_15;
    u32 *temp_r6;
    u32 temp_r3_14;
    u8 var_r4;
    u8 *temp_r28;
    void *temp_r3;
    void *temp_r3_10;
    void *temp_r3_11;
    u8 *temp_r3_13;
    void *temp_r3_2;
    M2C_UNK sp40;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;
    u8 *temp_r5;
    void *temp_r5_2;

    temp_r28 = M2C_FIELD(arg0, void **, 0x10);
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x194);
        M2C_FIELD(arg0, void **, 0x194) = (void *) M2C_FIELD(arg0, void **, 0x190);
        M2C_FIELD(arg0, void **, 0x190) = (void *) M2C_FIELD(arg0, void **, 0x18C);
        M2C_FIELD(arg0, void **, 0x18C) = (void *) M2C_FIELD(arg0, void **, 0x188);
        M2C_FIELD(arg0, void **, 0x188) = (void *) M2C_FIELD(arg0, void **, 0x184);
        M2C_FIELD(arg0, void **, 0x184) = (void *) M2C_FIELD(arg0, void **, 0x180);
        M2C_FIELD(arg0, void **, 0x180) = (void *) M2C_FIELD(arg0, void **, 0x17C);
        M2C_FIELD(arg0, void **, 0x17C) = (void *) M2C_FIELD(arg0, void **, 0x178);
        M2C_FIELD(arg0, void **, 0x178) = (void *) M2C_FIELD(arg0, void **, 0x174);
        M2C_FIELD(arg0, void **, 0x174) = (void *) M2C_FIELD(arg0, void **, 0x16C);
        M2C_FIELD(arg0, void **, 0x16C) = temp_r3;
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x16C);
        if (temp_r3_2 != NULL) {
            M2C_FIELD(temp_r3_2, void **, 0x2D8) = (void *) (arg0 + 0x16C);
        }
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x174);
        if (temp_r3_3 != NULL) {
            M2C_FIELD(temp_r3_3, void **, 0x2D8) = (void *) (arg0 + 0x174);
        }
        temp_r3_4 = M2C_FIELD(arg0, void **, 0x178);
        if (temp_r3_4 != NULL) {
            M2C_FIELD(temp_r3_4, void **, 0x2D8) = (void *) (arg0 + 0x178);
        }
        temp_r3_5 = M2C_FIELD(arg0, void **, 0x17C);
        if (temp_r3_5 != NULL) {
            M2C_FIELD(temp_r3_5, void **, 0x2D8) = (void *) (arg0 + 0x17C);
        }
        temp_r3_6 = M2C_FIELD(arg0, void **, 0x180);
        if (temp_r3_6 != NULL) {
            M2C_FIELD(temp_r3_6, void **, 0x2D8) = (void *) (arg0 + 0x180);
        }
        temp_r3_7 = M2C_FIELD(arg0, void **, 0x184);
        if (temp_r3_7 != NULL) {
            M2C_FIELD(temp_r3_7, void **, 0x2D8) = (void *) (arg0 + 0x184);
        }
        temp_r3_8 = M2C_FIELD(arg0, void **, 0x188);
        if (temp_r3_8 != NULL) {
            M2C_FIELD(temp_r3_8, void **, 0x2D8) = (void *) (arg0 + 0x188);
        }
        temp_r3_9 = M2C_FIELD(arg0, void **, 0x18C);
        if (temp_r3_9 != NULL) {
            M2C_FIELD(temp_r3_9, void **, 0x2D8) = (void *) (arg0 + 0x18C);
        }
        temp_r3_10 = M2C_FIELD(arg0, void **, 0x190);
        if (temp_r3_10 != NULL) {
            M2C_FIELD(temp_r3_10, void **, 0x2D8) = (void *) (arg0 + 0x190);
        }
        temp_r3_11 = M2C_FIELD(arg0, void **, 0x194);
        if (temp_r3_11 != NULL) {
            M2C_FIELD(temp_r3_11, void **, 0x2D8) = (void *) (arg0 + 0x194);
        }
        temp_r3_12 = M2C_FIELD(arg0, s16 *, 0x198);
        if (temp_r3_12 < 9) {
            M2C_FIELD(arg0, s16 *, 0x198) = (s16) (temp_r3_12 + 1);
        }
        temp_r3_13 = M2C_FIELD(arg0, void **, 0x16C);
        if (temp_r3_13 != NULL) {
            fn_800940CC((u32) (temp_r3_13 + 0x38), (u32) (arg0 + 0x144), (u32) (&lbl_80230734 + 0x174), farg0, farg1, farg2, farg3, farg4, farg5);
            fn_80094654(lbl_12_rodata_D54);
        }
        M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(temp_r28, f32 *, 0x118);
        M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(temp_r28, f32 *, 0x11C);
        M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(temp_r28, f32 *, 0x120);
        M2C_FIELD(arg0, s16 *, 0x10C) = (s16) M2C_FIELD(temp_r28, s16 *, 0x130);
        M2C_FIELD(arg0, s16 *, 0x10E) = (s16) M2C_FIELD(temp_r28, s16 *, 0x132);
        M2C_FIELD(arg0, s16 *, 0x110) = (s16) M2C_FIELD(temp_r28, s16 *, 0x134);
        var_f1 = fn_8001475C(arg0 + 0x114, temp_r28 + 0x144);
        var_r27 = 0;
        do {
            var_f1 = M2C_BITWISE(f32, fn_800134B4(var_f1));
            var_r27 += 1;
        } while (var_r27 < 0xE);
        spB0 = 0;
        spB2 = 0;
        spB4 = 0;
        fn_80013454(M2C_BITWISE(f32, fn_800135E8(M2C_FIELD(arg0, s32 *, 0x170) + 0x278, (s32) &spB0, 0, 0)));
        M2C_FIELD(arg0, f32 *, 0x80) = spC4;
        M2C_FIELD(arg0, f32 *, 0x84) = spC8;
        M2C_FIELD(arg0, f32 *, 0x88) = spCC;
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) spB0;
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) spB2;
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) spB4;
        temp_f1 = M2C_BITWISE(f32, fn_80014E84((u32) (arg0 + 0x40), (u32) &spB0, 0U, (u32) &spC4));
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x19A);
        if ((u32) temp_r0 <= 9U) {
            switch (temp_r0) {
            case 0:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                break;
            case 1:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                if (M2C_FIELD(arg0, s16 *, 0x19C) != 0) {
                    fn_800D335C((u32) &spA0, (u32) &lbl_80386170, (u32) temp_r28, 0x26EU, 0U, 0U, 0U, 1U, lbl_12_rodata_D58);
                    sp98 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp9C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2EF8(&sp98, (s32) (temp_r28 + 0x40));
                    sp90 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp94 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D32DC(&sp90, 0, (s32) &lbl_12_rodata_D4C, M2C_FIELD(&lbl_80386170, s32 *, 0));
                    sp88 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp8C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D24DC(&sp88);
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x165) != 0) {
                    M2C_FIELD(arg0, s16 *, 0x19A) = 2;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 1;
                }
                break;
            case 2:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 0;
                break;
            case 7:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                if (M2C_FIELD(arg0, s16 *, 0x19C) != 0) {
                    fn_800D335C((u32) &sp80, (u32) &lbl_80386170, (u32) temp_r28, 0x26FU, 0U, 0U, 0U, 1U, lbl_12_rodata_DA0);
                    sp78 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp7C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D2EF8(&sp78, (s32) (temp_r28 + 0x40));
                    sp70 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp74 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D32DC(&sp70, 0, M2C_FIELD(&lbl_80386170, s32 *, 0), (s32) &lbl_80386170);
                    sp68 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                    sp6C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                    fn_800D24DC(&sp68);
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x165) != 0) {
                    M2C_FIELD(arg0, s16 *, 0x19A) = 0;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 1;
                }
                break;
            case 3:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                if ((s16) M2C_FIELD(arg0, s16 *, 0x14A) == 4) {
                    M2C_FIELD(arg0, s16 *, 0x19A) = 2;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 1;
                }
                break;
            case 4:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 0;
                if ((s16) M2C_FIELD(arg0, s16 *, 0x14A) == 7) {
                    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1A0);
                    if (temp_r4 <= 0) {
                        fn_80013454(temp_f1);
                        fn_800131C4(&spB8, (u8 *)&lbl_12_data_D68 + 0x20C, M2C_FIELD(arg0, s32 *, 0x170) + 0x248);
                        temp_r3_14 = fn_8003D1D4((u32) &lbl_802B2900, (u32) arg0, -1U, 0x400U);
                        if (temp_r3_14 != 0) {
                            M2C_FIELD(temp_r3_14, s16 *, 0xE) = 0x110;
                            M2C_FIELD(temp_r3_14, M2C_UNK **, 0x1C) = &lbl_12_rodata_EC0;
                            M2C_FIELD(temp_r3_14, M2C_UNK **, 0x20) = (M2C_UNK *) &fn_12_23468;
                            M2C_FIELD(temp_r3_14, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_14, u16 *, 6) | 1);
                            M2C_FIELD(temp_r3_14, M2C_UNK **, 0x2C) = (M2C_UNK *) &fn_12_23464;
                            M2C_FIELD(temp_r3_14, M2C_UNK **, 0x28) = (M2C_UNK *) &fn_12_23460;
                            M2C_FIELD(temp_r3_14, s32 *, 0x108) = 0xB400;
                            M2C_FIELD(temp_r3_14, f32 *, 0x10C) = (f32) lbl_12_rodata_D54;
                            M2C_FIELD(temp_r3_14, f32 *, 0xC0) = spC4;
                            M2C_FIELD(temp_r3_14, f32 *, 0xC4) = spC8;
                            M2C_FIELD(temp_r3_14, f32 *, 0xC8) = spCC;
                            M2C_FIELD(temp_r3_14, f32 *, 0xCC) = (f32) (spB8 * lbl_12_rodata_E4C);
                            M2C_FIELD(temp_r3_14, f32 *, 0xD0) = (f32) (spBC * lbl_12_rodata_E4C);
                            M2C_FIELD(temp_r3_14, f32 *, 0xD4) = (f32) (spC0 * lbl_12_rodata_E4C);
                            sp8 = 0;
                            spA = 0;
                            spC = 0;
                            fn_800139B8(temp_r3_14 + 0xD8, (s32) &sp8, 0, temp_r3_14 + 0xC0);
                            M2C_FIELD(temp_r3_14, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0xC0);
                            M2C_FIELD(temp_r3_14, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0xC4);
                            M2C_FIELD(temp_r3_14, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0xC8);
                            M2C_FIELD(temp_r3_14, s32 *, 0x90) = (s32) sp8;
                            M2C_FIELD(temp_r3_14, s32 *, 0x94) = (s32) spA;
                            M2C_FIELD(temp_r3_14, s32 *, 0x98) = (s32) spC;
                            fn_80011CCC(temp_r3_14 + 0x40, temp_r3_14 + 0xD8);
                            fn_800D335C((u32) &sp10, (u32) &lbl_80386170, temp_r3_14, 0x272U, 0U, 0U, 0U, 1U, lbl_12_rodata_EC4);
                            sp18 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                            sp1C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                            fn_800D2EF8(&sp18, temp_r3_14 + 0x40);
                            sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                            sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                            fn_800D245C(&sp20);
                            sp28 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                            sp2C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                            fn_800E8808(&sp28);
                        }
                        temp_r3_15 = M2C_FIELD(arg0, u32 **, 0x1D8);
                        var_r4 = 0;
                        if ((temp_r3_15 != NULL) && ((u32) *temp_r3_15 == (u32) M2C_FIELD(arg0, u32 *, 0x1DC))) {
                            var_r4 = 1;
                        }
                        if (!var_r4) {
                            fn_800D335C((u32) &sp60, (u32) (arg0 + 0x1D8), (u32) arg0, 0xF3U, (u32) ((u8 *)&lbl_12_data_D68 + 0x200), 0U, 0U, 1U, lbl_12_rodata_D9C);
                            sp58 = M2C_FIELD(arg0, u32 **, 0x1D8);
                            sp5C = M2C_FIELD(arg0, u32 *, 0x1DC);
                            fn_800D2E78(&sp58, M2C_FIELD(arg0, s32 *, 0x170) + 0x248);
                            sp50 = M2C_FIELD(arg0, u32 **, 0x1D8);
                            sp54 = M2C_FIELD(arg0, u32 *, 0x1DC);
                            fn_800D245C(&sp50);
                        }
                        temp_r6 = M2C_FIELD(arg0, u32 **, 0x1D8);
                        sp48 = temp_r6;
                        sp4C = M2C_FIELD(arg0, u32 *, 0x1DC);
                        fn_800D32DC(&sp48, 0, (s32) &lbl_12_rodata_ECC, (s32) temp_r6);
                        M2C_FIELD(arg0, s32 *, 0x1A0) = 0x400;
                    } else {
                        M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (temp_r4 - lbl_80385AFC);
                    }
                }
                if ((s16) M2C_FIELD(arg0, s16 *, 0x14A) == 4) {
                    M2C_FIELD(arg0, s16 *, 0x19A) = 2;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 1;
                }
                break;
            case 5:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 0;
                break;
            case 6:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 0;
                if ((s8) M2C_FIELD(arg0, u8 *, 0x165) != 0) {
                    M2C_FIELD(arg0, s16 *, 0x19A) = 2;
                    M2C_FIELD(arg0, s16 *, 0x19C) = 1;
                }
                break;
            case 8:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                break;
            case 9:
                M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
                if (fn_80015AFC(0) < 0x14) {
                    temp_r30 = (s32) (fn_80015AFC(0) * 0xE) >> 8;
                    fn_800D335C((u32) &sp40, 0U, 0U, 0x234U, M2C_FIELD(arg0, s32 *, 0x170) + ((temp_r30 * 0x30) + 0x5C), 0U, 0U, 1U, (lbl_12_rodata_DC0 * (f32) fn_80015AFC(0)) + lbl_12_rodata_D80);
                }
                break;
            }
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x1AC) != 0U) {
            M2C_FIELD(arg0, s16 *, 0x1D2) = 1;
        }
        if (M2C_FIELD(arg0, s16 *, 0x1D2) == 0) {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0x4820;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        } else {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        }
        if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
            fn_80013454(M2C_ERROR(/* Read from unset register $f1 */));
            fn_8008A6F4(&spC4, (s32) &lbl_12_rodata_E44);
        }
        if (((s16) M2C_FIELD(arg0, s16 *, 0x19A) == 3) && (((temp_r5 = (u8 *)&lbl_12_data_D68 + 0x224, temp_r6_2 = M2C_FIELD(arg0, s16 *, 0x19E) * 8, temp_f2 = M2C_FIELD(arg0, f32 *, 0x15C), ((temp_f2 > (f32) *(temp_r5 + temp_r6_2)) != 0)) && (temp_f2 < (f32) M2C_FIELD((temp_r5 + temp_r6_2), s16 *, 2))) || ((temp_r5_2 = (u8 *)&lbl_12_data_D68 + 0x224 + temp_r6_2, ((temp_f2 > (f32) M2C_FIELD(temp_r5_2, s16 *, 4)) != 0)) && (temp_f2 < (f32) M2C_FIELD(temp_r5_2, s16 *, 6))))) {
            temp_f1_2 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x80);
            spC4 = temp_f1_2;
            temp_f1_3 = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x84);
            spC8 = temp_f1_3;
            spCC = M2C_FIELD(&lbl_12_bss_2D4, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x88);
            if (((temp_f1_2 * temp_f1_2) + (temp_f1_3 * temp_f1_3)) < lbl_12_rodata_E8C) {
                fn_8001F670((u32) M2C_FIELD(arg0, void **, 0x10), 0xA0U);
                spA8 = M2C_FIELD(&lbl_12_rodata_CF8, s32 *, 0);
                temp_f1_4 = (spC4 * spC4) + (spCC * spCC);
                spAC = M2C_FIELD(&lbl_12_rodata_CF8, u16 *, 4);
                if (lbl_12_rodata_D58 == temp_f1_4) {
                    var_f1_2 = lbl_12_rodata_D68;
                } else {
                    var_f1_2 = (f64) temp_f1_4 * __frsqrte(temp_f1_4);
                }
                spA8 = -fn_8015F1BC(-spC8, (f32) var_f1_2);
                unkspAA = fn_8015F1BC(-spC4, -spCC);
                fn_800D335C((u32) &sp38, (u32) &lbl_80386170, 0U, 0x140U, (u32) &lbl_12_bss_2D4, (u32) &spA8, 4U, 1U, lbl_12_rodata_E94);
                sp30 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                sp34 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                fn_800D21CC(&sp30, 0);
            }
        }
        if (((s16) M2C_FIELD(arg0, s16 *, 0x19A) == 4) && ((s16) M2C_FIELD(arg0, s16 *, 0x14A) == 7)) {
            if (M2C_FIELD(arg0, s16 *, 0x1D4) < 0) {
                M2C_FIELD(arg0, s16 *, 0x1D4) = fn_80091E9C(0x1DU, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x1D4) = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x1D4), lbl_12_rodata_DA4);
        }
        M2C_FIELD(arg0, s16 *, 0x19C) = 0;
        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x1A8);
        if (temp_r4_2 > 0) {
            M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) (temp_r4_2 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1A8) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1A4) + lbl_80385AFC);
        fn_8001FDE0(arg0);
        if ((s16) M2C_FIELD(temp_r28, s16 *, 0x174) == 0xD) {
            var_r30 = 0;
            var_r28 = 0;
            do {
                /* add `extern f32 fn_80015AFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_80015AFC(0);
                if (temp_ret < 0x40) {
                    fn_800969D0(0x18U, M2C_FIELD(arg0, s32 *, 0x170) + (var_r28 + 0x5C), M2C_BITWISE(f32, temp_ret));
                }
                var_r30 += 1;
                var_r28 += 0x30;
            } while (var_r30 < 0xE);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
