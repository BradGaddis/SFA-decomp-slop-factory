#include "types.h"

typedef struct S_auto_fn_80124720_text_0 {
    s32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x9C];
    s32 f_0A8;
    u8 pad_0AC[0x44];
    f32 f_0F0;
    u8 pad_0F4[0xFC];
    f32 f_1F0;
    f32 f_1F4;
    f32 f_1F8;
    u8 pad_1FC[0x60];
    s16 f_25C;
    s16 f_25E;
    s16 f_260;
    u8 pad_262[0x32];
    u8 f_294;
    u8 f_295;
} S_auto_fn_80124720_text_0;
extern f32 fn_80070990();
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern void fn_80019808();
extern void fn_80019898();
extern void fn_800198B8();
extern void fn_80019A1C();
extern void fn_80019B90();
extern void fn_80019BE0();
extern void fn_80019C50();
extern void fn_8015CD34();
extern void fn_8015CD98();
extern void fn_8015D214();
extern void fn_8015D25C();
extern void fn_8015D840();
extern void fn_801621B0();
extern const f32 lbl_8038A874;
extern const f32 lbl_8038A890;
extern u8 *lbl_802600F0;

void fn_80124720(S_auto_fn_80124720_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))

    S_auto_fn_80124720_text_0 *var_r28_2;
    S_auto_fn_80124720_text_0 *var_r29_2;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 var_r27_2;
    u32 var_r27;
    u8 *var_r28;
    u8 *var_r29;
    u8 *var_r30;

    arg0->f_295 = 0;
    temp_f31 = fn_80070990((void *) arg0->f_0A8, (u32) &arg0->pad_00C[0x34], arg0->f_0F0);
    fn_8015D214((s32) &arg0->pad_00C[0x34]);
    fn_80019BE0();
    fn_80019A1C(0U);
    fn_80019A1C(1U);
    fn_80019C50(&arg0->pad_0F4[0x9C]);
    fn_80019808(NULL, (f32 *) &arg0->pad_0F4[0xC4], (f32 *) &arg0->pad_0F4[0xAC]);
    fn_80019898(0, 1);
    if (temp_f31 > lbl_8038A874) {
        fn_801621B0((u32) arg0->f_0A8, temp_f31);
        arg0->f_295 += 1;
    }
    var_r29 = lbl_802600F0 + 0x1DC;
    var_r28 = lbl_802600F0 + 0x1D0;
    var_r27 = 0U;
    do {
        fn_8015CD34();
        fn_8015D840(M2C_FIELD(var_r29, f32 *, 0), M2C_FIELD(var_r29, f32 *, 4), M2C_FIELD(var_r29, f32 *, 8));
        fn_801621B0(*var_r28, temp_f31);
        fn_8015CD98();
        var_r27 += 1;
        var_r28 += 4;
        var_r29 += 0xC;
    } while (var_r27 < 3U);
    if ((s8) arg0->f_294 != 0) {
        fn_801621B0(0x906U, temp_f31);
    }
    temp_f31_2 = lbl_8038A874;
    var_r28_2 = arg0;
    var_r29_2 = arg0;
    var_r30 = lbl_802600F0 + 0x200;
    var_r27_2 = 0;
    do {
        fn_8015CD34();
        fn_8015D840(var_r28_2->f_1F0, var_r28_2->f_1F4, var_r28_2->f_1F8);
        temp_r3 = var_r29_2->f_260;
        if (temp_r3 != 0) {
            fn_8015D2A4((s32) temp_r3);
        }
        temp_r3_2 = var_r29_2->f_25C;
        if (temp_r3_2 != 0) {
            fn_8015D2A4((s32) temp_r3_2);
        }
        temp_r3_3 = var_r29_2->f_25E;
        if (temp_r3_3 != 0) {
            fn_8015D484((s32) temp_r3_3);
        }
        fn_8015D25C(&arg_sp10);
        /* add `extern f32 fn_80070990(s32);` at file scope if retail shows a bare `bl` with no conversion */
        /* add `extern f32 fn_80070990(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_80070990(*var_r30, (u32) &arg_sp10, lbl_8038A890);
        if (temp_f1 > temp_f31_2) {
            fn_801621B0((u32) *var_r30, temp_f1);
            arg0->f_295 += 1;
        }
        fn_8015CD98();
        var_r27_2 += 1;
        var_r29_2 += 6;
        var_r30 += 4;
        var_r28_2 += 0xC;
    } while (var_r27_2 < 9);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
