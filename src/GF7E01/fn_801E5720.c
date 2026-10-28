#include "types.h"

u32 fn_801E5720(u32 arg0) {
    s32 *temp_ret;
    u32 var_r31;

    var_r31 = 0;
    if (fn_801A4DEC() == 1) {
        temp_ret = (s32 *) fn_801E420C();
        if (M2C_FIELD(temp_ret, s32 *, 0x10) != 1) {
            var_r31 = fn_801E557C(arg0);
        }
    }
    return var_r31;
}