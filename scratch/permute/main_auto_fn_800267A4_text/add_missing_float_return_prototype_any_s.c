#include "types.h"

typedef struct S_auto_fn_800267A4_text_0 {
    s32 f_000;
    u8 pad_004[0x30];
    s32 f_034;
    u8 pad_038[0x58];
    s32 f_090;
    s32 f_094;
    u8 pad_098[0x4];
    f32 f_09C;
    f32 f_0A0;
    f32 f_0A4;
    u8 pad_0A8[0x28];
    f32 f_0D0;
    f32 f_0D4;
    f32 f_0D8;
    u8 pad_0DC[0x5C];
    u16 f_138;
    u8 pad_13A[0x6];
    u32 * f_140;
    s32 f_144;
    f32 f_148;
    f32 f_14C;
    u8 pad_150[0x4];
    s32 f_154;
} S_auto_fn_800267A4_text_0;
extern f32 fn_8015ECE4();
extern s32 fn_80025BE4();
extern s32 fn_8002731C();
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern void fn_80020318();
extern void fn_800319F0();
extern void fn_8003693C();
extern void fn_8003CFD0();
extern void fn_8015D1C4();
extern void fn_8015D25C();
extern void fn_8015D8DC();
extern void fn_8015E874();
extern void fn_8015E8A8();
extern void fn_8015E8DC();
extern void fn_8015E904();
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870E4;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[];

void fn_800267A4(S_auto_fn_800267A4_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    f32 *temp_r3_2;
    f32 *temp_r3_3;
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_ret;
    u32 *var_r3;
    u32 *var_r4;
    u32 *var_r4_2;

    if ((s32) arg0->f_034 >= 2) {
        var_r4 = arg0->f_140;
        if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) arg0->f_144)) {

        } else {
            var_r4 = NULL;
        }
        if (var_r4 != NULL) {
            fn_8003693C((u32) arg0->f_138);
        }
        fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
        return;
    }
    var_r4_2 = NULL;
    if (arg0->f_148 > lbl_803870B8) {
        var_r3 = arg0->f_140;
        if ((var_r3 != NULL) && ((u32) *var_r3 == (u32) arg0->f_144)) {

        } else {
            var_r3 = NULL;
        }
        var_r4_2 = var_r3;
        if (var_r3 != NULL) {
            temp_r3 = fn_80025BE4((u32) var_r3);
            if (temp_r3 != 0) {
                fn_8015E8A8(&arg_sp20, temp_r3 + 0x40, &arg0->pad_0A8[0x18]);
                if (fn_8015ECE4(&arg_sp20) >= lbl_803870C8) {
                    fn_8015E904(&arg_sp20, &arg_sp20);
                    fn_8015E8A8(&arg_sp10, &arg_sp20, &arg0->f_0D0);
                    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_f1 = fn_8015ECE4(&arg_sp10);
                    if (temp_f1 < lbl_803870E4) {
                        arg0->f_0D0 = arg_sp20;
                        arg0->f_0D4 = arg_sp24;
                        arg0->f_0D8 = arg_sp28;
                    } else {
                        fn_8015E8DC(&arg_sp10, &arg_sp10, (arg0->f_14C * lbl_80385B08) / temp_f1);
                        temp_r3_2 = &(*arg0).f_0D0;
                        fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp10);
                        temp_r3_3 = &arg0->f_0D0;
                        fn_8015E904(temp_r3_3, temp_r3_3);
                    }
                }
            }
            arg0->f_148 -= lbl_80385B08;
        } else {
            goto block_20;
        }
    } else {
block_20:
        arg0->f_148 = lbl_803870B8;
        if (var_r4_2 != NULL) {
            fn_8003693C((s32) arg0->f_138);
        }
        arg0->f_140 = NULL;
    }
    temp_ret = fn_8002731C((s32) &arg0->pad_0A8[0x18], 0);
    arg0->f_154 = temp_ret;
    if ((s32) arg0->f_154 > 0) {
        arg0->f_034 = 2;
    }
    fn_800319F0((u32) &arg0->f_090, (u32) &arg0->f_094, (u32) &arg0->f_0D0, (*( f32 *)(void *)&(temp_ret)));
    fn_8015D1C4();
    fn_80020318(&arg0->pad_0A8[0x18]);
    fn_8015D484(arg0->f_094);
    fn_8015D2A4(arg0->f_090);
    fn_8015D8DC(arg0->f_09C, arg0->f_0A0, arg0->f_0A4);
    fn_8015D25C(&arg0->pad_038[8]);
}
