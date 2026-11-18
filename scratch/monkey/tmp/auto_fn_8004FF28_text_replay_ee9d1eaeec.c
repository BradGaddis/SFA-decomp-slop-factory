#include "types.h"

typedef struct S_auto_fn_8004FF28_text_0 {
    u8 pad_000[0x30];
    f32 f_030;
    u8 pad_034[0x4C];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x5A];
    u8 f_0E6;
    u8 pad_0E7[0x29];
    f32 f_110;
    u8 pad_114[0x1BC];
    u8 f_2D0;
    u8 pad_2D1[0x7];
    f32 f_2D8;
    f32 f_2DC;
    f32 f_2E0;
    f32 f_2E4;
    u8 pad_2E8[0x10];
    f32 f_2F8;
    f32 f_2FC;
    u8 pad_300[0x4];
    s32 f_304;
    u8 pad_308[0x2C];
    u8 f_334;
    u8 pad_335[0x1];
    u8 f_336;
} S_auto_fn_8004FF28_text_0;
typedef struct S_auto_fn_8004FF28_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_8004FF28_text_1;
extern f32 fn_8003C370();
extern f32 fn_80061F84();
extern f32 fn_8015ECE4();
extern f64 fn_8015EFD0();
extern void fn_8003C4D4();
extern void fn_800421E4();
extern void fn_8004600C();
extern void fn_800D335C();
extern void fn_8015E874();
extern void fn_8015E8A8();
extern void fn_8015E8DC();
extern void fn_8015E904();
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_8038782C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387864;
extern const f32 lbl_80387898;
extern const f32 lbl_803878A0;
extern const f32 lbl_80387908;
extern const f32 lbl_8038790C;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern u8 lbl_80227990[];

s32 fn_8004FF28(S_auto_fn_8004FF28_text_0 *arg0, S_auto_fn_8004FF28_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u32 sp150;
    u32 sp154;
    u32 sp1C;
    u32 sp20;
    u32 sp28;
    u32 sp2C;
    u32 sp34;
    u32 sp38;
    u32 spE4;
    u32 spE8;
    u32 spEC;
    M2C_UNK sp158;
    f32 sp14C;
    M2C_UNK sp144;
    M2C_UNK sp110;
    M2C_UNK spDC;
    M2C_UNK spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    M2C_UNK sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    M2C_UNK sp6C;
    M2C_UNK sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    M2C_UNK sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp30;
    f32 sp24;
    f32 sp18;
    s16 sp12;
    s16 sp10;
    M2C_UNK sp8;
    f32 *temp_r3;
    f32 *temp_r3_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 var_f30;
    f32 var_f31;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;

    var_f31 = fn_80061F84((s32) &arg0->f_080, lbl_80387830, lbl_80387898);
    if (var_f31 >= lbl_8038780C) {
        temp_f8 = arg1->f_000;
        temp_f5 = arg1->f_004;
        temp_f6 = arg1->f_008;
        temp_f30 = -((temp_f6 * sp154) - ((-temp_f8 * sp14C) - (temp_f5 * sp150)));
        temp_f3 = (lbl_80387814 * sp14C * temp_f30) + temp_f8;
        temp_f2 = (lbl_80387814 * sp150 * temp_f30) + temp_f5;
        temp_f1 = (lbl_80387814 * sp154 * temp_f30) + temp_f6;
        sp9C = temp_f3;
        spA0 = temp_f2;
        spA4 = temp_f1;
        if (var_f31 > lbl_8038780C) {
            if (arg0->f_110 > lbl_8038780C) {
                temp_f1_2 = fn_8003C370(lbl_8038780C, lbl_80387810, lbl_8038782C, lbl_8038782C, var_f31);
                var_f31 = temp_f1_2;
                fn_8015E8DC(&sp90, arg1, temp_f1_2);
                temp_r3 = &arg0->f_080;
                fn_8015E8A8(temp_r3, temp_r3, &sp90);
            } else {
                sp84 = temp_f3 * var_f31;
                sp88 = temp_f2 * var_f31;
                sp8C = temp_f1 * var_f31;
                sp78 = temp_f8 * var_f31;
                sp7C = temp_f5 * var_f31;
                sp80 = temp_f6 * var_f31;
                fn_8015E8A8(&sp6C, &sp84, &sp78);
                temp_f29 = fn_8015ECE4(&sp6C) * lbl_80387830;
                var_f31 = fn_8003C370(lbl_8038780C, lbl_80387810, lbl_8038782C, lbl_8038782C, var_f31);
                fn_8015E904(&sp60, &sp6C);
                fn_8015E8DC(&sp90, &sp60, var_f31 * temp_f29);
                temp_r3_2 = &arg0->f_080;
                fn_8015E874(temp_r3_2, temp_r3_2, &sp90);
            }
        }
        arg0->f_2F8 -= lbl_80385B08;
        if (arg0->f_2F8 < lbl_8038780C) {
            fn_8003C4D4((u32) &sp10, (u32) &sp14C);
            sp10 = -sp10;
            sp12 += 0x8000;
            fn_800D335C((s32) &sp8, 0, 0, 0x127, (s32) &sp158, (s32) &sp10, 4, 1, lbl_80387814);
            arg0->f_2F8 = lbl_8038790C;
        }
        if ((sp150 > -fn_8015EFD0(0x2000)) && (sp150 < fn_8015EFD0(0x2000))) {
            sp54 = sp14C;
            sp58 = lbl_8038780C;
            sp5C = sp154;
            fn_8015E904(&sp48, &sp54);
            if (fn_80061F84((s32) &sp158, lbl_80387830, lbl_80387814 * M2C_FIELD(lbl_80227990, f32 *, 0x30)) >= lbl_8038780C) {
                fn_8015E8DC(&sp54, arg1, lbl_80387810);
                arg0->f_304 = 1;
                arg0->f_2E4 = lbl_80387908;
                arg0->f_2D8 = sp54;
                arg0->f_2DC = sp58;
                arg0->f_2E0 = sp5C;
                if ((u8) arg0->f_334 > 2U) {
                    arg0->f_334 = 2;
                }
                temp_r0 = arg0->f_336;
                if ((temp_r0 == 1) || (temp_r0 == 2)) {
                    arg0->f_336 = 0;
                    fn_800421E4((u32) arg0->f_0E6, 0U, 6U, lbl_80387864);
                }
                temp_f1_3 = arg0->f_2E4;
                if (temp_f1_3 > lbl_8038780C) {
                    arg0->f_080 += arg0->f_2D8 * (temp_f1_3 * lbl_80385B00);
                    arg0->f_084 += arg0->f_2DC * (arg0->f_2E4 * lbl_80385B00);
                    arg0->f_088 += arg0->f_2E0 * (arg0->f_2E4 * lbl_80385B00);
                    arg0->f_110 = lbl_8038780C;
                    arg0->f_2E4 = -((lbl_803878A0 * lbl_80385B00) - arg0->f_2E4);
                }
                if ((u8) arg0->f_0E6 < 4U) {
                    fn_8004600C((s32) arg0, 2, 0x46);
                } else {
                    fn_8004600C((s32) arg0, 2, 0x2BC);
                }
                return 1;
            }
        }
        if (arg0->f_110 > lbl_8038780C) {
            arg0->f_2D0 = 1;
            if (temp_f30 < fn_8015EFD0(0x2000)) {
                var_f30 = arg0->f_110;
                if (var_f30 < var_f31) {

                } else {
                    var_f30 = var_f31;
                }
                sp3C = arg1->f_000 + sp9C;
                sp40 = arg1->f_004 + spA0;
                sp44 = arg1->f_008 + spA4;
                fn_8015E904(&sp30, &sp3C);
                fn_8015E8DC(&sp90, &sp30, var_f30 * lbl_80385B00);
                fn_8015E874(&sp24, &arg0->f_080, &sp90);
                temp_f1_4 = fn_80061F84((s32) &sp24, lbl_80387830, lbl_80387898);
                temp_f30_2 = (sp154 * spEC) + ((sp14C * spE4) + (sp150 * spE8));
                if (temp_f30_2 < lbl_8038780C) {
                    fn_8015E8DC(&sp18, &sp30, lbl_80387810);
                    arg0->f_304 = 1;
                    arg0->f_2E4 = lbl_80387908;
                    arg0->f_2D8 = sp18;
                    arg0->f_2DC = sp1C;
                    arg0->f_2E0 = sp20;
                    if ((u8) arg0->f_334 > 2U) {
                        arg0->f_334 = 2;
                    }
                    temp_r0_2 = arg0->f_336;
                    if ((temp_r0_2 == 1) || (temp_r0_2 == 2)) {
                        arg0->f_336 = 0;
                        fn_800421E4((u32) arg0->f_0E6, 0U, 6U, lbl_80387864);
                    }
                    temp_f1_5 = arg0->f_2E4;
                    if (temp_f1_5 > lbl_8038780C) {
                        arg0->f_080 += arg0->f_2D8 * (temp_f1_5 * lbl_80385B00);
                        arg0->f_084 += arg0->f_2DC * (arg0->f_2E4 * lbl_80385B00);
                        arg0->f_088 += arg0->f_2E0 * (arg0->f_2E4 * lbl_80385B00);
                        arg0->f_110 = lbl_8038780C;
                        arg0->f_2E4 = -((lbl_803878A0 * lbl_80385B00) - arg0->f_2E4);
                    }
                    if ((u8) arg0->f_0E6 < 4U) {
                        fn_8004600C((s32) arg0, 2, 0x46);
                    } else {
                        fn_8004600C((s32) arg0, 2, 0x2BC);
                    }
                    return 1;
                }
                if ((temp_f1_4 < lbl_8038780C) || (temp_f30_2 > fn_8015EFD0(0x1000))) {
                    arg0->f_080 = sp24;
                    arg0->f_084 = sp28;
                    arg0->f_088 = sp2C;
                    if (arg0->f_2FC < lbl_8038780C) {
                        if ((u8) arg0->f_0E6 < 4U) {
                            fn_8004600C((s32) arg0, 2, 0x46);
                        } else {
                            fn_8004600C((s32) arg0, 2, 0x2BC);
                        }
                        arg0->f_2FC = lbl_80387808;
                    }
                    return 0;
                }
                temp_f3_2 = -((sp38 * spEC) - ((-sp30 * spE4) - (sp34 * spE8)));
                sp9C = (lbl_80387814 * spE4 * temp_f3_2) + sp30;
                spA0 = (lbl_80387814 * spE8 * temp_f3_2) + sp34;
                spA4 = (lbl_80387814 * spEC * temp_f3_2) + sp38;
                goto block_47;
            }
block_47:
            if (fn_80061F84((s32) &sp158, lbl_80387830, lbl_80387898) > lbl_8038780C) {
                sp9C = lbl_80387810 * arg1->f_000;
                spA0 = lbl_80387810 * arg1->f_004;
                spA4 = lbl_80387810 * arg1->f_008;
            }
            arg0->f_304 = 1;
            arg0->f_2E4 = lbl_80387908;
            arg0->f_2D8 = sp9C;
            arg0->f_2DC = spA0;
            arg0->f_2E0 = spA4;
            if ((u8) arg0->f_334 > 2U) {
                arg0->f_334 = 2;
            }
            temp_r0_3 = arg0->f_336;
            if ((temp_r0_3 == 1) || (temp_r0_3 == 2)) {
                arg0->f_336 = 0;
                fn_800421E4((u32) arg0->f_0E6, 0U, 6U, lbl_80387864);
            }
            temp_f1_6 = arg0->f_2E4;
            if (temp_f1_6 > lbl_8038780C) {
                arg0->f_080 += arg0->f_2D8 * (temp_f1_6 * lbl_80385B00);
                arg0->f_084 += arg0->f_2DC * (arg0->f_2E4 * lbl_80385B00);
                arg0->f_088 += arg0->f_2E0 * (arg0->f_2E4 * lbl_80385B00);
                arg0->f_110 = lbl_8038780C;
                arg0->f_2E4 = -((lbl_803878A0 * lbl_80385B00) - arg0->f_2E4);
            }
            if ((u8) arg0->f_0E6 < 4U) {
                fn_8004600C((s32) arg0, 2, 0x46);
            } else {
                fn_8004600C((s32) arg0, 2, 0x2BC);
            }
            return 1;
        }
        goto block_60;
    }
block_60:
    return 0;
}