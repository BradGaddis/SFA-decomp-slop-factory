#include "types.h"

extern u32 fn_801EFB1C(f32 arg0);
extern u32 fn_801774DC(void);
extern s32 lbl_80386A50;
extern s32 lbl_80386A54;
extern u32 lbl_80386A58;
extern u32 lbl_80386A5C;

u32 fn_8017745C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    lbl_80386A5C = fn_801EFB1C(farg0);
    lbl_80386A58 = fn_801EFB1C(farg1);
    lbl_80386A54 = lbl_80386A5C + fn_801EFB1C(farg2);
    lbl_80386A50 = lbl_80386A58 + fn_801EFB1C(farg3);
    return fn_801774DC();
}
