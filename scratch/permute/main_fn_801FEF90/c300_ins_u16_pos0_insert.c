#include "types.h"

extern const f64 lbl_8038B578;
extern f64 lbl_8038B580;
extern const f64 lbl_8038B588;
extern f64 lbl_8038B590;
extern const f64 lbl_8038B598;
extern f64 lbl_8038B5A0;
extern const f64 lbl_8038B5A8;

u32 fn_801FEF90(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u16 s0;
    f64 sp8;
    f64 temp_f1;
    f64 temp_f5;
    f64 temp_f7;

    sp8 = (f64) farg0;
    if (((s32) (M2C_BITWISE(s32, sp8) & 0x7FFFFFFF) < 0x3E400000) && ((s32) farg0 == 0)) {
        return M2C_BITWISE(u32, farg0);
    }
    temp_f7 = sp8 * sp8;
    temp_f5 = temp_f7 * sp8;
    temp_f1 = (temp_f7 * ((temp_f7 * ((temp_f7 * ((lbl_8038B598 * temp_f7) + lbl_8038B590)) + lbl_8038B588)) + lbl_8038B580)) + lbl_8038B578;
    if ((s32) !arg0) {
        return M2C_BITWISE(u32, ((temp_f5 * ((temp_f7 * temp_f1) + lbl_8038B5A0)) + sp8));
    }
    return M2C_BITWISE(u32, (sp8 - -((lbl_8038B5A0 * temp_f5) - ((temp_f7 * ((lbl_8038B5A8 * (f64) farg1) - (temp_f5 * temp_f1))) - (f64) farg1))));
}
