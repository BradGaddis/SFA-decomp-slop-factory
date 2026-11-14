#include "types.h"

extern f32 fn_8003C370(s32, s32, s32, s32, s32);
extern f32 fn_8003C180(s32, s32, s32, s32);

extern s8 fn_801147F4();                                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227AC8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern s32 lbl_80385D60;
extern const f32 lbl_80387918;
extern const f32 lbl_80387924;
extern f32 lbl_80387928;
extern f32 lbl_80387934;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387964;
extern f32 lbl_8038796C;
extern f32 lbl_80387970;
extern f32 lbl_803879AC;
extern const f32 lbl_803879B0;
extern const f32 lbl_803879B4;
extern const f32 lbl_803879B8;

extern f32 fn_80061F84();
extern f32 fn_8015ECBC();
extern f32 fn_8015ECE4();
extern f64 fn_8015EFD0();
extern f32 fn_8015F068();
void fn_80053628(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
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
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r6;
    M2C_UNK *var_r4;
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
    f32 temp_f1_14;
    f32 temp_f1_15;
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
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_ret;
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
    s16 var_r27;
    s16 var_r28;
    s32 temp_r29;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r26;
    s32 var_r29;
    u8 temp_r0;
    u8 *temp_r3;

    u8 *sp68;
    u8 *sp18;
    u8 *sp60;
    u8 *sp64;
    u8 *sp14;
    __typeof__(fn_8015ECE4(temp_f1_10, ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_8015ECE4(temp_f1_11, ((s32)0), ((s32)0), ((s32)0))) __m2c_bw2;
    __typeof__(fn_8015ECE4(temp_f1_12, ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    __typeof__(fn_80061F84(arg0 + 0x80, (u32) &sp10, (u32) &sp58, arg0, 0x4002U, lbl_80387934, var_f22, ((s32)0), ((s32)0), ((s32)0))) __m2c_bw4;
    if (fn_801147F4() != 0) {
        var_f27 = lbl_80387964;
    } else {
        var_f27 = lbl_80387934;
    }
    temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_r3 = (u8 *)&lbl_80227AC8 + 0x24;
    temp_f2 = *(temp_r3 + (lbl_80385D60 * 0x58));
    temp_f4 = M2C_FIELD(temp_r4, f32 *, 0x18) + temp_f2;
    temp_f5 = M2C_FIELD(temp_r4, f32 *, 0x14) - temp_f2;
    if (temp_f4 > temp_f5) {
        M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) ((temp_f4 + temp_f5) * lbl_80387948);
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x314) != 0) {
        M2C_FIELD(arg0, f32 *, 0x334) = (f32) ((M2C_FIELD(arg0, f32 *, 0x30C) * M2C_FIELD(arg0, f32 *, 0x27C)) / M2C_FIELD(arg0, f32 *, 0x280));
    } else {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 2) {
            M2C_FIELD(arg0, f32 *, 0x334) = (f32) (var_f27 * (-M2C_FIELD(arg0, f32 *, 0x2D8) * M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 4)));
        } else {
            M2C_FIELD(arg0, f32 *, 0x334) = (f32) (var_f27 * (-M2C_FIELD(arg0, f32 *, 0x2D8) * *((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58))));
        }
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x334);
        var_f3 = M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 8);
        temp_f1 = -var_f3;
        if (temp_f1 > temp_f2_2) {
            var_f0 = temp_f1;
        } else {
            var_f0 = temp_f2_2;
        }
        if (var_f3 < var_f0) {

        } else if (temp_f1 > temp_f2_2) {
            var_f3 = temp_f1;
        } else {
            var_f3 = temp_f2_2;
        }
        M2C_FIELD(arg0, f32 *, 0x334) = var_f3;
    }
    var_f24 = (M2C_FIELD(arg0, f32 *, 0x334) * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2B8);
    if (var_f24 < temp_f4) {
        temp_r5 = lbl_80385D60 * 0x58;
        var_f24 -= fn_8003C370((s32) temp_r3, (s32) ((u8 *)&lbl_80227AC8 + temp_r5), temp_r5, ((s32)0), ((s32)0));
    } else if (var_f24 > temp_f5) {
        temp_r5_2 = lbl_80385D60 * 0x58;
        var_f24 -= fn_8003C370((s32) temp_r3, (s32) ((u8 *)&lbl_80227AC8 + temp_r5_2), temp_r5_2, ((s32)0), ((s32)0));
    }
    M2C_FIELD(arg0, f32 *, 0x2B8) = var_f24;
    temp_r4_2 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_f2_3 = M2C_FIELD(temp_r4_2, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x2D0) = (f32) ((lbl_8038795C * ((M2C_FIELD(arg0, f32 *, 0x2B8) - temp_f2_3) / (M2C_FIELD(temp_r4_2, f32 *, 0x14) - temp_f2_3))) - lbl_80387934);
    temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_f23 = M2C_FIELD(temp_r4_3, f32 *, 0x18);
    temp_f25 = M2C_FIELD(temp_r4_3, f32 *, 0x14);
    temp_f22 = fn_8003C180((s32) M2C_FIELD(arg0, u8 *, 0x398), (s32) ((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), ((s32)0), ((s32)0));
    temp_ret = fn_8003C180((s32) M2C_FIELD(arg0, u8 *, 0x398), (s32) ((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), ((s32)0), ((s32)0));
    temp_f4_2 = temp_f23 + temp_f22;
    temp_f1_2 = temp_f25 - temp_ret;
    if (temp_f4_2 > temp_f1_2) {
        M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) ((temp_f4_2 + temp_f1_2) * lbl_80387948);
    } else {
        M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (((temp_f1_2 - temp_f4_2) * ((-((M2C_FIELD(arg0, f32 *, 0x2D8) * M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x20)) - var_f24) - temp_f23) / (temp_f25 - temp_f23))) + temp_f4_2);
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) && ((s16) M2C_FIELD(arg0, s16 *, 0x370) == 1)) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x372) != 0) {
            M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) + fn_8003C180(1, (s32) (u32) (*( u64 *)(void *)&(temp_ret)), ((s32)0), ((s32)0)));
        } else {
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x374) * ((lbl_80387948 * -fn_8015EFD0((s32) (lbl_8038796C * ((M2C_FIELD(arg0, f32 *, 0x360) - lbl_80387970) / lbl_803879AC)))) + lbl_80387948);
            M2C_FIELD(arg0, f32 *, 0x37C) = temp_f1_3;
            M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) + temp_f1_3);
        }
    }
    var_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_f2_4 = *((u8 *)&lbl_80227AC8 + 0x28 + (lbl_80385D60 * 0x58));
    temp_f24 = M2C_FIELD(var_r4, f32 *, 0xC) + temp_f2_4;
    temp_f25_2 = M2C_FIELD(var_r4, f32 *, 0x10) - temp_f2_4;
    if (temp_f24 > temp_f25_2) {
        M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) (lbl_80387948 * (temp_f24 + temp_f25_2));
    }
    temp_f26 = M2C_FIELD(arg0, f32 *, 0x2B4);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x314) != 0) {
        M2C_FIELD(arg0, f32 *, 0x330) = (f32) ((M2C_FIELD(arg0, f32 *, 0x308) * M2C_FIELD(arg0, f32 *, 0x27C)) / M2C_FIELD(arg0, f32 *, 0x280));
    } else {
        if ((M2C_FIELD(arg0, f32 *, 0x2E4) > lbl_80387918) && ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 2) && (((temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x2DC), (temp_f2_5 > lbl_80387918)) && (M2C_FIELD(arg0, f32 *, 0x2E0) > lbl_80387918)) || ((temp_f2_5 < lbl_80387918) && (M2C_FIELD(arg0, f32 *, 0x2E0) < lbl_80387918)))) {
            var_r4 = &lbl_80227AC8;
            M2C_FIELD(arg0, f32 *, 0x330) = (f32) (var_f27 * (temp_f2_5 * M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0xC)));
            temp_f2_6 = M2C_FIELD(arg0, f32 *, 0x330);
            var_f3_2 = M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x10);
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
            M2C_FIELD(arg0, f32 *, 0x330) = var_f3_2;
        } else {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 2) {
                M2C_FIELD(arg0, f32 *, 0x330) = (f32) (var_f27 * (M2C_FIELD(arg0, f32 *, 0x2DC) * M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 4)));
            } else {
                M2C_FIELD(arg0, f32 *, 0x330) = (f32) (var_f27 * (M2C_FIELD(arg0, f32 *, 0x2DC) * *((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58))));
            }
            temp_f2_7 = M2C_FIELD(arg0, f32 *, 0x330);
            var_f3_3 = M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 8);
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
            M2C_FIELD(arg0, f32 *, 0x330) = var_f3_3;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) {
            if (M2C_FIELD(arg0, f32 *, 0x360) > lbl_803879B4) {
                var_f1 = fn_8003C180(1, (s32) var_r4, ((s32)0), ((s32)0));
            } else {
                var_f1 = lbl_803879B0;
            }
            M2C_FIELD(arg0, f32 *, 0x330) = (f32) (M2C_FIELD(arg0, f32 *, 0x330) * var_f1);
        }
    }
    var_f26 = (M2C_FIELD(arg0, f32 *, 0x330) * lbl_80385B00) + temp_f26;
    if (var_f26 < temp_f24) {
        temp_r4_4 = lbl_80385D60 * 0x58;
        var_f26 -= fn_8003C370((s32) ((u8 *)&lbl_80227AC8 + temp_r4_4), temp_r4_4, ((s32)0), ((s32)0), ((s32)0));
    } else if (var_f26 > temp_f25_2) {
        temp_r4_5 = lbl_80385D60 * 0x58;
        var_f26 -= fn_8003C370((s32) ((u8 *)&lbl_80227AC8 + temp_r4_5), temp_r4_5, ((s32)0), ((s32)0), ((s32)0));
    }
    M2C_FIELD(arg0, f32 *, 0x2B4) = var_f26;
    temp_r4_6 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_f2_8 = M2C_FIELD(temp_r4_6, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) ((lbl_8038795C * ((M2C_FIELD(arg0, f32 *, 0x2B4) - temp_f2_8) / (M2C_FIELD(temp_r4_6, f32 *, 0x10) - temp_f2_8))) - lbl_80387934);
    temp_r4_7 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    temp_f22_2 = M2C_FIELD(temp_r4_7, f32 *, 0xC);
    temp_f23_2 = M2C_FIELD(temp_r4_7, f32 *, 0x10);
    temp_f1_6 = fn_8003C180((s32) M2C_FIELD(arg0, u8 *, 0x398), (s32) ((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), ((s32)0), ((s32)0));
    temp_f4_3 = temp_f22_2 + temp_f1_6;
    temp_f1_7 = temp_f23_2 - temp_f1_6;
    if (temp_f4_3 > temp_f1_7) {
        M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) ((temp_f4_3 + temp_f1_7) * lbl_80387948);
    } else {
        M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) (((temp_f1_7 - temp_f4_3) * ((((M2C_FIELD(arg0, f32 *, 0x2DC) * M2C_FIELD(((u8 *)&lbl_80227AC8 + (lbl_80385D60 * 0x58)), f32 *, 0x20)) + var_f26) - temp_f22_2) / (temp_f23_2 - temp_f22_2))) + temp_f4_3);
    }
    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x2B0);
    var_r28 = -1;
    temp_f4_4 = M2C_FIELD(temp_r6, f32 *, 0xC) - lbl_80387924;
    temp_f3 = M2C_FIELD(temp_r6, f32 *, 0x14) - lbl_80387924;
    temp_f1_8 = M2C_FIELD(temp_r6, f32 *, 0x10) + lbl_80387924;
    temp_f28 = M2C_FIELD(arg0, f32 *, 0x2B4);
    temp_f0 = M2C_FIELD(temp_r6, f32 *, 0x18) + lbl_80387924;
    temp_f27 = M2C_FIELD(arg0, f32 *, 0x2B8);
    spB8 = lbl_80387918;
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spB0 = temp_f4_4;
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spB4 = temp_f3;
    spBC = temp_f1_8;
    spC0 = temp_f3;
    spC4 = lbl_80387918;
    spC8 = temp_f1_8;
    spCC = temp_f0;
    spD0 = lbl_80387918;
    spD4 = temp_f4_4;
    spD8 = temp_f0;
    spDC = lbl_80387918;
    spE0 = temp_f4_4;
    spE4 = temp_f3;
    spE8 = lbl_80387918;
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((s32) &sp8C, (s32) &sp8, 4);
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
        temp_f1_9 = temp_f30 * fn_8015EFD0(var_r29);
        sp54 = temp_f31;
        var_r31 = &spB0;
        var_r26 = 0;
        sp50 = temp_f1_9;
loop_76:
        sp34 = M2C_FIELD(var_r31, f32 *, 0) - temp_f28;
        sp38 = M2C_FIELD(var_r31, f32 *, 4) - temp_f27;
        sp3C = M2C_FIELD(var_r31, f32 *, 8) - temp_f31;
        fn_80032148(&sp28, &sp4C, &sp34);
        sp34 = M2C_FIELD(var_r31, f32 *, 0xC) - temp_f28;
        sp38 = M2C_FIELD(var_r31, f32 *, 0x10) - temp_f27;
        sp3C = M2C_FIELD(var_r31, f32 *, 0x14) - temp_f31;
        fn_80032148(&sp1C, &sp4C, &sp34);
        ((s32)0);
        if ((fn_8015ECBC(&sp28, &sp1C) == temp_f31) && (temp_f0_3 = M2C_FIELD(var_r31, f32 *, 0), temp_f4_5 = M2C_FIELD(var_r31, f32 *, 4), temp_f0_4 = M2C_FIELD(var_r31, f32 *, 8), sp40 = M2C_FIELD(var_r31, f32 *, 0xC) - temp_f0_3, sp34 = temp_f28 - temp_f0_3, sp44 = M2C_FIELD(var_r31, f32 *, 0x10) - temp_f4_5, sp48 = M2C_FIELD(var_r31, f32 *, 0x14) - temp_f0_4, sp38 = temp_f27 - temp_f4_5, sp3C = temp_f31 - temp_f0_4, fn_80032148(&sp28, &sp40, &sp34), sp34 = (temp_f28 + temp_f0_2) - M2C_FIELD(var_r31, f32 *, 0), sp38 = (temp_f27 + temp_f1_9) - M2C_FIELD(var_r31, f32 *, 4), sp3C = temp_f24_2 - M2C_FIELD(var_r31, f32 *, 8), fn_80032148(&sp1C, &sp40, &sp34), temp_f1_10 = fn_8015ECBC(&sp28, &sp1C), ((s32)0), ((temp_f1_10 == lbl_80387918) != 0))) {
            __m2c_bw1 = (fn_8015ECE4(temp_f1_10, ((s32)0), ((s32)0), ((s32)0)));
            temp_f1_11 = (*( f32 *)(void *)&__m2c_bw1);
            __m2c_bw2 = (fn_8015ECE4(temp_f1_11, ((s32)0), ((s32)0), ((s32)0)));
            temp_f1_12 = (*( f32 *)(void *)&__m2c_bw2);
            temp_f26_2 = temp_f1_12 / temp_f1_11;
            __m2c_bw3 = (fn_8015ECE4(temp_f1_12, ((s32)0), ((s32)0), ((s32)0)));
            var_f22 *= temp_f26_2 / (temp_f26_2 + ((*( f32 *)(void *)&__m2c_bw3) / temp_f1_11));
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
            __m2c_bw4 = (fn_80061F84(arg0 + 0x80, (u32) &sp10, (u32) &sp58, arg0, 0x4002U, lbl_80387934, var_f22, ((s32)0), ((s32)0), ((s32)0)));
            temp_f1_13 = (*( f32 *)(void *)&__m2c_bw4);
            ((s32)0);
            if ((temp_f1_13 == lbl_80387918) && ((((u32) sp68 * (u32) sp18) + (((u32) sp60 * sp10) + ((u32) sp64 * (u32) sp14))) > lbl_80387918)) {
                temp_f0_5 = var_f22 - temp_f1_13;
                if (var_f23 > temp_f0_5) {
                    var_r28 = var_r27;
                    var_f23 = temp_f0_5;
                }
            }
        }
        fn_8015E8DC(&sp4C, &sp4C, ((s32)0));
        var_r27 += 1;
        var_r29 += 0x2000;
    } while (var_r27 < 8);
    if (var_r28 >= 0) {
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x320);
        if ((temp_r3_2 < 0) || (temp_r3_2 == var_r28)) {
            M2C_FIELD(arg0, s16 *, 0x322) = (s16) (M2C_FIELD(arg0, s16 *, 0x322) + 1);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x322) > 3) {
                temp_r29 = var_r28 << 0xD;
                M2C_FIELD(arg0, f32 *, 0x32C) = (f32) lbl_80387928;
                M2C_FIELD(arg0, f32 *, 0x324) = fn_8015F068(temp_r29);
                M2C_FIELD(arg0, f32 *, 0x328) = fn_8015EFD0(temp_r29);
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x322) = 0;
        }
        M2C_FIELD(arg0, s16 *, 0x320) = var_r28;
    } else {
        M2C_FIELD(arg0, s16 *, 0x322) = 0;
    }
    temp_f1_14 = M2C_FIELD(arg0, f32 *, 0x32C);
    if (temp_f1_14 > lbl_80387918) {
        M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) ((lbl_80385B00 * (M2C_FIELD(arg0, f32 *, 0x324) * temp_f1_14)) + M2C_FIELD(arg0, f32 *, 0x2B4));
        M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) ((lbl_80385B00 * (M2C_FIELD(arg0, f32 *, 0x328) * M2C_FIELD(arg0, f32 *, 0x32C))) + M2C_FIELD(arg0, f32 *, 0x2B8));
        M2C_FIELD(arg0, f32 *, 0x32C) = (f32) (M2C_FIELD(arg0, f32 *, 0x32C) - lbl_80387944);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x32C) == lbl_80387918) {
            M2C_FIELD(arg0, s16 *, 0x320) = -1;
        }
    }
    temp_f1_15 = M2C_FIELD(arg0, f32 *, 0x2F0);
    if (temp_f1_15 > lbl_80387918) {
        temp_f22_3 = temp_f1_15 / M2C_FIELD(arg0, f32 *, 0x2F4);
        M2C_FIELD(arg0, s32 *, 0x310) = (s32) (fn_8003C9A4(0, 0x6000) + M2C_FIELD(arg0, s32 *, 0x310) + 0x2000);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x2ED);
        if ((s32) temp_r0 != 1) {
            if ((s32) temp_r0 < 1) {
                if ((s32) temp_r0 < 0) {

                } else {
                    M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) ((lbl_8038795C * (temp_f22_3 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x310)))) + M2C_FIELD(arg0, f32 *, 0x2B4));
                    M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) ((lbl_8038795C * (temp_f22_3 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x310)))) + M2C_FIELD(arg0, f32 *, 0x2B8));
                }
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) ((temp_f22_3 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x310))) + M2C_FIELD(arg0, f32 *, 0x2B4));
            M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) ((temp_f22_3 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x310))) + M2C_FIELD(arg0, f32 *, 0x2B8));
        }
        M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2F0) - lbl_80385B08);
    }
}
