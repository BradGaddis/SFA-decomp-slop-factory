#include "types.h"

typedef struct S_auto_fn_80053628_text_0 {
    u8 pad_000[0x4];
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    u8 pad_014[0xC];
    f32 f_020;
    u8 pad_024[0x8];
    f32 f_02C;
    u8 pad_030[0x4];
    s32 f_034;
    u8 pad_038[0x244];
    f32 f_27C;
    f32 f_280;
    u8 pad_284[0x2C];
    u8 * f_2B0;
    f32 f_2B4;
    f32 f_2B8;
    u8 pad_2BC[0x4];
    f32 f_2C0;
    f32 f_2C4;
    u8 pad_2C8[0x4];
    f32 f_2CC;
    f32 f_2D0;
    u8 pad_2D4[0x4];
    f32 f_2D8;
    f32 f_2DC;
    f32 f_2E0;
    f32 f_2E4;
    u8 pad_2E8[0x5];
    u8 f_2ED;
    u8 pad_2EE[0x2];
    f32 f_2F0;
    f32 f_2F4;
    u8 pad_2F8[0x10];
    f32 f_308;
    f32 f_30C;
    s32 f_310;
    u8 f_314;
    u8 pad_315[0xB];
    u16 f_320;
    u16 f_322;
    f32 f_324;
    f32 f_328;
    f32 f_32C;
    f32 f_330;
    f32 f_334;
    u8 pad_338[0x28];
    f32 f_360;
    u8 pad_364[0xC];
    s16 f_370;
    u8 f_372;
    u8 pad_373[0x1];
    f32 f_374;
    u8 pad_378[0x4];
    f32 f_37C;
    u8 pad_380[0x10];
    f32 f_390;
    u8 pad_394[0x4];
    u8 f_398;
} S_auto_fn_80053628_text_0;
extern f32 fn_8003C180();
extern f32 fn_8003C370();
extern f32 fn_80061F84();
extern f32 fn_8015ECBC();
extern f32 fn_8015ECE4();
extern f32 fn_8015F068();
extern f64 fn_8015EFD0();
extern s32 fn_8003C9A4();
extern s32 fn_801147F4();
extern void fn_8001295C();
extern void fn_800131C4();
extern void fn_80032148();
extern void fn_8015E8DC();
extern void fn_8015E904();
extern const f32 lbl_80387918;
extern const f32 lbl_80387924;
extern const f32 lbl_80387928;
extern const f32 lbl_80387934;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387964;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387970;
extern const f32 lbl_803879AC;
extern const f32 lbl_803879B0;
extern const f32 lbl_803879B4;
extern const f32 lbl_803879B8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern s32 lbl_80385D60;
extern u8 lbl_80227AC8[];

s32 fn_80053628(S_auto_fn_80053628_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u32 sp14;
    u32 sp18;
    u32 sp60;
    u32 sp64;
    u32 sp68;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    M2C_UNK sp8C;
    M2C_UNK sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    M2C_UNK sp28;
    M2C_UNK sp1C;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 *var_r31;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f26;
    f32 var_f27;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    s16 temp_r3_2;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r29;
    u32 var_r29;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r6;
    u8 temp_r0;

    s32 __m2c_bw1;
    if (fn_801147F4() != 0) {
        var_f27 = lbl_80387964;
    } else {
        var_f27 = lbl_80387934;
    }
    temp_r4 = arg0->f_2B0;
    temp_r3 = lbl_80227AC8 + 0x24;
    temp_f2 = *(temp_r3 + (lbl_80385D60 * 0x58));
    temp_f4 = M2C_FIELD(temp_r4, f32 *, 0x18) + temp_f2;
    temp_f5 = M2C_FIELD(temp_r4, f32 *, 0x14) - temp_f2;
    if (temp_f4 > temp_f5) {
        arg0->f_2B8 = (temp_f4 + temp_f5) * lbl_80387948;
    }
    if ((u8) arg0->f_314 != 0) {
        arg0->f_334 = (arg0->f_30C * arg0->f_27C) / arg0->f_280;
    } else {
        if ((s32) arg0->f_034 == 2) {
            arg0->f_334 = var_f27 * (-arg0->f_2D8 * M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 4));
        } else {
            arg0->f_334 = var_f27 * (-arg0->f_2D8 * *(lbl_80227AC8 + (lbl_80385D60 * 0x58)));
        }
        temp_f2_2 = arg0->f_334;
        var_f3 = M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 8);
        temp_f1 = -var_f3;
        if (temp_f1 > temp_f2_2) {
            var_f0 = temp_f1;
        } else {
            var_f0 = temp_f2_2;
        }
        if (var_f0 > var_f3) {

        } else if (temp_f1 > temp_f2_2) {
            var_f3 = temp_f1;
        } else {
            var_f3 = temp_f2_2;
        }
        arg0->f_334 = var_f3;
    }
    var_f24 = (arg0->f_334 * lbl_80385B00) + arg0->f_2B8;
    if (var_f24 < temp_f4) {
        temp_r5 = lbl_80385D60 * 0x58;
        temp_f3 = M2C_FIELD((lbl_80227AC8 + temp_r5), f32 *, 0x2C);
        var_f24 -= fn_8003C370(lbl_80387918, *(temp_r3 + temp_r5), temp_f3, temp_f3, var_f24 - temp_f4);
    } else if (var_f24 > temp_f5) {
        temp_r5_2 = lbl_80385D60 * 0x58;
        temp_f3_2 = M2C_FIELD((lbl_80227AC8 + temp_r5_2), f32 *, 0x2C);
        var_f24 -= fn_8003C370(lbl_80387918, *(temp_r3 + temp_r5_2), temp_f3_2, temp_f3_2, var_f24 - temp_f5);
    }
    arg0->f_2B8 = var_f24;
    temp_r4_2 = arg0->f_2B0;
    temp_f2_3 = M2C_FIELD(temp_r4_2, f32 *, 0x18);
    arg0->f_2D0 = (lbl_8038795C * ((arg0->f_2B8 - temp_f2_3) / (M2C_FIELD(temp_r4_2, f32 *, 0x14) - temp_f2_3))) - lbl_80387934;
    temp_r4_3 = arg0->f_2B0;
    temp_f23 = M2C_FIELD(temp_r4_3, f32 *, 0x18);
    temp_f25 = M2C_FIELD(temp_r4_3, f32 *, 0x14);
    temp_f22 = fn_8003C180((u32) arg0->f_398, M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x18), lbl_80387918, arg0->f_390);
    temp_f4_2 = temp_f23 + temp_f22;
    temp_f1_2 = temp_f25 - fn_8003C180((u32) arg0->f_398, M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x14), lbl_80387918, arg0->f_390);
    if (temp_f4_2 > temp_f1_2) {
        arg0->f_2C4 = (temp_f4_2 + temp_f1_2) * lbl_80387948;
    } else {
        arg0->f_2C4 = ((temp_f1_2 - temp_f4_2) * ((-((arg0->f_2D8 * M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x20)) - var_f24) - temp_f23) / (temp_f25 - temp_f23))) + temp_f4_2;
    }
    if (((s32) arg0->f_034 == 1) && ((s16) arg0->f_370 == 1)) {
        if ((u8) arg0->f_372 != 0) {
            arg0->f_2C4 += fn_8003C180(1U, arg0->f_37C, lbl_80387918, arg0->f_360);
        } else {
            temp_f1_3 = arg0->f_374 * ((lbl_80387948 * -fn_8015EFD0((s32) (lbl_8038796C * ((arg0->f_360 - lbl_80387970) / lbl_803879AC)))) + lbl_80387948);
            arg0->f_37C = temp_f1_3;
            arg0->f_2C4 += temp_f1_3;
        }
    }
    temp_r4_4 = arg0->f_2B0;
    temp_r31 = lbl_80227AC8 + 0x28;
    temp_f2_4 = *(temp_r31 + (lbl_80385D60 * 0x58));
    temp_f24 = M2C_FIELD(temp_r4_4, f32 *, 0xC) + temp_f2_4;
    temp_f25_2 = M2C_FIELD(temp_r4_4, f32 *, 0x10) - temp_f2_4;
    if (temp_f24 > temp_f25_2) {
        arg0->f_2B4 = lbl_80387948 * (temp_f24 + temp_f25_2);
    }
    temp_f26 = arg0->f_2B4;
    if ((u8) arg0->f_314 != 0) {
        arg0->f_330 = (arg0->f_308 * arg0->f_27C) / arg0->f_280;
    } else {
        if ((arg0->f_2E4 > lbl_80387918) && ((s32) arg0->f_034 != 2) && (((temp_f2_5 = arg0->f_2DC, ((temp_f2_5 > lbl_80387918) != 0)) && (arg0->f_2E0 > lbl_80387918)) || ((temp_f2_5 < lbl_80387918) && (arg0->f_2E0 < lbl_80387918)))) {
            arg0->f_330 = var_f27 * (temp_f2_5 * M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0xC));
            temp_f2_6 = arg0->f_330;
            var_f3_2 = M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x10);
            temp_f1_4 = -var_f3_2;
            if (temp_f1_4 > temp_f2_6) {
                var_f0_2 = temp_f1_4;
            } else {
                var_f0_2 = temp_f2_6;
            }
            if (var_f0_2 > var_f3_2) {

            } else if (temp_f1_4 > temp_f2_6) {
                var_f3_2 = temp_f1_4;
            } else {
                var_f3_2 = temp_f2_6;
            }
            arg0->f_330 = var_f3_2;
        } else {
            if ((s32) arg0->f_034 == 2) {
                arg0->f_330 = var_f27 * (arg0->f_2DC * M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 4));
            } else {
                arg0->f_330 = var_f27 * (arg0->f_2DC * *(lbl_80227AC8 + (lbl_80385D60 * 0x58)));
            }
            temp_f2_7 = arg0->f_330;
            var_f3_3 = M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 8);
            temp_f1_5 = -var_f3_3;
            if (temp_f1_5 > temp_f2_7) {
                var_f0_3 = temp_f1_5;
            } else {
                var_f0_3 = temp_f2_7;
            }
            if (var_f0_3 > var_f3_3) {

            } else if (temp_f1_5 > temp_f2_7) {
                var_f3_3 = temp_f1_5;
            } else {
                var_f3_3 = temp_f2_7;
            }
            arg0->f_330 = var_f3_3;
        }
        if ((s32) arg0->f_034 == 1) {
            temp_f1_6 = arg0->f_360;
            if (temp_f1_6 > lbl_803879B4) {
                /* add `extern f32 fn_8003C180(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_f1 = fn_8003C180(1U, lbl_803879B0, lbl_80387934, (temp_f1_6 - lbl_803879B4) / lbl_80387944);
            } else {
                var_f1 = lbl_803879B0;
            }
            arg0->f_330 *= var_f1;
        }
    }
    var_f26 = (arg0->f_330 * lbl_80385B00) + temp_f26;
    if (var_f26 < temp_f24) {
        temp_r4_5 = lbl_80385D60 * 0x58;
        temp_f3_3 = M2C_FIELD((lbl_80227AC8 + temp_r4_5), f32 *, 0x2C);
        var_f26 -= fn_8003C370(lbl_80387918, *(temp_r31 + temp_r4_5), temp_f3_3, temp_f3_3, var_f26 - temp_f24);
    } else if (var_f26 > temp_f25_2) {
        temp_r4_6 = lbl_80385D60 * 0x58;
        temp_f3_4 = M2C_FIELD((lbl_80227AC8 + temp_r4_6), f32 *, 0x2C);
        var_f26 -= fn_8003C370(lbl_80387918, *(temp_r31 + temp_r4_6), temp_f3_4, temp_f3_4, var_f26 - temp_f25_2);
    }
    arg0->f_2B4 = var_f26;
    temp_r4_7 = arg0->f_2B0;
    temp_f2_8 = M2C_FIELD(temp_r4_7, f32 *, 0xC);
    arg0->f_2CC = (lbl_8038795C * ((arg0->f_2B4 - temp_f2_8) / (M2C_FIELD(temp_r4_7, f32 *, 0x10) - temp_f2_8))) - lbl_80387934;
    temp_r4_8 = arg0->f_2B0;
    temp_f22_2 = M2C_FIELD(temp_r4_8, f32 *, 0xC);
    temp_f23_2 = M2C_FIELD(temp_r4_8, f32 *, 0x10);
    temp_f1_7 = fn_8003C180((u32) arg0->f_398, M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x1C), lbl_80387918, arg0->f_390);
    temp_f4_3 = temp_f22_2 + temp_f1_7;
    temp_f1_8 = temp_f23_2 - temp_f1_7;
    if (temp_f4_3 > temp_f1_8) {
        arg0->f_2C0 = (temp_f4_3 + temp_f1_8) * lbl_80387948;
    } else {
        arg0->f_2C0 = ((temp_f1_8 - temp_f4_3) * ((((arg0->f_2DC * M2C_FIELD((lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x20)) + var_f26) - temp_f22_2) / (temp_f23_2 - temp_f22_2))) + temp_f4_3;
    }
    temp_r6 = arg0->f_2B0;
    var_r28 = -1;
    temp_f4_4 = M2C_FIELD(temp_r6, f32 *, 0xC) - lbl_80387924;
    temp_f3_5 = M2C_FIELD(temp_r6, f32 *, 0x14) - lbl_80387924;
    temp_f1_9 = M2C_FIELD(temp_r6, f32 *, 0x10) + lbl_80387924;
    temp_f28 = arg0->f_2B4;
    temp_f0 = M2C_FIELD(temp_r6, f32 *, 0x18) + lbl_80387924;
    temp_f27 = arg0->f_2B8;
    spB8 = lbl_80387918;
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spB0 = temp_f4_4;
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spB4 = temp_f3_5;
    spBC = temp_f1_9;
    spC0 = temp_f3_5;
    spC4 = lbl_80387918;
    spC8 = temp_f1_9;
    spCC = temp_f0;
    spD0 = lbl_80387918;
    spD4 = temp_f4_4;
    spD8 = temp_f0;
    spDC = lbl_80387918;
    spE0 = temp_f4_4;
    spE4 = temp_f3_5;
    spE8 = lbl_80387918;
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((u32) &sp8C, (u32) &sp8, 4U);
    var_f23 = lbl_803879B8;
    var_r27 = 0;
    temp_f31 = lbl_80387918;
    var_r29 = 0;
    temp_f29 = var_f23;
    temp_f30 = var_f23;
    temp_f24_2 = 2.0f * temp_f31;
    do {
        var_f22 = lbl_803879B8;
        temp_f0_2 = temp_f29 * fn_8015F068(var_r29);
        sp4C = temp_f0_2;
        temp_f1_10 = temp_f30 * fn_8015EFD0((s32) var_r29);
        sp54 = temp_f31;
        var_r31 = &spB0;
        var_r26 = 0;
        sp50 = temp_f1_10;
loop_76:
        sp34 = M2C_FIELD(var_r31, f32 *, 0) - temp_f28;
        sp38 = M2C_FIELD(var_r31, f32 *, 4) - temp_f27;
        sp3C = M2C_FIELD(var_r31, f32 *, 8) - temp_f31;
        fn_80032148(&sp28, &sp4C, &sp34);
        sp34 = M2C_FIELD(var_r31, f32 *, 0xC) - temp_f28;
        sp38 = M2C_FIELD(var_r31, f32 *, 0x10) - temp_f27;
        sp3C = M2C_FIELD(var_r31, f32 *, 0x14) - temp_f31;
        fn_80032148(&sp1C, &sp4C, &sp34);
        if ((fn_8015ECBC(&sp28, &sp1C) <= temp_f31) && (temp_f0_3 = M2C_FIELD(var_r31, f32 *, 0), temp_f4_5 = M2C_FIELD(var_r31, f32 *, 4), temp_f0_4 = M2C_FIELD(var_r31, f32 *, 8), sp40 = M2C_FIELD(var_r31, f32 *, 0xC) - temp_f0_3, sp34 = temp_f28 - temp_f0_3, sp44 = M2C_FIELD(var_r31, f32 *, 0x10) - temp_f4_5, sp48 = M2C_FIELD(var_r31, f32 *, 0x14) - temp_f0_4, sp38 = temp_f27 - temp_f4_5, sp3C = temp_f31 - temp_f0_4, fn_80032148(&sp28, &sp40, &sp34), sp34 = (temp_f28 + temp_f0_2) - M2C_FIELD(var_r31, f32 *, 0), sp38 = (temp_f27 + temp_f1_10) - M2C_FIELD(var_r31, f32 *, 4), sp3C = temp_f24_2 - M2C_FIELD(var_r31, f32 *, 8), fn_80032148(&sp1C, &sp40, &sp34), ((fn_8015ECBC(&sp28, &sp1C) <= lbl_80387918) != 0))) {
            temp_f25_3 = fn_8015ECE4(&sp40);
            temp_f26_2 = fn_8015ECE4(&sp28) / temp_f25_3;
            var_f22 *= temp_f26_2 / (temp_f26_2 + (fn_8015ECE4(&sp1C) / temp_f25_3));
        } else {
            var_r26 += 1;
            var_r31 += 0xC;
            if (var_r26 < 4) {
                goto loop_76;
            }
        }
        if (var_f22 > temp_f31) {
            fn_8015E904(&sp4C, &sp4C);
            fn_800131C4(&sp10, &sp4C, &sp8C);
            temp_f1_11 = fn_80061F84((s32) &arg0->pad_038[0x48], (s32) &sp10, (s32) &sp58, (s32) arg0, 0x4002, lbl_80387934, var_f22);
            if ((temp_f1_11 >= lbl_80387918) && (((sp68 * sp18) + ((sp60 * sp10) + (sp64 * sp14))) > lbl_80387918)) {
                temp_f0_5 = var_f22 - temp_f1_11;
                if (var_f23 > temp_f0_5) {
                    var_r28 = var_r27;
                    var_f23 = temp_f0_5;
                }
            }
        }
        fn_8015E8DC(&sp4C, &sp4C, var_f22);
        var_r27 += 1;
        var_r29 += 0x2000;
    } while (var_r27 < 8);
    if (var_r28 >= 0) {
        temp_r3_2 = (s16) arg0->f_320;
        if ((temp_r3_2 < 0) || (temp_r3_2 == var_r28)) {
            arg0->f_322 = (s16) arg0->f_322 + 1;
            if ((s16) arg0->f_322 > 3) {
                temp_r29 = var_r28 << 0xD;
                arg0->f_32C = lbl_80387928;
                arg0->f_324 = fn_8015F068(temp_r29);
                arg0->f_328 = fn_8015EFD0((s32) temp_r29);
            }
        } else {
            arg0->f_322 = 0;
        }
        arg0->f_320 = (u16) var_r28;
    } else {
        arg0->f_322 = 0;
    }
    temp_f1_12 = arg0->f_32C;
    if (temp_f1_12 > lbl_80387918) {
        arg0->f_2B4 += lbl_80385B00 * (arg0->f_324 * temp_f1_12);
        arg0->f_2B8 += lbl_80385B00 * (arg0->f_328 * arg0->f_32C);
        arg0->f_32C -= lbl_80387944;
        if (arg0->f_32C <= lbl_80387918) {
            arg0->f_320 = -1U;
        }
    }
    temp_f1_13 = arg0->f_2F0;
    if (temp_f1_13 > lbl_80387918) {
        temp_f22_3 = temp_f1_13 / arg0->f_2F4;
        arg0->f_310 = fn_8003C9A4(0, 0x6000) + arg0->f_310 + 0x2000;
        temp_r0 = arg0->f_2ED;
        if ((s32) temp_r0 != 1) {
            if ((s32) temp_r0 < 1) {
                if ((s32) temp_r0 < 0) {

                } else {
                    arg0->f_2B4 += lbl_8038795C * (temp_f22_3 * fn_8015F068((u32) arg0->f_310));
                    arg0->f_2B8 += lbl_8038795C * (temp_f22_3 * fn_8015EFD0(arg0->f_310));
                }
            }
        } else {
            arg0->f_2B4 += temp_f22_3 * fn_8015F068((u32) arg0->f_310);
            arg0->f_2B8 += temp_f22_3 * fn_8015EFD0(arg0->f_310);
        }
        arg0->f_2F0 -= lbl_80385B08;
    }
    __m2c_bw1 = (arg0->f_2F0);
    return (*( s32 *)(void *)&__m2c_bw1);
}
