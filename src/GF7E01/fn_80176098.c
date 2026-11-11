#include "types.h"

M2C_UNK fn_801818A4();
M2C_UNK fn_80189ADC(s32 *);
extern u32 lbl_80386A38;
extern const f32 lbl_8038ADE4;

u32 fn_80176098(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 sp8;
    s32 temp_r31;
    u32 t;

    v0 = (s32) (lbl_8038ADE4 * farg0);
    v1 = (s32) (lbl_8038ADE4 * farg1);
    v2 = (s32) (lbl_8038ADE4 * farg2);
    v3 = (s32) (lbl_8038ADE4 * farg3);
    if (v0 > 0xFF) {
        v0 = 0xFF;
    }
    if (v1 > 0xFF) {
        v1 = 0xFF;
    }
    if (v2 > 0xFF) {
        v2 = 0xFF;
    }
    if (v3 > 0xFF) {
        v3 = 0xFF;
    }
    if (v0 < 0) {
        v0 = 0;
    }
    if (v1 < 0) {
        v1 = 0;
    }
    if (v2 < 0) {
        v2 = 0;
    }
    if (v3 < 0) {
        v3 = 0;
    }
    ((u8 *) &lbl_80386A38)[0] = (u8) v0;
    ((u8 *) &lbl_80386A38)[1] = (u8) v1;
    ((u8 *) &lbl_80386A38)[2] = (u8) v2;
    ((u8 *) &lbl_80386A38)[3] = (u8) v3;
    temp_r31 = fn_8017528C();
    sp8 = lbl_80386A38;
    fn_80189ADC(&sp8);
    fn_801818A4();
    t = fn_8017528C();
    return fn_80175404((u32) temp_r31, t, 0U);
}
