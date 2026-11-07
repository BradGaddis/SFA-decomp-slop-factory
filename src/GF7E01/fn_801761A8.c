#include "types.h"

extern s32 fn_8017528C(void);
extern s32 fn_80175404(s32, s32, s32);
extern s32 fn_801818A4(s32);
extern s32 fn_801EFB1C(f32, f32);
extern u32 fn_80189B54(u32);
extern const f32 lbl_8038ADE0;
extern const f32 lbl_8038ADE8;
extern f32 lbl_80386A34;
extern s32 lbl_80386A30;

void fn_801761A8(s32 arg0, f32 farg0, f32 farg1) {
    f32 temp_f2;
    s32 temp_r31;

    temp_f2 = lbl_8038ADE0 * farg0;
    lbl_80386A34 = temp_f2;
    lbl_80386A30 = fn_801EFB1C(lbl_8038ADE8 * farg0, temp_f2);
    temp_r31 = fn_8017528C();
    fn_801818A4(fn_80189B54((u32) lbl_80386A30));
    {
        s32 t2 = fn_8017528C();
        fn_80175404(temp_r31, t2, 0);
    }
}

