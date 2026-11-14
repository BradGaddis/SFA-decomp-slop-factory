#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern f32 lbl_80387948;
extern f32 lbl_80387954;
extern const f32 lbl_8038796C;
extern f32 lbl_803879A8;

void fn_80052F80(u32 arg0) {
    f32 spFC;
    M2C_UNK spF0;
    s16 spE8;
    M2C_UNK spC4;
    M2C_UNK spA0;
    M2C_UNK sp7C;
    M2C_UNK sp58;
    f32 sp54;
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
    s16 sp24;
    s16 sp22;
    s16 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    s32 temp_r0;
    s32 temp_r0_2;
    u32 var_r28;
    u32 var_r29;
    u32 var_r29_2;
    u32 var_r5;
    u32 var_r5_2;
    void *temp_r31;
    void *temp_r6;
    void *temp_r6_2;

    u8 *spEA;
    u8 *sp50;
    u8 *sp104;
    u8 *sp100;
    u8 *spEE;
    var_r29 = arg0;
    var_r28 = 0;
    do {
        if ((u8) M2C_FIELD(arg0 + (var_r28 + 0x248), M2C_UNK *, 0) != 0) {
            ((s32)0);
            if ((M2C_FIELD(var_r29, f32 *, 0x274) == lbl_80387918) && (M2C_FIELD(var_r29, f32 *, 0x1BC) > lbl_80387918)) {
                fn_8004600C(arg0, var_r28, 0x46U, (u32) M2C_FIELD(arg0, u8 *, 0xE6), -1U);
                M2C_FIELD(var_r29, f32 *, 0x274) = (f32) M2C_FIELD(arg0, f32 *, 0x280);
                fn_8012632C((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1);
                M2C_FIELD(arg0, s8 *, 0x2ED) = 0;
                M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x2F4);
            }
        }
        var_r28 += 1;
        var_r29 += 4;
    } while ((s32) var_r28 < 2);
    temp_r31 = (void *) (M2C_FIELD(arg0, s32 *, 0x300) + 0xB0);
    fn_8015D1C4();
    fn_8003D8A8(arg0 + 0x40);
    sp40 = M2C_FIELD(temp_r31, f32 *, 0x5C);
    sp44 = M2C_FIELD(temp_r31, f32 *, 0x60);
    sp48 = M2C_FIELD(temp_r31, f32 *, 0x64);
    M2C_FIELD(temp_r31, f32 *, 0x64) = (f32) lbl_80387934;
    M2C_FIELD(temp_r31, f32 *, 0x60) = (f32) lbl_80387934;
    M2C_FIELD(temp_r31, f32 *, 0x5C) = (f32) lbl_80387934;
    fn_8003D8A8(temp_r31);
    M2C_FIELD(arg0, f32 *, 0x318) = (f32) (M2C_FIELD(arg0, f32 *, 0x318) + lbl_80385B08);
    if (M2C_BITWISE(f32, fn_80063C98((s32) temp_r31, (s32) &sp40, (s32) &spE8, (s32) arg0, 2)) > lbl_80387918) {
        var_r29_2 = 0U;
        if (!((u32) spEE & 0x1F)) {
            var_r29_2 = 1U;
        }
        temp_r6 = M2C_FIELD(arg0, void **, 0x2B0);
        sp20 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
        sp22 = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
        sp24 = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
        fn_80012900((s32) &spC4, &sp20, 4);
        fn_800131C4(&sp4C, &spF0, &spC4);
        sp54 = lbl_80387918;
        fn_8015E904(&sp4C, &sp4C);
        sp34 = M2C_FIELD(arg0, f32 *, 0x80) - spFC;
        sp38 = M2C_FIELD(arg0, f32 *, 0x84) - (u32) sp100;
        sp3C = M2C_FIELD(arg0, f32 *, 0x88) - (u32) sp104;
        fn_8015E904(&sp34, &sp34);
        fn_800131C4(&sp34, &sp34, &spC4);
        sp10 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
        sp12 = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
        sp14 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
        fn_80012900((s32) &sp7C, &sp10, 4);
        fn_800131C4(&sp34, &sp34, &sp7C);
        ((s32)0);
        if ((M2C_FIELD(arg0, f32 *, 0x27C) == lbl_80387918) && (var_r29_2 == 0U)) {
            if (sp3C < lbl_80387918) {
                var_f1 = -sp3C;
            } else {
                var_f1 = sp3C;
            }
            var_f0 = lbl_80387918;
            if (var_f0 > var_f1) {

            } else if (sp3C < var_f0) {
                var_f0 = -sp3C;
            } else {
                var_f0 = sp3C;
            }
            var_f1_2 = lbl_80387934;
            if (var_f0 > var_f1_2) {

            } else {
                if (sp3C < lbl_80387918) {
                    var_f0_2 = -sp3C;
                } else {
                    var_f0_2 = sp3C;
                }
                if (lbl_80387918 > var_f0_2) {
                    *((s32 *) &var_f1_2) = lbl_80387918;
                } else if (sp3C < lbl_80387918) {
                    var_f1_2 = -sp3C;
                } else {
                    var_f1_2 = sp3C;
                }
            }
            temp_r0 = (s32) ((lbl_803879A8 * var_f1_2) + lbl_80387954);
            if (temp_r0 <= 0x1E) {
                var_r5 = 0xA;
            } else if (temp_r0 <= 0x55) {
                var_r5 = 0x32;
            } else {
                var_r5 = 0xC8;
            }
            fn_8004600C(arg0, 2U, var_r5, (u32) M2C_FIELD(arg0, u8 *, 0xE6), -1U);
            fn_8009145C(0x10EU, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387934, lbl_80387918);
        }
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x27C) == lbl_80387918) {
            M2C_FIELD(arg0, f32 *, 0x27C) = (f32) M2C_FIELD(arg0, f32 *, 0x280);
            if (var_r29_2 == 0U) {
                fn_8012632C((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1);
            }
        }
        M2C_FIELD(arg0, f32 *, 0x308) = (f32) (lbl_80387948 * sp4C);
        if (M2C_FIELD(arg0, f32 *, 0x308)) M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (lbl_80387948 * (u32) sp50);
        M2C_FIELD(arg0, s8 *, 0x314) = 1;
        M2C_FIELD(arg0, s8 *, 0x2ED) = 0;
        M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x2F4);
        M2C_FIELD(arg0, s8 *, 0x372) = 1;
    } else {
        ((s32)0);
        if ((M2C_FIELD(arg0, f32 *, 0x27C) == lbl_80387918) && (M2C_BITWISE(f32, fn_80063C98((s32) temp_r31, (s32) &sp40, (s32) &spE8, (s32) arg0, 1)) > lbl_80387918)) {
            M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_80387918;
            M2C_FIELD(arg0, s16 *, 0x31C) = spE8;
            M2C_FIELD(arg0, s16 *, 0x31E) = (short) (spEA);
            temp_r6_2 = M2C_FIELD(arg0, void **, 0x2B0);
            sp18 = (s16) M2C_FIELD(temp_r6_2, s32 *, 0x20);
            sp1A = (s16) M2C_FIELD(temp_r6_2, s32 *, 0x24);
            sp1C = (s16) M2C_FIELD(temp_r6_2, s32 *, 0x28);
            fn_80012900((s32) &spA0, &sp18, 4);
            fn_800131C4(&sp4C, &spF0, &spA0);
            sp54 = lbl_80387918;
            fn_8015E904(&sp4C, &sp4C);
            sp28 = M2C_FIELD(arg0, f32 *, 0x80) - spFC;
            sp2C = M2C_FIELD(arg0, f32 *, 0x84) - (u32) sp100;
            sp30 = M2C_FIELD(arg0, f32 *, 0x88) - (u32) sp104;
            fn_8015E904(&sp28, &sp28);
            fn_800131C4(&sp28, &sp28, &spA0);
            sp8 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
            spA = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
            spC = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
            fn_80012900((s32) &sp58, &sp8, 4);
            fn_800131C4(&sp28, &sp28, &sp58);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x27C) == lbl_80387918) {
                if (sp30 < lbl_80387918) {
                    var_f1_3 = -sp30;
                } else {
                    var_f1_3 = sp30;
                }
                var_f0_3 = lbl_80387918;
                if (var_f0_3 > var_f1_3) {

                } else if (sp30 < var_f0_3) {
                    var_f0_3 = -sp30;
                } else {
                    var_f0_3 = sp30;
                }
                var_f1_4 = lbl_80387934;
                if (var_f0_3 > var_f1_4) {

                } else {
                    if (sp30 < lbl_80387918) {
                        var_f0_4 = -sp30;
                    } else {
                        var_f0_4 = sp30;
                    }
                    if (lbl_80387918 > var_f0_4) {
                        var_f1_4 = lbl_80387918;
                    } else if (lbl_80387918 > sp30) {
                        var_f1_4 = -sp30;
                    } else {
                        var_f1_4 = sp30;
                    }
                }
                temp_r0_2 = (s32) ((lbl_803879A8 * var_f1_4) + lbl_80387954);
                if (temp_r0_2 <= 0x1E) {
                    var_r5_2 = 0xA;
                } else if (temp_r0_2 <= 0x55) {
                    var_r5_2 = 0x32;
                } else {
                    var_r5_2 = 0xC8;
                }
                fn_8004600C(arg0, 2U, var_r5_2, (u32) M2C_FIELD(arg0, u8 *, 0xE6), -1U);
                fn_8009145C(0x10EU, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387934, lbl_80387918);
            }
            M2C_FIELD(arg0, f32 *, 0x27C) = (f32) M2C_FIELD(arg0, f32 *, 0x280);
            M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_80387918;
            M2C_FIELD(arg0, f32 *, 0x308) = (f32) lbl_80387918;
            fn_8012632C((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1);
            M2C_FIELD(arg0, s8 *, 0x2ED) = 0;
            M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x2F4);
        }
    }
    M2C_FIELD(temp_r31, f32 *, 0x5C) = sp40;
    M2C_FIELD(temp_r31, f32 *, 0x60) = sp44;
    M2C_FIELD(temp_r31, f32 *, 0x64) = sp48;
}
