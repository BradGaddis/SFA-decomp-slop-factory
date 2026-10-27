#include "types.h"

u32 memset(u32, M2C_UNK, M2C_UNK);                  /* extern */

u32 fn_8019D1D4(u32 arg0) {
    u32 temp_r31;
    u32 temp_r3;
    u32 var_r3;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        temp_r3 = M2C_FIELD(temp_r31, u32 *, 8);
        M2C_FIELD(temp_r31, u32 *, 8) = 0U;
        fn_801A4AE4(temp_r3);
        var_r3 = memset(temp_r31, 0, 0xF8);
        M2C_FIELD(temp_r31, s16 *, 0) = 0;
    }
    return var_r3;
}
