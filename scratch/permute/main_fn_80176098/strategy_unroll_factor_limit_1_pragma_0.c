#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
M2C_UNK fn_80189ADC(s32 *);                         /* extern */
extern M2C_UNK lbl_80386A38;
extern const f32 lbl_8038ADE4;

u32 fn_80176098(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u16 s0;
    s32 sp8;
    s32 temp_r31;
    s8 var_r0;
    s8 var_r4;
    s8 var_r6;
    s8 var_r5;

    var_r0 = (s8) (lbl_8038ADE4 * farg0);
    var_r4 = (s8) (lbl_8038ADE4 * farg1);
    var_r5 = (s8) (lbl_8038ADE4 * farg2);
    var_r6 = (s8) (lbl_8038ADE4 * farg3);
    if (var_r0 > 0xFF) {
        var_r0 = -1;
    }
    if (var_r4 > 0xFF) {
        var_r4 = -1;
    }
    if (var_r5 > 0xFF) {
        var_r5 = -1;
    }
    if (var_r6 > 0xFF) {
        var_r6 = -1;
    }
    if (var_r0 < 0) {
        var_r0 = 0;
    }
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    if (var_r5 < 0) {
        var_r5 = 0;
    }
    if (var_r6 < 0) {
        var_r6 = 0;
    }
    M2C_FIELD(&lbl_80386A38, s8 *, 0) = var_r0;
    M2C_FIELD(&lbl_80386A38, s8 *, 1) = var_r4;
    M2C_FIELD(&lbl_80386A38, s8 *, 2) = var_r5;
    M2C_FIELD(&lbl_80386A38, s8 *, 3) = var_r6;
    temp_r31 = fn_8017528C();
    sp8 = (s32) M2C_FIELD(&lbl_80386A38, s8 *, 0);
    fn_80189ADC(&sp8);
    fn_801818A4();
    return fn_80175404((u32) temp_r31, fn_8017528C(), 0U);
}
