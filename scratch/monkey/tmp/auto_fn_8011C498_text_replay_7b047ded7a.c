#include "types.h"

typedef struct S_auto_fn_8011C498_text_0 {
    u8 pad_000[0xA8];
    s32 f_0A8;
    u8 pad_0AC[0x24];
    s32 f_0D0;
    s32 f_0D4;
    s32 f_0D8;
    u8 pad_0DC[0x6];
    u8 f_0E2;
    u8 pad_0E3[0x1];
    s32 f_0E4;
} S_auto_fn_8011C498_text_0;
extern f32 fn_80070990();
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern s32 fn_8015D660();
extern void fn_80019808();
extern void fn_80019898();
extern void fn_800198B8();
extern void fn_80019A1C();
extern void fn_80019B90();
extern void fn_80019BE0();
extern void fn_80019C50();
extern void fn_8015D214();
extern void fn_8015D840();
extern void fn_801621B0();
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;
extern const f32 lbl_8038A750;
extern const f32 lbl_8038A754;
extern const f64 lbl_8038A710;
extern u8 lbl_8025FDAC[];

void fn_8011C498(S_auto_fn_8011C498_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r27;
    u8 *temp_r31;
    u8 *var_r28;

    temp_r31 = &arg0->pad_000[0x40];
    temp_f1 = fn_80070990((void *) arg0->f_0A8, (u32) temp_r31, lbl_8038A6DC);
    if (lbl_8038A6D8 == temp_f1) {
        arg0->f_0E2 = 0;
        return;
    }
    arg0->f_0E2 = 1;
    fn_8015D214((s32) temp_r31);
    fn_80019BE0();
    fn_80019A1C(0U);
    fn_80019A1C(1U);
    fn_80019C50(arg0 + 0x1D0);
    fn_80019808(NULL, arg0 + 0x1F8, arg0 + 0x1E0);
    fn_80019898(0, 1);
    temp_r3 = arg0->f_0D0;
    if (temp_r3 != 0) {
        fn_8015D2A4(temp_r3);
    }
    temp_r3_2 = arg0->f_0D4;
    if (temp_r3_2 != 0) {
        fn_8015D484(temp_r3_2);
    }
    temp_r3_3 = arg0->f_0D8;
    if (temp_r3_3 != 0) {
        fn_8015D660(temp_r3_3);
    }
    fn_801621B0((u32) arg0->f_0A8, temp_f1);
    fn_8015D214((s32) (arg0 + 0x100));
    fn_801621B0(0x47DU, temp_f1);
    fn_801621B0(0x47FU, temp_f1);
    fn_8015D214((s32) (arg0 + 0x140));
    fn_801621B0(0x47EU, temp_f1);
    fn_8015D214((s32) (arg0 + 0x180));
    fn_801621B0(0x480U, temp_f1);
    temp_f30 = lbl_8038A750;
    var_r28 = lbl_8025FDAC;
    temp_f28 = lbl_8038A754;
    var_r27 = 0;
    do {
        fn_8015D214((s32) temp_r31);
        fn_8015D840(M2C_FIELD(var_r28, f32 *, 0), M2C_FIELD(var_r28, f32 *, 4), M2C_FIELD(var_r28, f32 *, 8));
        fn_8015D660((s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0x10) / temp_f28)));
        fn_8015D484((s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0xE) / temp_f28)));
        fn_8015D2A4(arg0->f_0E4 + (s32) (temp_f30 * ((f32) M2C_FIELD(var_r28, s16 *, 0xC) / temp_f28)));
        fn_801621B0(0x481U, temp_f1);
        var_r27 += 1;
        var_r28 += 0x14;
    } while (var_r27 < 3);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
