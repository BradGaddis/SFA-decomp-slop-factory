#include "types.h"

M2C_UNK fn_801775E4();                              /* extern */
extern u32 lbl_80385A58;
extern s32 lbl_80386A6C;

s32 fn_801966C4(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8017A6F0(arg0);
    lbl_80385A58 = temp_r3;
    lbl_80386A6C = (s32) M2C_FIELD(fn_8017B568(temp_r3), u16 *, 0x22);
    fn_801775E4();
    return 1;
}
