#include "types.h"

M2C_UNK fn_800D31D8(s32, M2C_UNK, f32);             /* extern */
extern const f32 lbl_8038777C;

void fn_80048954(s32 arg0) {
    s32 var_r31;
    s32 var_r30;

    var_r31 = arg0;
    var_r30 = 0;
    do {
        fn_800D31D8(var_r31 + 0x348, 1, lbl_8038777C);
        var_r30 += 1;
        var_r31 += 8;
    } while (var_r30 < 2);
}
