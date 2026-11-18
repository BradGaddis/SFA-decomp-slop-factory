#include "types.h"

typedef struct S_auto_fn_800520A0_text_0 {
    u8 pad_000[0x34];
    s32 f_034;
    u8 pad_038[0x48];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0x4A];
    u8 f_0E6;
    u8 pad_0E7[0x26];
    u8 f_10D;
    u8 pad_10E[0x2];
    f32 f_110;
    u8 pad_114[0x20];
    f32 f_134;
    u8 pad_138[0x4];
    f32 f_13C;
    u8 pad_140[0x16C];
    s32 f_2AC;
    u8 * f_2B0;
    f32 f_2B4;
    f32 f_2B8;
    f32 f_2BC;
    u8 pad_2C0[0x18];
    f32 f_2D8;
    f32 f_2DC;
    f32 f_2E0;
    f32 f_2E4;
    u8 pad_2E8[0x50];
    f32 f_338;
    f32 f_33C;
    f32 f_340;
    f32 f_344;
    f32 f_348;
    f32 f_34C;
    f32 f_350;
    f32 f_354;
    f32 f_358;
    f32 f_35C;
    f32 f_360;
    f32 f_364;
    f32 f_368;
    f32 f_36C;
    u16 f_370;
    u8 f_372;
    u8 pad_373[0x1];
    f32 f_374;
    f32 f_378;
    f32 f_37C;
    f32 f_380;
    u8 pad_384[0x16];
    u8 f_39A;
} S_auto_fn_800520A0_text_0;
extern f32 fn_8003C180();
extern f32 fn_80054C98();
extern f32 fn_8015EFD0();
extern f64 fn_8015F068();
extern void fn_80011F78();
extern void fn_8001295C();
extern void fn_800131C4();
extern void fn_80013228();
extern void fn_8004363C();
extern void fn_80046ABC();
extern void fn_80047C18();
extern void fn_8004A6E8();
extern void fn_80052F80();
extern void fn_80053628();
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern const f32 lbl_8038793C;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_80387954;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387960;
extern const f32 lbl_80387964;
extern const f32 lbl_80387968;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387970;
extern const f32 lbl_80387974;
extern const f32 lbl_80387978;
extern const f32 lbl_8038797C;
extern const f32 lbl_80387980;
extern const f32 lbl_80387984;
extern const f32 lbl_80387988;
extern const f32 lbl_8038798C;
extern const f32 lbl_80387990;
extern volatile f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_800520A0(S_auto_fn_800520A0_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    S_auto_fn_800520A0_text_0 *self = arg0;
    u32 sp20;
    u32 sp24;
    M2C_UNK sp70;
    M2C_UNK sp4C;
    M2C_UNK sp28;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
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
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f3;
    s32 temp_r30;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r6_2;

    if ((s32) self->f_2AC == 0) {
        self->f_10D |= 0x10;
        self->f_358 = self->f_110;
        self->f_35C = lbl_80387918;
        self->f_360 = lbl_80387918;
        self->f_36C = lbl_80387918;
        self->f_368 = lbl_80387918;
        self->f_364 = lbl_80387918;
        self->f_370 = -1U;
        self->f_372 = 0;
        self->f_378 = lbl_80387918;
        self->f_37C = lbl_80387918;
        if ((u8) self->f_39A == 0) {
            fn_8004363C((s32) self->f_0E6, 3, 2, 1U, lbl_8038795C);
        }
        self->f_2AC += 1;
    }
    if (((s16) self->f_370 < 0) && (self->f_360 >= lbl_80387970)) {
        self->f_370 = 0;
        temp_f1 = self->f_344;
        if (temp_f1 < lbl_8038793C) {
            var_f0 = lbl_80387974;
            temp_f3 = -temp_f1;
            temp_f1_2 = self->f_354;
            if (var_f0 > temp_f1_2) {

            } else {
                var_f0 = temp_f1_2;
            }
            self->f_374 = lbl_8038795C * (lbl_80387978 * (temp_f3 / (temp_f3 + var_f0)));
            self->f_370 = 1;
        }
    }
    temp_f2 = self->f_360;
    if (temp_f2 < lbl_8038797C) {
        self->f_35C += lbl_80385B08;
        self->f_360 = self->f_35C / lbl_80387960;
    } else {
        self->f_360 = temp_f2 + ((lbl_80387980 - temp_f2) / lbl_80387954);
    }
    temp_f1_3 = self->f_360;
    var_f0_2 = lbl_80387934;
    if (temp_f1_3 > var_f0_2) {

    } else {
        var_f0_2 = temp_f1_3;
    }
    self->f_360 = var_f0_2;
    temp_f3_2 = self->f_360;
    temp_r30 = (s32) (lbl_8038796C * temp_f3_2);
    if ((u8) self->f_372 != 0) {
        self->f_368 = fn_8003C180(1U, self->f_378, lbl_80387918, temp_f3_2);
    } else {
        temp_f0 = lbl_80387978 * (lbl_80387934 - fn_8015EFD0(temp_r30));
        self->f_378 = temp_f0;
        self->f_368 = temp_f0;
    }
    self->f_36C = lbl_80387984 * -fn_8015F068((u32) temp_r30);
    temp_f1_4 = self->f_360;
    if ((temp_f1_4 < lbl_80387988) || (temp_f1_4 > lbl_8038798C)) {
        self->f_110 = self->f_358 * fn_8015EFD0(temp_r30);
    } else {
        self->f_110 = lbl_80387918;
    }
    temp_f0_2 = self->f_360;
    if (temp_f0_2 > lbl_80387948) {
        var_f1 = fn_8003C180(1U, lbl_80387944, lbl_80387934, (temp_f0_2 - lbl_80387948) / lbl_80387948);
    } else {
        var_f1 = lbl_80387944;
    }
    temp_f4 = lbl_80387964 * fn_80054C98(self, self->f_134 * var_f1, lbl_80387918) * lbl_80385B00;
    var_f2 = lbl_80387990 * self->f_13C * lbl_80385B00;
    if (temp_f4 < lbl_80387918) {
        var_f1_2 = -temp_f4;
    } else {
        var_f1_2 = temp_f4;
    }
    if (var_f2 < lbl_80387918) {
        var_f0_3 = -var_f2;
    } else {
        var_f0_3 = var_f2;
    }
    if (var_f0_3 < var_f1_2) {
        var_f2 = temp_f4;
    }
    self->f_2E0 += var_f2;
    var_f1_3 = self->f_13C;
    if (var_f1_3 < lbl_80387918) {
        var_f1_3 = -var_f1_3;
    }
    if (var_f1_3 >= lbl_80387968) {
        temp_f1_5 = self->f_2E0;
        self->f_2E0 = -((lbl_80387968 * (lbl_80385B00 * temp_f1_5)) - temp_f1_5);
    } else {
        temp_f1_6 = self->f_2E0;
        self->f_2E0 = -((lbl_80387968 * (lbl_80385B00 * temp_f1_6)) - temp_f1_6);
    }
    var_f1_4 = self->f_13C;
    if (var_f1_4 < lbl_80387918) {
        var_f1_4 = -var_f1_4;
    }
    self->f_2E4 = var_f1_4;
    var_f0_4 = lbl_80387934;
    temp_f1_7 = self->f_2E4;
    if (temp_f1_7 > var_f0_4) {

    } else {
        var_f0_4 = temp_f1_7;
    }
    self->f_2E4 = var_f0_4;
    fn_8004A6E8(self->pad_000, -1);
    var_f3 = lbl_80387918;
    self->f_380 = -((lbl_80387948 * lbl_80385B00) - self->f_380);
    temp_f0_3 = self->f_380;
    if (var_f3 > temp_f0_3) {

    } else {
        var_f3 = temp_f0_3;
    }
    self->f_380 = var_f3;
    fn_80053628((s32) self, lbl_80385B00, lbl_80387948, var_f3);
    temp_r6 = self->f_2B0;
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((s32) &sp28, (s32) &sp8, 4, (s32) temp_r6);
    if ((s32) self->f_034 == 1) {
        sp10 = self->f_2B4 + self->f_364;
        sp14 = self->f_2B8 + self->f_368;
        sp18 = self->f_2BC + self->f_36C;
        fn_800131C4(&sp1C, &sp10, &sp28);
        sp8 = (s16) (lbl_8038796C * (self->f_2D8 - self->f_360));
    } else {
        fn_800131C4(&sp1C, &self->f_2B4, &sp28);
        sp8 = (s16) (lbl_8038796C * self->f_2D8);
    }
    spA = 0x8000 - (s32) (lbl_8038796C * self->f_2DC);
    spC = (s16) (lbl_8038796C * self->f_2E0);
    self->f_080 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp1C;
    self->f_084 = M2C_FIELD(self->f_2B0, f32 *, 4) + sp20;
    temp_r6_2 = self->f_2B0;
    self->f_088 = M2C_FIELD(temp_r6_2, f32 *, 8) + sp24;
    fn_8001295C((s32) &sp4C, (s32) &sp8, 4, (s32) temp_r6_2);
    fn_80013228(&sp70, &sp4C, &sp28);
    fn_80011F78((s32) &sp70, (s32) &sp8);
    self->f_090 = (s32) sp8;
    self->f_094 = (s32) spA;
    self->f_098 = (s32) spC;
    sp10 = self->f_2B4;
    sp14 = self->f_2B8;
    sp18 = self->f_2BC;
    fn_800131C4(&sp1C, &sp10, &sp28);
    self->f_348 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp1C;
    self->f_34C = M2C_FIELD(self->f_2B0, f32 *, 4) + sp20;
    self->f_350 = M2C_FIELD(self->f_2B0, f32 *, 8) + sp24;
    sp14 += lbl_8038793C;
    fn_800131C4(&sp1C, &sp10, &sp28);
    self->f_338 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp1C;
    self->f_33C = M2C_FIELD(self->f_2B0, f32 *, 4) + sp20;
    temp_r4 = self->f_2B0;
    temp_f1_8 = M2C_FIELD(temp_r4, f32 *, 8);
    self->f_340 = temp_f1_8 + sp24;
    fn_80052F80((s32) self, (s32) temp_r4, temp_f1_8);
    fn_80046ABC((s32) self);
    if (self->f_360 >= lbl_80387934) {
        if ((u8) self->f_39A == 0) {
            fn_8004363C((s32) self->f_0E6, 1, 1, 1U, lbl_8038795C);
        }
        self->f_360 = lbl_80387918;
        self->f_10D &= ~0x10;
        fn_80047C18((s32) self, 0, 0);
    }
}