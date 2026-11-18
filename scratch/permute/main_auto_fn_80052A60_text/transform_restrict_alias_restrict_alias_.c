#include "types.h"

typedef struct S_auto_fn_80052A60_text_0 {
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
    u8 pad_0E7[0x4B];
    u16 f_132;
    f32 f_134;
    f32 f_138;
    f32 f_13C;
    u8 pad_140[0x128];
    s16 f_268;
    u8 pad_26A[0x42];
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
    u8 pad_2E8[0x1C];
    f32 f_304;
    u8 pad_308[0x30];
    f32 f_338;
    f32 f_33C;
    f32 f_340;
    u8 pad_344[0x4];
    f32 f_348;
    f32 f_34C;
    f32 f_350;
    u8 pad_354[0xC];
    f32 f_360;
    f32 f_364;
    f32 f_368;
    f32 f_36C;
    u8 pad_370[0x10];
    f32 f_380;
} S_auto_fn_80052A60_text_0;
extern f32 fn_80054C98();
extern s32 fn_8001D1C4();
extern void fn_80011F78();
extern void fn_8001295C();
extern void fn_800131C4();
extern void fn_80013228();
extern void fn_8001D100();
extern void fn_800456D8();
extern void fn_800459F0();
extern void fn_80046ABC();
extern void fn_80047C18();
extern void fn_80052F80();
extern void fn_80053628();
extern void fn_80054264();
extern void fn_80054840();
extern void fn_80091A44();
extern const f32 lbl_80387918;
extern const f32 lbl_80387928;
extern const f32 lbl_80387934;
extern const f32 lbl_8038793C;
extern const f32 lbl_80387964;
extern const f32 lbl_80387968;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387990;
extern const f32 lbl_8038799C;
extern const f32 lbl_803879A0;
extern const f32 lbl_803879A4;
extern f32 lbl_80385B00;
extern u8 lbl_802A2B60[];

void fn_80052A60(S_auto_fn_80052A60_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_auto_fn_80052A60_text_0 *self = arg0;
    u32 sp24;
    u32 sp28;
    M2C_UNK sp74;
    M2C_UNK sp50;
    M2C_UNK sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    s16 sp10;
    s16 spE;
    s16 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f3;
    s16 temp_r3;
    s16 var_r0;
    u16 temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r6_2;

    if ((s32) self->f_2AC == 0) {
        fn_800459F0(self);
        self->f_2AC += 1;
    }
    temp_f30 = self->f_134;
    sp8 = self->f_138;
    fn_800456D8((s32) self, (s32) &sp8);
    temp_f2 = self->f_138;
    if (temp_f2 < lbl_80387918) {
        var_f1 = -temp_f2;
    } else {
        var_f1 = temp_f2;
    }
    var_f3 = sp8;
    if (var_f3 < lbl_80387918) {
        var_f3 = -var_f3;
    }
    if (var_f3 < var_f1) {
        sp8 = temp_f2;
    }
    temp_f4 = lbl_80387964 * fn_80054C98(self, temp_f30, sp8) * lbl_80385B00;
    var_f2 = lbl_80387990 * (self->f_13C * lbl_80385B00);
    if (temp_f4 < lbl_80387918) {
        var_f1_2 = -temp_f4;
    } else {
        var_f1_2 = temp_f4;
    }
    if (var_f2 < lbl_80387918) {
        var_f0 = -var_f2;
    } else {
        var_f0 = var_f2;
    }
    if (var_f0 < var_f1_2) {
        var_f2 = temp_f4;
    }
    self->f_2E0 += var_f2 + M2C_ERROR(/* Read from unset register $f1 */);
    var_f1_3 = self->f_13C;
    if (var_f1_3 < lbl_80387918) {
        var_f1_3 = -var_f1_3;
    }
    if (var_f1_3 >= lbl_80387968) {
        temp_f1 = self->f_2E0;
        self->f_2E0 = -((lbl_80387968 * (lbl_80385B00 * temp_f1)) - temp_f1);
    } else {
        temp_f1_2 = self->f_2E0;
        self->f_2E0 = -((lbl_80387968 * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
    }
    var_f1_4 = self->f_13C;
    if (var_f1_4 < lbl_80387918) {
        var_f1_4 = -var_f1_4;
    }
    self->f_2E4 = var_f1_4;
    var_f0_2 = lbl_80387934;
    temp_f1_3 = self->f_2E4;
    if (temp_f1_3 > var_f0_2) {

    } else {
        var_f0_2 = temp_f1_3;
    }
    self->f_2E4 = var_f0_2;
    fn_80054840((s32) self, temp_f1_3, lbl_80387968, lbl_80385B00);
    fn_80054264((s32) self);
    fn_80053628((s32) self);
    temp_r6 = self->f_2B0;
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spE = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    sp10 = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((s32) &sp2C, (s32) &spC, 4, (s32) temp_r6);
    if ((s32) self->f_034 == 1) {
        sp14 = self->f_2B4 + self->f_364;
        sp18 = self->f_2B8 + self->f_368;
        sp1C = self->f_2BC + self->f_36C;
        fn_800131C4(&sp20, &sp14, &sp2C);
        spC = (s16) (lbl_8038796C * (self->f_2D8 - self->f_360));
    } else {
        fn_800131C4(&sp20, &self->f_2B4, &sp2C);
        spC = (s16) (lbl_8038796C * self->f_2D8);
    }
    spE = 0x8000 - (s32) (lbl_8038796C * self->f_2DC);
    sp10 = (s16) (lbl_8038796C * self->f_2E0);
    self->f_080 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp20;
    self->f_084 = M2C_FIELD(self->f_2B0, f32 *, 4) + sp24;
    temp_r6_2 = self->f_2B0;
    self->f_088 = M2C_FIELD(temp_r6_2, f32 *, 8) + sp28;
    fn_8001295C((s32) &sp50, (s32) &spC, 4, (s32) temp_r6_2);
    fn_80013228(&sp74, &sp50, &sp2C);
    fn_80011F78((s32) &sp74, (s32) &spC);
    self->f_090 = (s32) spC;
    self->f_094 = (s32) spE;
    self->f_098 = (s32) sp10;
    sp14 = self->f_2B4;
    sp18 = self->f_2B8;
    sp1C = self->f_2BC;
    fn_800131C4(&sp20, &sp14, &sp2C);
    self->f_348 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp20;
    self->f_34C = M2C_FIELD(self->f_2B0, f32 *, 4) + sp24;
    self->f_350 = M2C_FIELD(self->f_2B0, f32 *, 8) + sp28;
    sp18 += lbl_8038793C;
    fn_800131C4(&sp20, &sp14, &sp2C);
    self->f_338 = M2C_FIELD(self->f_2B0, f32 *, 0) + sp20;
    self->f_33C = M2C_FIELD(self->f_2B0, f32 *, 4) + sp24;
    temp_r4 = self->f_2B0;
    temp_f1_4 = M2C_FIELD(temp_r4, f32 *, 8);
    self->f_340 = temp_f1_4 + sp28;
    fn_80052F80((s32) self, (s32) temp_r4, temp_f1_4);
    fn_80046ABC((s32) self);
    if (fn_8001D1C4() != 0) {
        temp_r3 = self->f_268;
        var_r0 = 1;
        if (temp_r3 >= 1) {
            var_r0 = temp_r3;
        }
        self->f_268 = var_r0;
        goto block_36;
    }
    if ((s16) self->f_268 <= 0) {
        fn_8001D100(lbl_80387928);
        M2C_FIELD(lbl_802A2B60, u8 *, 0x177) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x177) | 1);
        fn_80047C18(self, 3);
        return;
    }
block_36:
    temp_r3_2 = self->f_132;
    if ((temp_r3_2 & 0x40) && (self->f_380 >= lbl_8038799C)) {
        fn_80091A44((s32) self->f_0E6, 0x110, 0, 0, 0, lbl_80387934, lbl_80387918);
        fn_80047C18(self, 1);
        return;
    }
    if (temp_r3_2 & 0x800) {
        self->f_304 = lbl_803879A0;
        fn_80047C18(self, 2);
        return;
    }
    if (temp_r3_2 & 0x1000) {
        self->f_304 = lbl_803879A4;
        fn_80047C18(self, 2);
    }
}
