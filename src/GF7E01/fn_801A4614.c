#include "types.h"

M2C_UNK fn_801981D8(u32, M2C_UNK);                  /* extern */
u32 fn_801A18D8(u32, s32);                          /* extern */

u32 fn_801A4614(u32 arg0) {
    u32 temp_r31;
    u32 temp_r3;
    u32 var_r3;

    temp_r31 = M2C_FIELD(arg0, u32 *, 8);
    var_r3 = M2C_FIELD(arg0, u32 *, 4);
    if (temp_r31 != 0) {
        if (var_r3 == 0) {
            return var_r3;
        }
        temp_r3 = fn_80198074(var_r3);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x6C) == 0) {
            fn_801981D8(M2C_FIELD(arg0, u32 *, 4), -1);
            return fn_801A1654(M2C_FIELD(arg0, u32 *, 8), 0x7FFFFFFFU);
        }
        var_r3 = fn_801A18D8(temp_r31, (s32) temp_r3 / 2048);
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
