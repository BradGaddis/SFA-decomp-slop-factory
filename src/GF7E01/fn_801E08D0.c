#include "types.h"

u32 fn_801A0FE0();                                  /* extern */

u32 fn_801E08D0(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        var_r3 = fn_801A0FE0();
    }
    return var_r3;
}
