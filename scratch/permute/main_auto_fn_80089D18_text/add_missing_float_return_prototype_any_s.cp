#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_auto_fn_80089D18_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x2C];
    f32 f_038;
    f32 f_03C;
    f32 f_040;
    f32 f_044;
    f32 f_048;
    u8 pad_04C[0x4];
    f32 f_050;
    f32 f_054;
    f32 f_058;
    s16 f_05C;
} S_auto_fn_80089D18_text_0;
typedef struct S_auto_fn_80089D18_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80089D18_text_1;
extern "C" f32 fn_8015EFD0(M2C_UNK);
extern "C" f64 fn_8015F068(M2C_UNK);
extern "C" s32 fn_8015F1BC(M2C_UNK, M2C_UNK);
extern "C" const f32 lbl_80388448;
extern "C" const f32 lbl_8038844C;
extern "C" const f32 lbl_80388468;
extern "C" const f32 lbl_8038846C;
extern "C" const f32 lbl_80388470;
extern "C" const f64 lbl_80388458;
extern "C" f32 lbl_80385AF8;
extern "C" s32 lbl_80385EC0;

extern "C" s32 fn_80089D18(S_auto_fn_80089D18_text_0 *arg0, S_auto_fn_80089D18_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    f32 var_f3;
    f64 temp_ret;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r3;

    if (((u32) lbl_80385EC0 != 0U) && ((s8) M2C_FIELD(lbl_80385EC0, u8 *, 0x180) != 0)) {
        if ((s16) M2C_FIELD(lbl_80385EC0, s16 *, 0x5E) != 1) {
            var_f31 = M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            var_f30 = M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            var_f29 = M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
        } else {
            temp_r3 = fn_8015F1BC((s32) arg0, (s32) arg1);
            /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f27 = fn_8015EFD0(temp_r3);
            temp_f1 = fn_8015F068((u32) temp_r3);
            temp_f0 = M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
            temp_f3 = M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            var_f30 = M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            var_f31 = (temp_f27 * temp_f3) + (temp_f1 * temp_f0);
            var_f29 = (-temp_f1 * temp_f3) + (temp_f27 * temp_f0);
        }
        temp_f2 = arg1->f_004;
        temp_f3_2 = temp_f2 - M2C_FIELD(lbl_80385EC0, f32 *, 0x50);
        var_f28 = M2C_FIELD(lbl_80385EC0, f32 *, 0x48);
        temp_f27_2 = M2C_FIELD(lbl_80385EC0, f32 *, 0x44);
        if (temp_f3_2 > lbl_80388448) {
            temp_f1_2 = M2C_FIELD(lbl_80385EC0, f32 *, 0x58);
            var_f3 = temp_f3_2 * M2C_FIELD(lbl_80385EC0, f32 *, 0x54);
            if (var_f3 > (var_f28 * temp_f1_2)) {
                var_f3 = temp_f1_2;
            }
            var_f28 *= lbl_8038844C + var_f3;
        }
        temp_r31 = (s32) -((lbl_80388468 * lbl_80385AF8 * ((arg1->f_008 * var_f29) + ((arg1->f_000 * var_f31) + (temp_f2 * var_f30)))) - (f32) M2C_FIELD(lbl_80385EC0, s16 *, 0x5C));
        temp_r30 = (s32) ((lbl_8038846C * (temp_f27_2 * fn_8015F068(temp_r31 * 8))) + (f32) temp_r31);
        temp_f26 = lbl_80388470 * (temp_f27_2 * var_f28);
        temp_f27_3 = ((temp_f27_2 * fn_8015F068((u32) temp_r30)) + lbl_8038844C) * var_f28;
        arg0->f_000 = (var_f31 * temp_f27_3) + (temp_f26 * fn_8015EFD0(temp_r30 * 8));
        arg0->f_004 = (var_f30 * temp_f27_3) + (temp_f26 * fn_8015F068(temp_r31 * 4));
        temp_ret = fn_8015F068(temp_r30 * 0x10);
        arg0->f_008 = (var_f29 * temp_f27_3) + (temp_f26 * temp_ret);
        return (*( s32 *)(void *)&(temp_ret));
    }
    arg0->f_000 = lbl_80388448;
    arg0->f_004 = lbl_80388448;
    arg0->f_008 = lbl_80388448;
    return (s32) arg0;
}
