#include "types.h"

extern const f32 lbl_8038A580;
extern f32 lbl_8038A584;
extern const f32 lbl_8038A588;
extern f32 lbl_8038A58C;
extern const f32 lbl_8038A590;

void fn_80115770(u32 arg0, u32 arg1, f32 farg0) {
    f32 var_f1;
    f32 var_f2;
    s32 temp_r30;
    s32 temp_r30_2;
    u32 temp_ret;

    if (!(farg0 <= lbl_8038A580)) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    return;
block_2:
    var_f2 = (f32) (fn_8015F430() >> 0xC);
    if (!(var_f2 > lbl_8038A588)) {
        goto block_4;
    }
    var_f2 -= lbl_8038A584;
block_4:
    temp_r30 = (s32) (lbl_8038A58C * (var_f2 / lbl_8038A590));
    var_f1 = (f32) (fn_8015F430() >> 0xC);
    if (!(var_f1 > lbl_8038A588)) {
        goto block_6;
    }
    var_f1 -= lbl_8038A584;
block_6:
    temp_r30_2 = (s32) ((f32) (s32) (lbl_8038A58C * (var_f1 / lbl_8038A590)) * farg0);
    fn_8015D1C4();
    fn_8015D840();
    /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015D484((u32) (s32) ((f32) temp_r30 * farg0));
    fn_8015D2A4((u32) temp_r30_2, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)));
    fn_8015EAE8((void *) arg0, (void *) arg1);
    return;
}
