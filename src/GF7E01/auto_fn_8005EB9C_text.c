#include "types.h"

s32 fn_8005E44C(M2C_UNK);                           /* extern */
extern s32 lbl_80385D7C;

s32 fn_8005EB9C(s32 arg0) {
    s32 var_r3;

    var_r3 = arg0;
    if (var_r3 == 0) {
        goto block_4;
    }
    if (var_r3 < 0) {
        goto block_6;
    }
    if (var_r3 >= 3) {
        goto block_6;
    }
    goto block_5;
block_4:
    return fn_8005E44C(0);
block_5:
    var_r3 = lbl_80385D7C;
block_6:
    return var_r3;
}
