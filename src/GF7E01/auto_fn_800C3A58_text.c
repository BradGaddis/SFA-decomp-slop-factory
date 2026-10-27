#include "types.h"

M2C_UNK fn_8018A940(s32);                           /* extern */
s32 fn_8018AF44(s32);                               /* extern */

void fn_800C3A58(u32 arg0) {
    u32 var_r0;

    if (arg0 != 0U) {
        var_r0 = fn_8018AF44(arg0 + 0x48) != 0;
    } else {
        var_r0 = 1;
    }
    if ((var_r0 == 0) && (arg0 != 0U)) {
        fn_8018A940(arg0 + 0x48);
    }
}
