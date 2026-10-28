#include "types.h"
u32 fn_8017528C();
M2C_UNK fn_801818A4();
extern f32 lbl_80386908, lbl_8038690C, lbl_80386910, lbl_80386914, lbl_80386918, lbl_8038691C;
u32 fn_80177334(u32 arg0) {
    u32 temp_r31;
    u32 t;
    temp_r31 = fn_8017528C();
    fn_801891D4(arg0, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908);
    fn_801818A4();
    t = fn_8017528C();
    return fn_80175404(temp_r31, t, 0U);
}
