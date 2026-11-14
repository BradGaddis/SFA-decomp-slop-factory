#include "types.h"
u32 fn_8015D1C4();
u32 fn_8015D2A4();
u32 fn_8015D484();
u32 fn_8015D840();
u32 fn_8015EAE8();
s32 fn_8015F430();
extern f32 lbl_8038A580;
extern f32 lbl_8038A584;
extern f32 lbl_8038A588;
extern f32 lbl_8038A58C;
extern f32 lbl_8038A590;

void fn_80115770(u8 *arg0, u8 *arg1, f32 farg0)
{
    f32 var_f1;
    f32 var_f2;
    s32 temp_r30_2;
    s32 __attribute__((aligned(16))) temp_r30;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (farg0 == lbl_8038A580) {
        (*(f32 *)((u8 *)(arg0) + 0x0)) = (f32) (*(f32 *)((u8 *)(arg1) + 0x0));
        (*(f32 *)((u8 *)(arg0) + 0x4)) = (f32) (*(f32 *)((u8 *)(arg1) + 0x4));
        (*(f64 *)((u8 *)(arg0) + 0x8)) = (f32) (*(f64 *)((u8 *)(arg1) + 0x8));
        return;
    }
    var_f2 = (f32) (fn_8015F430() >> 0xC);
    if (var_f2 > lbl_8038A588) {
        var_f2 -= lbl_8038A584;
    }
    temp_r30 = (s32) (lbl_8038A58C * (var_f2 / lbl_8038A590));
    var_f1 = (f32) (fn_8015F430(lbl_8038A58C) >> 0xC);
    if (var_f1 > lbl_8038A588) {
        var_f1 -= lbl_8038A584;
    }
    temp_r30_2 = (s32) ((f32) (s32) (lbl_8038A58C * (var_f1 / lbl_8038A590)) * farg0);
    fn_8015D1C4(lbl_8038A58C);
    fn_8015D840((*(f32 *)((u8 *)(arg1) + 0x0)), (*(f32 *)((u8 *)(arg1) + 0x4)), (*(f64 *)((u8 *)(arg1) + 0x8)));
    fn_8015D484((s32) ((f32) temp_r30 * farg0));
    fn_8015D2A4(temp_r30_2);
    fn_8015EAE8(arg0, arg1);
}
