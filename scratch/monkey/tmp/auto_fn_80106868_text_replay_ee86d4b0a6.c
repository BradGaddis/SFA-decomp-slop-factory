#include "types.h"

typedef struct S_auto_fn_80106868_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80106868_text_0;
typedef struct S_auto_fn_80106868_text_4 {
    u8 pad_000[0x80];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x138];
    f32 f_1C4;
    f32 f_1C8;
    f32 f_1CC;
    f32 f_1D0;
} S_auto_fn_80106868_text_4;
extern f32 fn_8015ECE4();
extern void fn_800FA944();
extern void fn_8015E8A8();
extern const f32 lbl_80389F60;
extern const f32 lbl_80389F64;
extern const f32 lbl_80389F70;
extern const f32 lbl_80389F80;
extern const f32 lbl_80389F84;

s32 fn_80106868(S_auto_fn_80106868_text_0 *arg0, s32 arg1, s32 arg2, s32 arg3, S_auto_fn_80106868_text_4 *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[48] __attribute__((aligned(16)));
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

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 var_f26;
    f32 var_f29;
    f32 var_f31;

    temp_f0 = arg4->f_1D0;
    var_f31 = temp_f0;
    if (lbl_80389F70 == temp_f0) {
        var_f29 = lbl_80389F70;
        arg_sp20 = arg0->f_000;
        arg_sp24 = arg0->f_004;
        arg_sp28 = arg0->f_008;
    } else {
        arg_sp20 = arg4->f_080;
        arg_sp24 = arg4->f_084;
        arg_sp28 = arg4->f_088;
        var_f29 = arg4->f_1CC;
    }
    var_f26 = lbl_80389F80;
    temp_f30 = lbl_80389F64;
loop_10:
    if (var_f31 < temp_f30) {
        temp_f27 = var_f31;
        var_f31 += var_f26;
        temp_f28 = var_f29;
        fn_800FA944(&arg_sp30, arg0, (void *) arg1, (void *) arg2, (void *) arg3, var_f31);
        fn_8015E8A8(&arg_sp10, &arg_sp30, &arg_sp20);
        var_f29 += fn_8015ECE4(&arg_sp10);
        if (var_f29 >= (arg4->f_1CC + arg4->f_1C4)) {
            if (lbl_80389F84 != var_f26) {
                var_f29 = temp_f28;
                var_f31 = temp_f27;
                var_f26 *= lbl_80389F60;
                goto block_7;
            }
        } else {
block_7:
            temp_f0_2 = arg4->f_1C8;
            if (var_f29 >= temp_f0_2) {
                var_f29 = temp_f0_2;
                var_f31 = lbl_80389F64;
            } else {
                arg_sp20 = arg_sp30;
                arg_sp24 = arg_sp34;
                arg_sp28 = arg_sp38;
                goto loop_10;
            }
        }
    }
    arg4->f_1CC = var_f29;
    return (*( s32 *)(void *)&(var_f31));
}