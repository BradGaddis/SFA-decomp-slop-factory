#include "types.h"
extern u32 fn_800E9D04();

typedef struct S_auto_fn_800E9B08_text_0 {
    u8 pad_000[0x20];
    s32 f_020;
    u8 __attribute__((aligned(16))) pad_024[0x4];
    s32 f_028;
    u8 pad_02C[0x14];
    f64 f_040;
    f64 f_048;
    f64 f_050;
    f64 f_058;
    f64 f_060;
    f64 f_068;
    f32 f_070;
    f32 f_074;
    f32 f_078;
    u8 pad_07C[0x4];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x34];
    f32 f_0C0;
    f32 f_0C4;
    f32 f_0C8;
    f32 f_0CC;
    f32 f_0D0;
    f32 f_0D4;
    s32 f_0D8;
    u8 pad_0DC[0x18];
    f32 f_0F4;
    u8 pad_0F8[0x4];
    s32 f_0FC;
    u16 f_100;
    u8 f_102;
    u8 pad_103[0x1];
    s32 f_104;
} S_auto_fn_800E9B08_text_0;
typedef struct S_auto_fn_800E9B08_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_800E9B08_text_1;
extern f32 fn_80066520();
extern void fn_800D2EF8();
extern void fn_800D32DC();
extern void fn_800D335C();
extern const f32 lbl_80389708;
extern const f32 lbl_8038972C;
extern const f32 lbl_80389770;
extern u8 lbl_80212980[];
extern u8 lbl_80214F58[];

void fn_800E9B08(S_auto_fn_800E9B08_text_0 *arg0, S_auto_fn_800E9B08_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2) {
    u32 sp3A;
    u32 sp3C;
    u32 sp40;
    u32 sp44;
    M2C_UNK sp34;
    f32 sp30;
    s32 sp2C;                                       /* compiler-managed */
    s32 sp28;                                       /* compiler-managed */
    s32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 var_r3;
    u8 var_r0;

    arg0->f_020 = (s32) fn_800E9D04;
    arg0->f_028 = 0;
    arg0->f_080 = arg1->f_000;
    arg0->f_084 = arg1->f_004;
    arg0->f_088 = arg1->f_008;
    arg0->f_040 = M2C_FIELD(lbl_80212980, f64 *, 0);
    arg0->f_048 = M2C_FIELD(lbl_80212980, f64 *, 8);
    arg0->f_050 = M2C_FIELD(lbl_80212980, f64 *, 0x10);
    arg0->f_058 = M2C_FIELD(lbl_80212980, f64 *, 0x18);
    arg0->f_060 = M2C_FIELD(lbl_80212980, f64 *, 0x20);
    arg0->f_068 = M2C_FIELD(lbl_80212980, f64 *, 0x28);
    M2C_FIELD(arg0, f64 *, 0x70) = (f64) M2C_FIELD(lbl_80212980, f64 *, 0x30);
    M2C_FIELD(arg0, f64 *, 0x78) = (f64) M2C_FIELD(lbl_80212980, f64 *, 0x38);
    arg0->f_070 = arg0->f_080;
    arg0->f_074 = arg0->f_084;
    temp_f1 = arg0->f_088;
    arg0->f_078 = temp_f1;
    arg0->f_0C4 = lbl_80389708;
    arg0->f_0C0 = lbl_80389708;
    sp28 = M2C_FIELD(lbl_80214F58, s32 *, 0);
    sp2C = M2C_FIELD(lbl_80214F58, s32 *, 4);
    sp30 = M2C_FIELD(lbl_80214F58, f32 *, 8);
    sp28 = arg0->f_080;
    sp2C = arg0->f_084;
    sp30 = arg0->f_088;
    arg0->f_0C8 = fn_80066520((s32) &sp28, (s32) &sp34, 0, 0x7FF, M2C_FIELD(lbl_80214F58, s32 *, 4), M2C_FIELD(lbl_80214F58, s32 *, 0), (s32) lbl_80214F58, temp_f1);
    var_r0 = 0;
    if ((sp3A == 4) || (sp3A == 5)) {
        var_r0 = 1;
    }
    var_r3 = 0x17C;
    if (var_r0 != 0) {
        var_r3 = 0x17D;
    }
    arg0->f_104 = var_r3;
    arg0->f_0CC = sp3C;
    arg0->f_0D0 = sp40;
    arg0->f_0D4 = sp44;
    arg0->f_0D8 = (s32) arg0;
    arg0->f_0FC = 0x7F0;
    arg0->f_0F4 = lbl_80389770;
    arg0->f_100 = 0xA8;
    arg0->f_102 = 6;
    sp20 = 0;
    sp24 = -1;
    fn_800D335C((s32) &sp18, (s32) &sp20, (s32) arg0, 0x17B, 0, 0, 0, 1, lbl_8038972C);
    sp10 = sp20;
    sp14 = sp24;
    fn_800D2EF8((s32) &sp10, (s32) &arg0->f_040, sp20);
    sp8 = sp20;
    spC = sp24;
    fn_800D32DC(&sp8, 1U, lbl_80389708, lbl_80389708);
}
