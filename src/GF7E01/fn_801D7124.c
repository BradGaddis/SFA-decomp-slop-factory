#include "types.h"

u32 MWInitializeMutex(u32);                               /* extern */

u32 fn_801D7124(u32 arg0) {
    u32 var_r3;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000132U);
    }
    if (fn_801D946C(arg0, 0x2FU) == 1) {
        var_r3 = MWInitializeMutex(arg0);
    } else {
        var_r3 = 0;
        M2C_FIELD(arg0, s32 *, 0x4C) = 4;
    }
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    return var_r3;
}
