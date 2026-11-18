#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802156DC;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
extern f32 lbl_803856B0;
extern f32 lbl_803856B4;
extern f32 lbl_803856B8;
extern f32 lbl_803856BC;
extern s32 lbl_803856C0;
extern f32 lbl_803856C4;
extern f32 lbl_803856C8;
extern volatile f32 lbl_803856CC;
extern f32 lbl_803856D0;
extern f32 lbl_803856D4;
extern M2C_UNK lbl_803856D8;
extern s32 lbl_803856DC;
extern f32 lbl_803861BC;
extern const s32 lbl_80389AC8;
extern const f32 lbl_80389ACC;
extern const f32 lbl_80389AD0;
extern f32 lbl_80389AD4;
extern f64 lbl_80389AD8;
extern const f32 lbl_80389AE0;
extern const f32 lbl_80389AE4;
extern const f32 lbl_80389AE8;
extern f32 lbl_80389AEC;
extern f32 lbl_80389AF0;
extern f32 lbl_80389AF4;
extern f32 lbl_80389AF8;
extern const f32 lbl_80389AFC;
extern const f32 lbl_80389B00;
extern const f32 lbl_80389B04;
extern const f32 lbl_80389B08;

void fn_800F44A4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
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
    u32 sp34;
    u32 *sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u8 *unkspE;
    u8 *unkspD;
    s32 spC;                                        /* compiler-managed */
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f28_4;
    f32 temp_f28_5;
    f32 temp_f28_6;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f2;
    f32 var_f5;
    f64 var_f0;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r28;
    s32 var_r5;
    u32 *var_r5_2;
    u32 temp_r28;
    u32 var_r29;
    u32 var_r30;
    u32 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if (fn_800D38E4(M2C_FIELD(arg0, void **, 4)) != 0U) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80389AD0;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 (**)(u32), 0xC)(arg0) != 0U) {
        var_r30 = arg0;
        var_r29 = arg0;
        var_r28 = 0;
        sp98 = M2C_FIELD(&lbl_802D2700, f32 *, 0);
        sp9C = M2C_FIELD(&lbl_802D2700, f32 *, 4);
        spA0 = M2C_FIELD(&lbl_802D2700, f32 *, 8);
        do {
            temp_r3 = M2C_FIELD(var_r30, void **, 0x2C);
            M2C_FIELD(var_r29, f32 *, 0x38) = (f32) M2C_FIELD(temp_r3, f32 *, 0);
            M2C_FIELD(var_r29, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3, f32 *, 4);
            M2C_FIELD(var_r29, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 8);
            sp98 += M2C_FIELD(var_r29, f32 *, 0x38);
            sp9C += M2C_FIELD(var_r29, f32 *, 0x3C);
            spA0 += M2C_FIELD(var_r29, f32 *, 0x40);
            fn_800D3D44(M2C_FIELD(arg0, void **, 4), var_r29 + 0x38);
            var_r28 += 1;
            var_r29 += 0x18;
            var_r30 += 4;
        } while (var_r28 < 3);
        var_r4 = arg0;
        temp_r3_2 = (void *) (arg0 + (var_r28 * 0x18));
        M2C_FIELD(temp_r3_2, f32 *, 0x38) = (f32) M2C_FIELD(arg0, f32 *, 0x38);
        var_r5 = 0;
        M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        for (var_ctr = 0; var_ctr < 3; var_ctr++) {
            temp_r0 = (var_r5 + 1) * 0x18;
            var_r5 += 1;
            temp_r3_3 = (void *) (arg0 + temp_r0);
            temp_f1 = M2C_FIELD(var_r4, f32 *, 0x38) + M2C_FIELD(temp_r3_3, f32 *, 0x38);
            temp_f4 = M2C_FIELD(var_r4, f32 *, 0x3C) + M2C_FIELD(temp_r3_3, f32 *, 0x3C);
            temp_f5 = M2C_FIELD(var_r4, f32 *, 0x40) + M2C_FIELD(temp_r3_3, f32 *, 0x40);
            sp80 = temp_f1;
            sp84 = temp_f4;
            sp88 = temp_f5;
            M2C_FIELD(var_r4, f32 *, 0x44) = (f32) ((f32) temp_f1 * lbl_80389AD4);
            if (M2C_FIELD(var_r4, f32 *, 0x44)) M2C_FIELD(var_r4, f32 *, 0x48) = (f32) ((f32) temp_f4 * lbl_80389AD4);
            M2C_FIELD(var_r4, f32 *, 0x4C) = (f32) ((f32) temp_f5 * lbl_80389AD4);
            var_r4 += 0x18;
        }
        temp_f6 = M2C_FIELD(arg0, f32 *, 0x38);
        temp_f5_2 = M2C_FIELD(arg0, f32 *, 0x3C);
        temp_f8 = (f32) ((f64) sp98 / (f64) var_r5);
        temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x40);
        sp98 = temp_f8;
        sp44 = temp_f6 - temp_f8;
        *((s32 *) &sp50) = sp44;
        temp_f3 = (f32) ((f64) sp9C / (f64) var_r5);
        *((s32 *) &sp9C) = temp_f3;
        temp_f2 = (f32) ((f64) spA0 / (f64) var_r5);
        spA0 = temp_f2;
        sp48 = temp_f5_2 - temp_f3;
        sp4C = temp_f4_2 - temp_f2;
        sp54 = sp48;
        sp58 = sp4C;
        temp_f8_2 = M2C_FIELD(arg0, f32 *, 0x58) - temp_f4_2;
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x54) - temp_f5_2;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x50) - temp_f6;
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x68) - temp_f6;
        temp_f9 = (f32) temp_f7;
        sp5C = temp_f0;
        temp_f5_3 = M2C_FIELD(arg0, f32 *, 0x6C) - temp_f5_2;
        temp_f6_2 = (f32) temp_f8_2;
        sp60 = temp_f7;
        temp_f4_3 = M2C_FIELD(arg0, f32 *, 0x70) - temp_f4_2;
        temp_f7_2 = (f32) temp_f0;
        sp64 = temp_f8_2;
        temp_f2_2 = (temp_f9 * temp_f4_3) - (temp_f6_2 * temp_f5_3);
        temp_f1_2 = (temp_f6_2 * temp_f3_2) - (temp_f7_2 * temp_f4_3);
        sp68 = temp_f2_2;
        sp6C = temp_f1_2;
        sp70 = (temp_f7_2 * temp_f5_3) - (temp_f9 * temp_f3_2);
        sp74 = sp68;
        sp78 = sp6C;
        sp7C = sp70;
        fn_800C93A0(temp_f1_2, temp_f2_2, temp_f3_2, temp_f4_3, temp_f5_3, temp_f6_2, temp_f7_2, temp_f8_2);
        M2C_FIELD(arg0, f32 *, 0xB0) = sp98;
        if (M2C_FIELD(arg0, f32 *, 0xB0)) M2C_FIELD(arg0, f32 *, 0xB4) = temp_f3;
        var_f5 = lbl_80389ACC;
        M2C_FIELD(arg0, f32 *, 0xB8) = temp_f2;
        temp_f3_3 = temp_f3 - M2C_FIELD(arg0, f32 *, 0x3C);
        temp_f0_2 = sp98 - M2C_FIELD(arg0, f32 *, 0x38);
        temp_f2_3 = temp_f2 - M2C_FIELD(arg0, f32 *, 0x40);
        temp_f1_3 = (f32) temp_f3_3;
        sp3C = temp_f3_3;
        temp_f4_4 = (f32) temp_f0_2;
        temp_f3_4 = (f32) temp_f2_3;
        sp38 = temp_f0_2;
        sp40 = temp_f2_3;
        temp_f1_4 = (temp_f3_4 * temp_f3_4) + ((temp_f4_4 * temp_f4_4) + (temp_f1_3 * temp_f1_3));
        if (temp_f1_4 != var_f5) {
            if (var_f5 == temp_f1_4) {
                var_f0 = lbl_80389AD8;
            } else {
                var_f0 = (f64) temp_f1_4 * __frsqrte(temp_f1_4);
            }
            var_f5 = (f32) var_f0;
        }
        temp_f30 = var_f5 / lbl_80389AE0;
        sp28 = M2C_FIELD(arg0, s32 *, 0x24);
        sp2C = M2C_FIELD(arg0, s32 *, 0x28);
        fn_800D27A8(&sp28);
        var_f2 = M2C_FIELD(arg0, f32 *, 0x14) - lbl_803861BC;
loop_14:
        if ((var_f2 < lbl_80389ACC) != 0) {
            var_f2 += lbl_80389AE4;
            goto loop_14;
        }
loop_17:
        if (var_f2 > lbl_80389AE4) {
            var_f2 -= lbl_80389AE4;
            goto loop_17;
        }
        M2C_FIELD(arg0, f32 *, 0x14) = var_f2;
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) - lbl_803861BC);
        if (M2C_FIELD(arg0, f32 *, 0x20) < lbl_80389ACC) {
            temp_f29 = lbl_803856B4;
            temp_f28 = lbl_803856B0;
            M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) + (temp_f28 + (((temp_f29 - temp_f28) * (f32) fn_801F9500()) / lbl_80389AE8)));
            sp30 = NULL;
            sp34 = -1U;
            sp8C = M2C_FIELD(&lbl_802156DC, s32 *, 0);
            sp90 = M2C_FIELD(&lbl_802156DC, s32 *, 4);
            sp94 = M2C_FIELD(&lbl_802156DC, s32 *, 8);
            fn_800D335C((u32) &sp20, (u32) &sp30, (u32) M2C_FIELD(arg0, void **, 4), 0x2A0U, 0U, 0U, 0U, 1U, lbl_80389AE4);
            var_r4_2 = 0;
            if ((sp30 != NULL) && ((u32) *sp30 == sp34)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                temp_f29_2 = (f32) lbl_803856DC;
                spC = lbl_80389AC8;
                temp_f28_2 = (f32) -lbl_803856DC;
                var_f0_2 = lbl_80389ACC;
                temp_f1_5 = (f32) M2C_FIELD(&lbl_803856D8, u8 *, 0) + (temp_f28_2 + (((temp_f29_2 - temp_f28_2) * (f32) fn_801F9500()) / lbl_80389AE8));
                if (temp_f1_5 < var_f0_2) {

                } else {
                    var_f0_2 = lbl_80389AEC;
                    if (temp_f1_5 > var_f0_2) {

                    } else {
                        var_f0_2 = temp_f1_5;
                    }
                }
                temp_f29_3 = (f32) lbl_803856DC;
                spC = (s8) var_f0_2;
                temp_f28_3 = (f32) -lbl_803856DC;
                var_f0_3 = lbl_80389ACC;
                temp_f1_6 = (f32) M2C_FIELD(&lbl_803856D8, u8 *, 1) + (temp_f28_3 + (((temp_f29_3 - temp_f28_3) * (f32) fn_801F9500()) / lbl_80389AE8));
                if (temp_f1_6 < var_f0_3) {

                } else {
                    var_f0_3 = lbl_80389AEC;
                    if (temp_f1_6 > var_f0_3) {

                    } else {
                        var_f0_3 = temp_f1_6;
                    }
                }
                temp_f29_4 = (f32) lbl_803856DC;
                unkspD = (unsigned char *) ((s8) var_f0_3);
                temp_f28_4 = (f32) -lbl_803856DC;
                var_f0_4 = lbl_80389ACC;
                temp_f1_7 = (f32) M2C_FIELD(&lbl_803856D8, u8 *, 2) + (temp_f28_4 + (((temp_f29_4 - temp_f28_4) * (f32) fn_801F9500()) / lbl_80389AE8));
                if (temp_f1_7 < var_f0_4) {

                } else {
                    var_f0_4 = lbl_80389AEC;
                    if (temp_f1_7 > var_f0_4) {

                    } else {
                        var_f0_4 = temp_f1_7;
                    }
                }
                temp_f28_5 = lbl_803856C8;
                temp_f31 = lbl_803856C4;
                unkspE = (unsigned char *) ((s8) var_f0_4);
                temp_f8_3 = (temp_f31 + (((temp_f28_5 - temp_f31) * (f32) fn_801F9500()) / lbl_80389AE8)) - lbl_80389AF8;
                temp_f29_5 = ((lbl_80389B00 * temp_f8_3) + lbl_80389AFC) * lbl_803856D0;
                temp_f28_6 = ((lbl_80389B08 * temp_f8_3) + lbl_80389B04) * lbl_803856D4;
                if ((f32) (s32) (((lbl_80389AF4 * temp_f8_3) + lbl_80389AF0) * lbl_803856CC) < lbl_80389B04) {

                }
                sp18 = sp30;
                sp1C = sp34;
                fn_800D32DC(&sp18, 1, ((s32)0), ((s32)0));
                sp8 = (s32) spC;
                sp10 = sp30;
                sp14 = sp34;
                fn_800D1834(&sp10, &sp8, -1);
                var_r5_2 = sp30;
                var_r4_3 = 0;
                if ((var_r5_2 != NULL) && ((u32) *var_r5_2 == sp34)) {
                    var_r4_3 = 1;
                }
                if (var_r4_3 != 0) {

                } else {
                    var_r5_2 = NULL;
                }
                temp_r28 = M2C_FIELD(var_r5_2, u32 *, 0x1D8);
                fn_800EF924(temp_r28, 3U, (u32) &sp8C, arg0 + 0xBC, ((s32)0));
                temp_f26 = lbl_803856BC;
                temp_f27 = lbl_803856B8;
                fn_801F9500();
                fn_800EFBD0((void *) temp_r28, lbl_803856C0, ((s32)0), ((s32)0));
                fn_800EF830(temp_r28, temp_f29_5 * temp_f30, temp_f28_6);
            }
        }
    }
}
