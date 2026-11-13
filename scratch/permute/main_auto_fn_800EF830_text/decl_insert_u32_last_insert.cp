#include "types.h"

typedef struct S_auto_fn_800EF830_text_0 {
    u8 pad_000[0x180];
    f32 f_180;
    f32 f_184;
    u8 pad_188[0x54];
    s32 f_1DC;
    f32 f_1E0;
    u32 b0;
} S_auto_fn_800EF830_text_0;
extern s32 fn_801F9500(void);
extern const f32 lbl_80389920;
extern const f32 lbl_80389924;
extern const f32 lbl_80389928;
extern const f64 lbl_80389908;

extern "C" s32 fn_800EF830(S_auto_fn_800EF830_text_0 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_auto_fn_800EF830_text_0 *var_r30;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f28;
    s32 temp_r3;
    s32 var_r29;

    var_r30 = arg0;
    arg0->f_1DC = arg1;
    var_r29 = 0;
    arg0->f_1E0 = farg0;
    temp_f31 = lbl_80389928;
    temp_f30 = lbl_80389920;
    temp_f28 = lbl_80389924 * farg1;
    do {
        var_r30->f_180 = (f32) fn_801F9500() / temp_f30;
        temp_r3 = fn_801F9500();
        var_r29 += 1;
        var_r30->f_184 = temp_f28 + ((temp_f31 * (f32) temp_r3) / temp_f30);
        var_r30 += 0xC;
    } while (var_r29 < 8);
    return temp_r3;
}
