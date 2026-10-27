#include "types.h"

u32 fn_8019DBB0();                                  /* extern */
M2C_UNK fn_8019DBD0();                              /* extern */
M2C_UNK memset(u32, M2C_UNK, M2C_UNK);              /* extern */

u32 fn_80198EC0(u32 arg0) {
    u32 temp_r3;
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        temp_r3 = M2C_FIELD(var_r3, u32 *, 4);
        if (temp_r3 != 0) {
            M2C_FIELD(var_r3, u32 *, 4) = 0U;
            fn_8019D1D4(temp_r3);
        }
        fn_8019DBD0();
        memset(var_r3, 0, 0xA8);
        var_r3 = fn_8019DBB0();
    }
    return var_r3;
}
