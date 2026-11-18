#include "types.h"

typedef struct S_auto_fn_80115770_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 _pad8[0x8];
} S_auto_fn_80115770_text_0;
typedef struct S_auto_fn_80115770_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80115770_text_1;
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern s32 fn_8015F430();
extern void fn_8015D1C4();
extern void fn_8015D840(...);
extern void fn_8015EAE8();
extern const f32 lbl_8038A580;
extern const f32 lbl_8038A584;
extern const f32 lbl_8038A588;
extern const f32 lbl_8038A58C;
extern const f32 lbl_8038A590;
extern const f64 lbl_8038A598;

void fn_80115770(S_auto_fn_80115770_text_0 * __restrict arg0, S_auto_fn_80115770_text_1 * __restrict arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_auto_fn_80115770_text_0 *self = arg0;
    u16 s0;
    f32 var_f1;
    f32 var_f2;
    s32 temp_r30_2;
    s32 temp_r30;

    if (farg0 <= lbl_8038A580) {
        self->f_000 = arg1->f_000;
        self->f_004 = arg1->f_004;
        self->f_008 = arg1->f_008;
        return;
    }
    var_f2 = (f32) (fn_8015F430() >> 0xC);
    if (var_f2 > lbl_8038A588) {
        var_f2 -= lbl_8038A584;
    }
    temp_r30 = (s32) (lbl_8038A58C * (var_f2 / lbl_8038A590));
    var_f1 = (f32) (fn_8015F430() >> 0xC);
    if (var_f1 > lbl_8038A588) {
        var_f1 -= lbl_8038A584;
    }
    temp_r30_2 = (s32) ((f32) (s32) (lbl_8038A58C * (var_f1 / lbl_8038A590)) * farg0);
    fn_8015D1C4();
    fn_8015D840(arg1->f_000, arg1->f_004, arg1->f_008);
    fn_8015D484((s32) ((f32) temp_r30 * farg0));
    fn_8015D2A4(temp_r30_2);
    fn_8015EAE8(self, arg1);
}
