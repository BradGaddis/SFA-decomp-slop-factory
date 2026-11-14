#include "types.h"

typedef struct S_fn_12_16A24_0 {
    u8 pad_000[0x6];
    u16 f_006;
    u8 pad_008[0x88];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0x4C];
    f32 f_0E8;
    u8 pad_0EC[0x12];
    u8 f_0FE;
    u8 pad_0FF[0x51];
    s32 f_150;
    u8 pad_154[0x58];
    f32 f_1AC;
    u8 pad_1B0[0x7C];
    f32 f_22C;
    f32 f_230;
    u8 pad_234[0xC];
    f32 f_240;
    f32 f_244;
    f32 f_248;
    u8 pad_24C[0x58];
    s32 f_2A4;
    u8 pad_2A8[0xC];
    s32 f_2B4;
} S_fn_12_16A24_0;
extern f32 fn_8003C180();
extern f32 fn_80070990();
extern void fn_80019808();
extern void fn_800198B8();
extern void fn_80019A1C();
extern void fn_80019B90();
extern void fn_80019BE0();
extern void fn_80019C50();
extern void fn_800930D8();
extern void fn_800FB880();
extern void fn_80124254();
extern void fn_8012427C();
extern void fn_8015D1C4();
extern void fn_8015D840();
extern void fn_8015D8DC();
extern void fn_801621B0();
extern const f32 lbl_12_rodata_A0C;
extern const f32 lbl_12_rodata_A14;
extern u8 lbl_12_rodata_A38[];
extern u8 lbl_80385B08[];

void fn_12_16A24(S_fn_12_16A24_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 var_f31;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r4;

    if ((s32) arg0->f_0FE == 1) {
        /* add `extern f32 fn_80070990(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f31 = fn_80070990((void *)0x604, (u32) &arg0->pad_008[0x38], lbl_12_rodata_A14);
        temp_f0 = arg0->f_1AC;
        if (temp_f0 < var_f31) {
            var_f31 = temp_f0;
        }
        if (lbl_12_rodata_A0C == var_f31) {
            arg0->f_006 &= 0xFFFFFFFD;
            return;
        }
        arg0->f_006 |= 2;
        fn_80019BE0();
        fn_80019A1C(0U);
        if (lbl_12_rodata_A0C == arg0->f_0E8) {
            fn_80019C50(&arg0->pad_24C[0x14]);
            fn_80019808(NULL, (f32 *) &arg0->pad_24C[0x3C], (f32 *) &arg0->pad_24C[0x24]);
        } else {
            fn_8012427C(&arg0->f_0E8, &arg0->pad_008[0x68]);
        }
        fn_800930D8(0x5D6, (u8 *) arg0->f_150, (s32) &arg0->pad_008[0x38]);
        temp_r3 = arg0->f_2A4;
        if (((u32) temp_r3 == 5U) || ((u32) (temp_r3 - 6) <= 2U) || ((u32) temp_r3 == 9U)) {
            if (((u32) temp_r3 == 8U) || ((u32) temp_r3 == 9U)) {
                var_f3 = lbl_12_rodata_A0C;
                arg0->f_22C = -((*lbl_12_rodata_A38 * *lbl_80385B08) - arg0->f_22C);
                temp_f0_2 = arg0->f_22C;
                if (temp_f0_2 <= var_f3) {

                } else {
                    var_f3 = temp_f0_2;
                }
                arg0->f_22C = var_f3;
            } else if (((u32) temp_r3 == 5U) && ((s32) arg0->f_2B4 >= 0x50)) {
                var_f3_2 = lbl_12_rodata_A14;
                arg0->f_22C += *lbl_12_rodata_A38 * *lbl_80385B08;
                temp_f0_3 = arg0->f_22C;
                if (temp_f0_3 >= var_f3_2) {

                } else {
                    var_f3_2 = temp_f0_3;
                }
                arg0->f_22C = var_f3_2;
            } else {
                var_f3_3 = lbl_12_rodata_A14;
                arg0->f_22C += *lbl_12_rodata_A38 * *lbl_80385B08;
                temp_f0_4 = arg0->f_22C;
                if (temp_f0_4 >= var_f3_3) {

                } else {
                    var_f3_3 = temp_f0_4;
                }
                arg0->f_22C = var_f3_3;
            }
            arg0->f_230 = fn_8003C180(3U, lbl_12_rodata_A0C, lbl_12_rodata_A14, arg0->f_22C);
            fn_8015D1C4();
            fn_8015D840(arg0->f_240, arg0->f_244, arg0->f_248);
            temp_f1 = arg0->f_230;
            fn_8015D8DC(temp_f1, temp_f1, temp_f1);
            temp_r4 = arg0->f_090;
            sp8 = temp_r4;
            spC = arg0->f_094;
            sp10 = arg0->f_098;
            fn_800FB880((s32) &sp8, temp_r4);
            temp_r0 = arg0->f_2A4;
            if (((u32) temp_r0 == 3U) || ((u32) temp_r0 == 8U)) {
                fn_8015D974();
            }
            fn_801621B0(0x604U, var_f31);
        }
        fn_80124254();
        fn_800198B8();
        fn_80019B90();
    }
}
