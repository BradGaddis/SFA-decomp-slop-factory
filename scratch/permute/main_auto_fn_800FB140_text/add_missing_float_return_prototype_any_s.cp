#include "types.h"

typedef struct S_auto_fn_800FB140_text_0 {
    f32 f_000;
    f32 f_004;
    u8 pad_008[0x8];
    f32 f_010;
    f32 f_014;
    f32 f_018;
    u8 pad_01C[0x4];
    f32 f_020;
    u8 pad_024[0x4];
    s32 f_028;
    u8 pad_02C[0x14];
    s32 f_040;
} S_auto_fn_800FB140_text_0;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern void fn_8016F89C();
extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C48;
extern const f64 lbl_80389BE8;

s32 fn_800FB140(S_auto_fn_800FB140_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_auto_fn_800FB140_text_0 *temp_r25;
    S_auto_fn_800FB140_text_0 *var_r3_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 var_f31;
    s32 var_r28;
    s32 var_r29;
    s32 var_r3;

    var_r3_2 = arg0;
    var_r3_2->f_040 |= 0x20000;
    temp_r25 = var_r3_2;
    var_f31 = lbl_80389BE4;
    temp_f0 = var_r3_2->f_020;
    var_r29 = arg2;
    var_r28 = arg1;
    if (arg1 == -1) {
        temp_f25 = temp_r25->f_000;
        temp_f27 = farg0 * temp_f0;
        temp_f26 = temp_r25->f_004;
        temp_f28 = lbl_80389C48;
        temp_r25->f_028 = arg3;
loop_3:
        if (var_r29 > 0) {
            temp_r25->f_010 = (temp_f28 * temp_r25->f_018) + farg1;
            temp_r25->f_014 = farg2;
            fn_8016F89C(temp_r25);
            temp_r25->f_000 = -((var_f31 * fn_8015EFD0(arg3)) - temp_f25);
            temp_ret = fn_8015F068((u32) arg3);
            var_r3_2 = (*( S_auto_fn_800FB140_text_0 * *)(void *)&(temp_ret));
            temp_f0_2 = (var_f31 * temp_ret) + temp_f26;
            var_r29 -= 1;
            var_f31 -= temp_f27;
            temp_r25->f_004 = temp_f0_2;
            goto loop_3;
        }
        return (s32) var_r3_2;
    }
    var_r3 = 0x66660000;
    temp_f26_2 = temp_r25->f_000;
    temp_f25_2 = temp_r25->f_004;
loop_13:
    if (var_r29 > 0) {
        temp_r25->f_010 = farg1 + ((f32) (var_r28 % 10) * temp_r25->f_018);
        temp_r25->f_014 = farg2;
        temp_r25->f_028 = arg3;
        if ((var_r29 < arg2) && (temp_r25->f_010 == farg1)) {
            if (((var_r28 / 100) != 0) || ((s32) (var_r28 % 100) >= 0xA)) {
                fn_8016F89C(temp_r25);
            }
        } else {
            fn_8016F89C(temp_r25);
        }
        var_f31 -= farg0 * temp_f0;
        var_r28 = (s32) (var_r28 / 10);
        temp_r25->f_000 = (var_f31 * fn_8015EFD0(arg3)) + temp_f26_2;
        /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_8015F068((u32) arg3);
        var_r3 = (*( s32 *)(void *)&(temp_ret_2));
        var_r29 -= 1;
        temp_r25->f_004 = (var_f31 * temp_ret_2) + temp_f25_2;
        goto loop_13;
    }
    return var_r3;
}
