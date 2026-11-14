#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227990;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern f32 lbl_80387810;
extern f32 lbl_80387814;
extern const f32 lbl_80387830;
extern const f32 lbl_80387898;
extern const f32 lbl_803878A0;
extern const f32 lbl_80387908;
extern f32 lbl_8038790C;

u32 fn_8004FF28(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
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
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    void *temp_r3;
    void *temp_r3_2;
    f32 phi_f31;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 *sp20;
    u8 *sp1C;
    u8 *sp150;
    u8 *sp154;
    u8 *sp2C;
    u8 *sp28;
    u8 *spEC;
    u8 *spE4;
    u8 *sp38;
    u8 *spE8;
    u8 *sp34;
    temp_ret = fn_80061F84(arg0 + 0x80, arg1, (u32) &sp144, arg0, 2U, lbl_80387830, lbl_80387898, farg2, ((s32)0), ((s32)0));
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    ((s32)0);
    phi_f31 = temp_f1;
    if (temp_f1 == lbl_8038780C) {
        temp_f8 = M2C_FIELD(arg1, f32 *, 0);
        temp_f5 = M2C_FIELD(arg1, f32 *, 4);
        temp_f6 = M2C_FIELD(arg1, f32 *, 8);
        temp_f30 = -((temp_f6 * (u32) sp154) - ((-temp_f8 * sp14C) - (temp_f5 * (u32) sp150)));
        temp_f3 = (lbl_80387814 * sp14C * temp_f30) + temp_f8;
        temp_f2 = (lbl_80387814 * (u32) sp150 * temp_f30) + temp_f5;
        temp_f1_2 = (lbl_80387814 * (u32) sp154 * temp_f30) + temp_f6;
        sp9C = temp_f3;
        spA0 = temp_f2;
        spA4 = temp_f1_2;
        if (temp_f1 > lbl_8038780C) {
            if (M2C_FIELD(arg0, f32 *, 0x110) > lbl_8038780C) {
                temp_f31 = fn_8003C370(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
                fn_8015E8DC(&sp90, (void *) arg1, ((s32)0));
                temp_r3 = (void *) (arg0 + 0x80);
                fn_8015E8A8(temp_r3, temp_r3, &sp90);
                phi_f31 = temp_f31;
            } else {
                sp84 = temp_f3 * temp_f1;
                sp88 = temp_f2 * temp_f1;
                sp8C = temp_f1_2 * temp_f1;
                sp78 = temp_f8 * temp_f1;
                sp7C = temp_f5 * temp_f1;
                sp80 = temp_f6 * temp_f1;
                fn_8015E8A8(&sp6C, &sp84, &sp78);
                temp_ret_2 = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_f29 = (*( f32 *)(void *)&(temp_ret_2)) * lbl_80387830;
                temp_f31_2 = fn_8003C370(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0), ((s32)0), ((s32)0));
                fn_8015E904(&sp60, &sp6C);
                fn_8015E8DC(&sp90, &sp60, ((s32)0));
                temp_r3_2 = (void *) (arg0 + 0x80);
                fn_8015E874(temp_r3_2, temp_r3_2, &sp90);
                phi_f31 = temp_f31_2;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2F8) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x2F8) < lbl_8038780C) {
            fn_8003C4D4((s32) &sp10, (s32) &sp14C);
            sp10 = -sp10;
            sp12 += 0x8000;
            fn_800D335C((u32) &sp8, 0U, 0U, 0x127U, (u32) &sp158, (u32) &sp10, 4U, 1U, lbl_80387814);
            M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) lbl_8038790C;
        }
        if (((u32) sp150 > -fn_8015EFD0((int) 0x2000)) && ((u32) sp150 < fn_8015EFD0((int) 0x2000))) {
            sp54 = sp14C;
            sp58 = lbl_8038780C;
            sp5C = (float)(u32) (sp154);
            fn_8015E904(&sp48, &sp54);
            ((s32)0);
            __m2c_bw1 = (fn_80061F84((u32) &sp158, (u32) &sp48, (u32) &sp110, arg0, 2U, lbl_80387830, lbl_80387814 * M2C_FIELD(&lbl_80227990, f32 *, 0x30), ((s32)0), ((s32)0), ((s32)0)));
            if ((*( f32 *)(void *)&__m2c_bw1) == lbl_8038780C) {
                fn_8015E8DC(&sp54, (void *) arg1, ((s32)0));
                M2C_FIELD(arg0, s32 *, 0x304) = 1;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387908;
                M2C_FIELD(arg0, f32 *, 0x2D8) = sp54;
                M2C_FIELD(arg0, f32 *, 0x2DC) = sp58;
                M2C_FIELD(arg0, f32 *, 0x2E0) = sp5C;
                if ((u8) M2C_FIELD(arg0, u8 *, 0x334) > 2U) {
                    M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                }
                temp_r0 = M2C_FIELD(arg0, u8 *, 0x336);
                if ((temp_r0 == 1) || (temp_r0 == 2)) {
                    M2C_FIELD(arg0, u8 *, 0x336) = 0U;
                    fn_800421E4((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, 6, ((s32)0));
                }
                temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x2E4);
                if (temp_f1_3 > lbl_8038780C) {
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1_3 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
                    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
                    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
                }
                temp_r6 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6 < 4U) {
                    fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6, -1U);
                } else {
                    fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6, -1U);
                }
                return 1U;
            }
        }
        if (M2C_FIELD(arg0, f32 *, 0x110) > lbl_8038780C) {
            M2C_FIELD(arg0, s8 *, 0x2D0) = 1;
            if (temp_f30 < fn_8015EFD0(0x2000)) {
                if (M2C_FIELD(arg0, f32 *, 0x110) < phi_f31) {

                }
                sp3C = M2C_FIELD(arg1, f32 *, 0) + sp9C;
                sp40 = M2C_FIELD(arg1, f32 *, 4) + spA0;
                sp44 = M2C_FIELD(arg1, f32 *, 8) + spA4;
                fn_8015E904(&sp30, &sp3C);
                fn_8015E8DC(&sp90, &sp30, ((s32)0));
                fn_8015E874(&sp24, arg0 + 0x80, &sp90);
                __m2c_bw2 = (fn_80061F84((u32) &sp24, arg1, (u32) &spDC, arg0, 2U, lbl_80387830, lbl_80387898, ((s32)0), ((s32)0), ((s32)0)));
                temp_f1_4 = (*( f32 *)(void *)&__m2c_bw2);
                temp_f30_2 = ((u32) sp154 * (u32) spEC) + ((sp14C * (u32) spE4) + ((u32) sp150 * (u32) spE8));
                if (temp_f30_2 < lbl_8038780C) {
                    fn_8015E8DC(&sp18, &sp30, ((s32)0));
                    M2C_FIELD(arg0, s32 *, 0x304) = 1;
                    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387908;
                    M2C_FIELD(arg0, f32 *, 0x2D8) = sp18;
                    M2C_FIELD(arg0, f32 *, 0x2DC) = (float)(u32) (sp1C);
                    M2C_FIELD(arg0, f32 *, 0x2E0) = (float)(u32) (sp20);
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x334) > 2U) {
                        M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                    }
                    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x336);
                    if ((temp_r0_2 == 1) || (temp_r0_2 == 2)) {
                        M2C_FIELD(arg0, u8 *, 0x336) = 0U;
                        fn_800421E4((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, 6, ((s32)0));
                    }
                    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x2E4);
                    if (temp_f1_5 > lbl_8038780C) {
                        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1_5 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
                        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
                        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
                        M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
                        M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
                    }
                    temp_r6_2 = M2C_FIELD(arg0, u8 *, 0xE6);
                    if (temp_r6_2 < 4U) {
                        fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6_2, -1U);
                    } else {
                        fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6_2, -1U);
                    }
                    return 1U;
                }
                if ((temp_f1_4 < lbl_8038780C) || (temp_f30_2 > fn_8015EFD0(0x1000))) {
                    M2C_FIELD(arg0, f32 *, 0x80) = sp24;
                    M2C_FIELD(arg0, f32 *, 0x84) = (float)(u32) (sp28);
                    M2C_FIELD(arg0, f32 *, 0x88) = (float)(u32) (sp2C);
                    if (M2C_FIELD(arg0, f32 *, 0x2FC) < lbl_8038780C) {
                        temp_r6_3 = M2C_FIELD(arg0, u8 *, 0xE6);
                        if (temp_r6_3 < 4U) {
                            fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6_3, -1U);
                        } else {
                            fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6_3, -1U);
                        }
                        M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) lbl_80387808;
                    }
                    return 0U;
                }
                temp_f3_2 = -(((u32) sp38 * (u32) spEC) - ((-sp30 * (u32) spE4) - ((u32) sp34 * (u32) spE8)));
                sp9C = (lbl_80387814 * (u32) spE4 * temp_f3_2) + sp30;
                spA0 = (lbl_80387814 * (u32) spE8 * temp_f3_2) + (u32) sp34;
                spA4 = (lbl_80387814 * (u32) spEC * temp_f3_2) + (u32) sp38;
                goto block_47;
            }
block_47:
            __m2c_bw3 = (fn_80061F84((u32) &sp158, (u32) &sp9C, (u32) &spA8, arg0, 2U, lbl_80387830, lbl_80387898, ((s32)0), ((s32)0), ((s32)0)));
            if ((*( f32 *)(void *)&__m2c_bw3) > lbl_8038780C) {
                sp9C = lbl_80387810 * M2C_FIELD(arg1, f32 *, 0);
                spA0 = lbl_80387810 * M2C_FIELD(arg1, f32 *, 4);
                spA4 = lbl_80387810 * M2C_FIELD(arg1, f32 *, 8);
            }
            M2C_FIELD(arg0, s32 *, 0x304) = 1;
            M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387908;
            M2C_FIELD(arg0, f32 *, 0x2D8) = sp9C;
            M2C_FIELD(arg0, f32 *, 0x2DC) = spA0;
            M2C_FIELD(arg0, f32 *, 0x2E0) = spA4;
            if ((u8) M2C_FIELD(arg0, u8 *, 0x334) > 2U) {
                M2C_FIELD(arg0, u8 *, 0x334) = 2U;
            }
            temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x336);
            if ((temp_r0_3 == 1) || (temp_r0_3 == 2)) {
                M2C_FIELD(arg0, u8 *, 0x336) = 0U;
                fn_800421E4((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, 6, ((s32)0));
            }
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x2E4);
            if (temp_f1_6 > lbl_8038780C) {
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1_6 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
            }
            temp_r6_4 = M2C_FIELD(arg0, u8 *, 0xE6);
            if (temp_r6_4 < 4U) {
                fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6_4, -1U);
            } else {
                fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6_4, -1U);
            }
            return 1U;
        }
        goto block_60;
    }
block_60:
    return 0U;
}
