#include "types.h"

extern void *lbl_80385190;
extern u32 lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DE0;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387E08;
extern f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern f32 lbl_80387EE4;
extern const f32 lbl_80387F2C;
extern const f32 lbl_80387F70;
extern const f32 lbl_80387F74;
extern f32 lbl_80387F78;
extern f32 lbl_80387F7C;
extern const f32 lbl_80387F80;
extern const f32 lbl_80387F84;

u32 fn_8006EB8C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x90))
#define arg_sp10 (*(f32 *)(sp_frame - 0x80))
#define arg_sp14 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x78))
#define arg_sp20 (*(f32 *)(sp_frame - 0x70))
#define arg_sp24 (*(f32 *)(sp_frame - 0x6C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x68))
#define arg_sp2C (*(f32 *)(sp_frame - 0x64))
#define arg_sp30 (*(M2C_UNK *)(sp_frame - 0x60))
#define arg_sp60 (*(f32 *)(sp_frame - 0x30))
#define arg_sp64 (*(f32 *)(sp_frame - 0x2C))
#define arg_sp68 (*(f32 *)(sp_frame - 0x28))

    f32 temp_f1;
    f32 __attribute__((aligned(16))) temp_f1_2;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f28;
    f32 temp_f31;
    f32 var_f25;
    f32 var_f25_2;
    f32 var_f26;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_r28;
    s32 var_r29;
    u32 temp_ret;
    u32 var_r3;

    var_r3 = arg0;
    var_f25 = farg0;
    if ((u32) lbl_80385DD0 != 0U) {
        if (fn_8001CDA4() != 0) {
            var_f25 *= lbl_80387F70 * __fres(lbl_80385DE0);
        }
        fn_80015A30(&arg_sp30);
        var_r3 = fn_80160E14(0xA20U, -1U, (u32) &arg_sp20);
        if (var_r3 != 0) {
            fn_8016106C(0xA20, 3);
            var_f26 = lbl_80385DD4 * var_f25;
            if ((var_f25 > lbl_80387DE8) != 0) {
                var_f26 += lbl_80385DD8;
            }
            temp_f28 = lbl_80387F7C;
            temp_f29 = lbl_80387F2C;
            temp_f31 = lbl_80387F80;
            temp_r25 = (s32) ((lbl_80387F74 * var_f26) + lbl_80387E08);
            temp_r30 = -temp_r25;
            var_r3 = (u32) (s32) ((lbl_80387F74 * (M2C_FIELD(lbl_80385190, f32 *, 8) - temp_f28)) + lbl_80387F78);
            var_r29 = temp_r30;
            temp_r27 = (s32) ((lbl_80387F74 * (M2C_FIELD(lbl_80385190, f32 *, 0) - temp_f28)) + lbl_80387F78) + 0xFFF0BDC1;
            temp_r26 = var_r3 + 0xFFF0BDC1;
loop_25:
            if (var_r29 <= temp_r25) {
                var_r28 = temp_r30;
                temp_f27 = (temp_f29 * (f32) (temp_r26 + var_r29)) + temp_f28;
loop_23:
                if (var_r28 <= temp_r25) {
                    arg_sp68 = temp_f27;
                    temp_f1 = (temp_f29 * (f32) (temp_r27 + var_r28)) + temp_f28;
                    arg_sp60 = temp_f1;
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (temp_f1 != temp_f31) {
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (temp_f1 != lbl_80387F84) {
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (temp_f27 != temp_f31) {
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if (temp_f27 == lbl_80387F84) {
                                    goto block_12;
                                }
                            } else {
                                goto block_12;
                            }
                        } else {
                            goto block_12;
                        }
                    } else {
block_12:
                        arg_sp10 = arg_sp60 + arg_sp20;
                        arg_sp14 = arg_sp64 + arg_sp24;
                        arg_sp18 = arg_sp68 + arg_sp28;
                        /* add `extern f32 fn_80068C7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_ret = fn_80068C7C((u32) &arg_sp10, 0U, arg_sp2C, var_f26);
                        temp_f1_2 = (*( f32 *)(void *)&(temp_ret));
                        var_r3 = temp_ret;
                        *((s32 *) &var_f25_2) = lbl_80387DEC;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (temp_f1_2 == var_f25_2) {
                            if (temp_f1_2 < var_f25_2) {

                            } else {
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if (temp_f1_2 == lbl_80387DE8) {

                                } else {
                                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                    if (temp_f1_2 == lbl_80387E14) {
                                        var_f25_2 = lbl_80387E18 * (lbl_80387DE8 - temp_f1_2);
                                    } else {
                                        var_f25_2 = lbl_80387DE8;
                                    }
                                }
                            }
                            if (var_f25_2 > lbl_80387EE4) {
                                fn_8015D214((s32) &arg_sp30);
                                var_r3 = fn_801621B0(0xA20, M2C_ERROR(/* Read from unset register $r4 */));
                            }
                        }
                    }
                    var_r28 += 1;
                    goto loop_23;
                }
                var_r29 += 1;
                goto loop_25;
            }
        }
    }
}
