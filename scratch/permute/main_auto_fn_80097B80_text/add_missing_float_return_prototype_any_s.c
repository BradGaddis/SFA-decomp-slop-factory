#include "types.h"

extern f32 fn_80070C78();
extern f32 fn_8016106C();
extern void fn_80014854();
extern void fn_80016D70();
extern void fn_80070B80();
extern void fn_80160E14();
extern void fn_80162610();
extern const f32 lbl_80388754;
extern const f32 lbl_80388758;
extern const f32 lbl_8038875C;
extern const f32 lbl_80388760;
extern const f32 lbl_80388764;
extern const f32 lbl_80388768;
extern const f32 lbl_8038876C;
extern const f32 lbl_80388770;
extern const f32 lbl_80388774;
extern const f32 lbl_80388778;
extern const f64 lbl_80388748;
extern s32 lbl_80385AE8;
extern u16 lbl_80385F98;
extern u8 lbl_802CF7C0[];
extern u8 lbl_80385F9A;

void fn_80097B80(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x90))
#define arg_sp4 (*(f32 *)(sp_frame - 0x8C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x88))
#define arg_spC (*(f32 *)(sp_frame - 0x84))
#define arg_sp10 (*(f32 *)(sp_frame - 0x80))
#define arg_sp14 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x78))
#define arg_sp1C (*(f32 *)(sp_frame - 0x74))
#define arg_sp20 (*(f32 *)(sp_frame - 0x70))
#define arg_sp24 (*(f32 *)(sp_frame - 0x6C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x68))
#define arg_sp2C (*(f32 *)(sp_frame - 0x64))
#define arg_sp30 (*(f32 *)(sp_frame - 0x60))
#define arg_sp34 (*(f32 *)(sp_frame - 0x5C))
#define arg_sp38 (*(f32 *)(sp_frame - 0x58))
#define arg_sp3C (*(f32 *)(sp_frame - 0x54))
#define arg_sp40 (*(f32 *)(sp_frame - 0x50))
#define arg_sp44 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp48 (*(f32 *)(sp_frame - 0x48))
#define arg_sp4C (*(f32 *)(sp_frame - 0x44))

    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f31;
    f32 var_f1;
    s32 var_r18;
    s32 var_r19;
    s32 var_r20;
    s32 var_r21;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r29;
    u8 *var_r27;
    u8 *var_r28;
    u8 temp_r0;

    if ((s8) lbl_80385F9A == 0) {
        lbl_80385F98 = 0x1414;
        lbl_80385F9A = 1;
    }
    arg_sp10 = lbl_80388758;
    arg_sp14 = lbl_80388758;
    arg_sp18 = lbl_80388758;
    arg_sp1C = lbl_8038875C;
    fn_80160E14((u32) (s16) lbl_80385F98, -1, &arg_sp10);
    fn_80014854((s32) &arg_sp20);
    fn_80162610(0);
    fn_8016106C((u32) (s16) lbl_80385F98, 3U);
    temp_f29 = lbl_8038876C;
    arg_sp48 = lbl_80388760;
    var_r21 = -2;
    temp_f31 = lbl_80388758;
    var_r24 = -0x40;
    temp_f27 = lbl_80388764;
    temp_f28 = lbl_80388768;
    do {
        var_r18 = -1;
        var_r25 = -0x10;
loop_4:
        var_r27 = lbl_802CF7C0;
        var_r26 = var_r24;
        var_r20 = 0;
loop_5:
        var_r29 = var_r25;
        var_r28 = var_r27;
        var_r19 = 0;
loop_6:
        arg_sp4C = temp_f28 * (f32) (var_r26 - 0x10);
        arg_sp44 = (temp_f29 * (f32) (var_r29 - 8)) + (temp_f27 * (f32) (var_r20 & 1));
        /* add `extern f32 fn_80070C78(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1 = fn_80070C78(&arg_sp44, arg_sp1C, lbl_80388754);
        if (temp_f1 >= temp_f31) {
            fn_80070B80(temp_f1);
            temp_r0 = *var_r28;
            if ((s8) temp_r0 != 0) {
                var_f1 = M2C_ERROR(/* Read from unset register $f1 */) * (lbl_80388770 + ((lbl_80388774 * (f32) ((s8) temp_r0 & 0x7F)) / lbl_80388778));
            } else {
                var_f1 = M2C_ERROR(/* Read from unset register $f1 */) * lbl_80388770;
            }
            if (lbl_80385AE8 & 1) {
                var_f1 *= lbl_80388774;
            }
            fn_80016D70((u32) (s16) lbl_80385F98, (u32) &arg_sp20, var_f1);
        }
        var_r19 += 1;
        var_r28 += 1;
        var_r29 += 1;
        if (var_r19 < 0x10) {
            goto loop_6;
        }
        var_r20 += 1;
        var_r26 += 1;
        var_r27 += 0x10;
        if (var_r20 < 0x20) {
            goto loop_5;
        }
        var_r18 += 1;
        var_r25 += 0x10;
        if (var_r18 < 2) {
            goto loop_4;
        }
        var_r21 += 1;
        var_r24 += 0x20;
    } while (var_r21 < 3);
}
