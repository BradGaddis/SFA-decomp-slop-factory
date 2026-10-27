#include "types.h"

u32 fn_8019DBB0();                                  /* extern */
M2C_UNK fn_8019DBD0();                              /* extern */
M2C_UNK memset(u32, M2C_UNK, M2C_UNK);              /* extern */

u32 fn_8019DB6C(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        fn_8019DBD0();
        memset(var_r3, 0, 0x30);
        var_r3 = fn_8019DBB0();
    }
    return var_r3;
}
