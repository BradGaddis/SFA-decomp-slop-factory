#include "types.h"

u32 fn_801DF278(u32);                               /* extern */
u32 fn_801DF2A4(s32, s32);                          /* extern */

u32 fn_801CE62C(u32 arg0) {
    u32 var_r3;

    var_r3 = fn_801DF2A4(arg0 + 0x94, M2C_FIELD(arg0, s32 *, 0x90));
    if (var_r3 != 0) {
        fn_801CE018(var_r3, arg0);
        return fn_801DF278(var_r3);
    }
    return var_r3;
}
