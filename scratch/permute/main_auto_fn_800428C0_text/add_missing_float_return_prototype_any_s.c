#include "types.h"

typedef struct S_auto_fn_800428C0_text_0 {
    f32 f_000;
    s32 f_004;
    f32 f_008;
    u8 pad_00C[0x4];
    u8 * f_010;
    u8 pad_014[0x2C];
    f32 f_040;
    f32 f_044;
    f32 f_048;
    u8 pad_04C[0x4];
    s32 f_050;
    s32 f_054;
    s32 f_058;
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0x10];
    s32 f_074;
    u8 * f_078;
    u8 pad_07C[0x4];
    u8 * f_080;
    u8 * f_084;
    u8 * f_088;
    u8 pad_08C[0x9C];
    f32 f_128;
    f32 f_12C;
    u8 pad_130[0x188];
    f32 f_2B8;
    f32 f_2BC;
    f32 f_2C0;
    u8 pad_2C4[0x48];
    f32 f_30C;
    u8 pad_310[0x4];
    f32 f_314;
} S_auto_fn_800428C0_text_0;
extern void * fn_8003E900();
extern void * fn_80040EE0();
extern void fn_8003C754();
extern void fn_80040028();
extern void fn_8004059C();
extern void fn_80040898();
extern void fn_80040BC0();
extern void fn_80040D80();
extern const f32 lbl_80387620;
extern const f64 lbl_80387630;
extern const f64 lbl_80387638;
extern f32 lbl_80385AA8;

void fn_800428C0(S_auto_fn_800428C0_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(f32 *)(sp_frame + 0x4))
#define arg_sp1C (*(f32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(s32 *)(sp_frame + 0x24))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))

    f32 temp_f2;
    f32 temp_f3;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r0;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r3;

    if (fn_80040EE0(arg0) != NULL) {
        if ((u32) arg0->f_074 != 0U) {
            temp_r30 = arg0->f_080;
            /* add `extern f32 fn_8003E900(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_8003E900((s32) arg0->f_078, 2U);
            temp_r4 = arg0->f_084;
            temp_f3 = M2C_FIELD(temp_r3, f32 *, 0x314) - M2C_FIELD(temp_r4, f32 *, 8);
            temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x30C) - M2C_FIELD(temp_r4, f32 *, 0);
            var_f4 = (temp_f2 * temp_f2) + (temp_f3 * temp_f3);
            if (var_f4 > lbl_80387620) {
                temp_f1 = __frsqrte(var_f4);
                temp_f1_2 = lbl_80387630 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - lbl_80387638);
                temp_f1_3 = lbl_80387630 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - lbl_80387638);
                var_f4 = (f32) ((f64) var_f4 * (lbl_80387630 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - lbl_80387638)));
            } else if (var_f4 < lbl_80387620) {
                var_f4 = lbl_80385AA8;
            } else {
                arg_sp10 = var_f4;
                temp_r3_2 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
                if (temp_r3_2 != 0x7F800000) {
                    if (temp_r3_2 < 0x7F800000) {
                        if (temp_r3_2 != 0) {
                            goto block_16;
                        }
                        if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                            var_r0 = 5;
                        } else {
                            var_r0 = 3;
                        }
                    } else {
block_16:
                        var_r0 = 4;
                    }
                } else if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                if (var_r0 == 1) {
                    var_f4 = lbl_80385AA8;
                }
            }
            arg_sp24 = 0;
            temp_r3_3 = M2C_FIELD(arg0->f_088, s32 *, 4) + 0x8000;
            arg_sp20 = temp_r3_3;
            arg_sp28 = var_f4;
            if (M2C_FIELD(temp_r30, f32 *, 0x2B0) >= lbl_80387620) {
                arg_sp20 = temp_r3_3 - 0x500;
            } else {
                arg_sp20 = temp_r3_3 + 0x500;
            }
            fn_8003C754(&arg_sp14, &arg_sp20);
            arg0->f_2B8 = M2C_FIELD(arg0->f_084, f32 *, 0) + arg_sp14;
            arg0->f_2BC = M2C_FIELD(arg0->f_010, f32 *, 0x44);
            arg0->f_2C0 = M2C_FIELD(arg0->f_084, f32 *, 8) + arg_sp1C;
            arg0->f_074 = 0;
        }
        fn_80040BC0(&arg0->pad_08C[0x84], 0U);
        fn_8004059C((s32) &arg0->pad_130[0x4C], 0);
        fn_80040898((s32) &arg_sp40, (s32) &arg0->f_2B8, (s32) arg0->f_084, (s32) &arg0->pad_130[0x4C]);
        arg0->f_2BC = arg_sp44;
        fn_80040D80((u32) &arg_sp30, &arg0->f_2B8, arg0->f_084);
        arg0->f_040 = arg0->f_2B8;
        arg0->f_044 = arg0->f_2BC;
        arg0->f_048 = arg0->f_2C0;
        arg0->f_050 = arg_sp30;
        arg0->f_054 = arg_sp34;
        arg0->f_058 = 0;
        arg0->f_05C = arg0->f_128;
        arg0->f_060 = arg0->f_12C;
        fn_80040028((s32) arg0, 0, arg_sp34);
    }
}
