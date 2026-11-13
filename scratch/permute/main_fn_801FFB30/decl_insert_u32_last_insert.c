#include "types.h"

extern s32 fn_801FDCA8(s32);
extern s32 fn_801FE048(s32, s32, f32, f32);
extern s32 fn_801FEF90(s32, f32, f32);
extern const f64 lbl_8038B668;

void fn_801FFB30(f32 farg0, f32 farg1) {
    u32 sp18;
    f64 sp10;
    f64 sp8;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_ret;
    u32 temp_r4;
    u32 b0;

    sp8 = (f64) farg0;
    temp_r3 = M2C_BITWISE(s32, sp8) & 0x7FFFFFFF;
    if (temp_r3 <= 0x3FE921FB) {
        fn_801FEF90(0, farg0, (f32) lbl_8038B668);
        return;
    }
    if (temp_r3 >= 0x7FF00000) {
        return;
    }
    temp_ret = fn_801FDCA8((s32) &sp10);
    temp_r3_2 = temp_ret;
    temp_r4 = (u32) (u64) temp_ret;
    temp_r0 = temp_r3_2 & 3;
    switch (temp_r0) {                              /* irregular */
    case 0:
        fn_801FEF90(1, (f32) sp10, (f32) sp18);
        return;
    case 1:
        fn_801FE048(temp_r3_2, (s32) temp_r4, (f32) sp10, (f32) sp18);
        return;
    case 2:
        fn_801FEF90(1, (f32) sp10, (f32) sp18);
        return;
    default:
        fn_801FE048(temp_r3_2, (s32) temp_r4, (f32) sp10, (f32) sp18);
        return;
    }
}
