#include "types.h"

typedef struct S_auto_fn_800AAEF0_text_0 {
    u8 pad_000[0x56];
    s16 f_056;
    s16 f_058;
    s16 f_05A;
    s16 f_05C;
    u8 pad_05E[0x10];
    s16 f_06E;
    s16 f_070;
    u8 pad_072[0x86];
    s32 f_0F8;
    u8 pad_0FC[0x104];
    f32 f_200;
    f32 f_204;
    f32 f_208;
    u8 pad_20C[0x24];
    s32 f_230;
    s32 f_234;
    s32 f_238;
    u8 pad_23C[0x14];
    s32 f_250;
} S_auto_fn_800AAEF0_text_0;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_8003E944();
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern s32 fn_8015D660();
extern s32 fn_801800C4();
extern void fn_80011CCC();
extern void fn_800138A0();
extern void fn_800182F0();
extern void fn_8008ADC0();
extern void fn_8015CD34();
extern void fn_8015CD98();
extern void fn_8015D1C4();
extern void fn_8015D840();
extern void fn_8015E974();
extern void fn_8017703C();
extern void memcpy();
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern const f32 lbl_80388E94;
extern const f32 lbl_80388EEC;
extern const f32 lbl_80388EF0;
extern const f32 lbl_80388EF4;
extern const f32 lbl_80388EF8;
extern const f32 lbl_80388EFC;
extern const f64 lbl_80388E80;
extern s32 lbl_80385194;
extern u8 lbl_8029A8B0[];

void fn_800AAEF0(S_auto_fn_800AAEF0_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    S_auto_fn_800AAEF0_text_0 *self = arg0;
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))

    f32 temp_f3;
    f32 temp_f4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r3;
    s32 var_r3_2;
    u8 *temp_r30;

    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x56) < -0x32) {
        var_r3 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x56) + 0x32;
    } else {
        var_r3 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x56) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x56) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    self->f_234 = (s32) -((lbl_80388EEC * (f32) var_r3) - (f32) self->f_234);
    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x58) < -0x32) {
        var_r3_2 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x58) + 0x32;
    } else {
        var_r3_2 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x58) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x58) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    self->f_230 = (s32) -((lbl_80388EEC * (f32) var_r3_2) - (f32) self->f_230);
    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x70) < -0x32) {
        var_r0 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x70) + 0x32;
    } else {
        var_r0 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x70) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x70) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    self->f_204 = -((lbl_80388EF0 * (f32) var_r0) - self->f_204);
    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x6E) < -0x32) {
        var_r0_2 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x6E) + 0x32;
    } else {
        var_r0_2 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x6E) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x6E) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    self->f_204 += lbl_80388EF0 * (f32) var_r0_2;
    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x5A) < -0x32) {
        var_r30 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x5A) + 0x32;
    } else {
        var_r30 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x5A) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x5A) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    if (var_r30 != 0) {
        self->f_200 += lbl_80388EF4 * ((f32) var_r30 * fn_8015EFD0(self->f_234));
        self->f_208 = -((lbl_80388EF4 * ((f32) var_r30 * fn_8015F068((u32) self->f_234))) - self->f_208);
    }
    if ((s16) M2C_FIELD(lbl_8029A8B0, s16 *, 0x5C) < -0x32) {
        var_r30_2 = M2C_FIELD(lbl_8029A8B0, s16 *, 0x5C) + 0x32;
    } else {
        var_r30_2 = (M2C_FIELD(lbl_8029A8B0, s16 *, 0x5C) - 0x32) & ((((u32) M2C_FIELD(lbl_8029A8B0, s16 *, 0x5C) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    if (var_r30_2 != 0) {
        self->f_200 = -((lbl_80388EF4 * ((f32) var_r30_2 * fn_8015F068((u32) self->f_234))) - self->f_200);
        self->f_208 = -((lbl_80388EF4 * ((f32) var_r30_2 * fn_8015EFD0(self->f_234))) - self->f_208);
    }
    fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
    fn_8015CD34();
    fn_8015D1C4();
    fn_8015D840(self->f_200, self->f_204, self->f_208);
    fn_8015D660(self->f_238);
    fn_8015D484(self->f_234);
    fn_8015D2A4(self->f_230);
    fn_8015E974((f32 *) &self->pad_20C[4], (f32 *) &self->pad_0FC[4]);
    fn_8015D1C4();
    fn_8015D660(self->f_238);
    fn_8015D484(self->f_234);
    fn_8015D2A4(self->f_230);
    fn_8015E974((f32 *) &self->pad_20C[0x14], (f32 *) &self->pad_0FC[0x14]);
    fn_8015CD98();
    fn_801800C4((s32) &self->f_200, (s32) &self->pad_20C[4], (s32) &self->pad_20C[0x14]);
    temp_r30 = (unsigned char *)(fn_8003E944(0) + 0x40);
    arg_sp18 = self->f_200;
    arg_sp1C = self->f_204;
    arg_sp20 = self->f_208;
    arg_sp10 = (s16) self->f_230;
    arg_sp10 = (s16) self->f_234;
    arg_sp14 = (s16) self->f_238;
    fn_800138A0((s32) &arg_sp70, (s32) &arg_sp10, 0, (s32) &arg_sp18);
    fn_80011CCC(&arg_sp30, &arg_sp70);
    memcpy(temp_r30 + 0x50, (s32) &arg_sp30, 0x40);
    M2C_FIELD(temp_r30, f32 *, 0x1C) = (f32) self->f_0F8;
    temp_f4 = lbl_80388EF8 * (f32) self->f_0F8;
    temp_f3 = temp_f4 / lbl_80388EFC;
    M2C_FIELD(temp_r30, f32 *, 0x3C) = temp_f3;
    M2C_FIELD(temp_r30, f32 *, 0x2C) = (f32) lbl_80388E88;
    M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) lbl_80388E88;
    M2C_FIELD(temp_r30, f32 *, 0x34) = (f32) lbl_80388E90;
    M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) lbl_80388E94;
    fn_800182F0((s32) temp_r30, 0, lbl_80388E90, lbl_80388E88, temp_f3, temp_f4, lbl_80388EF8, (f32) lbl_80388E80);
    lbl_80385194 = 1;
    if (!(self->f_250 & 0x200)) {
        fn_8008ADC0(0U);
    }
}
