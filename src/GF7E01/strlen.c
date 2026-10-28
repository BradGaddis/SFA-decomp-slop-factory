#include "types.h"

u32 strlen(u32 arg0, u32 arg1) {
    u32 var_r3;
    u8 temp_r0;
    u8 *var_r4;

    var_r4 = (unsigned char *)(arg0 - 1);
    var_r3 = -1U;
    do {
        temp_r0 = M2C_FIELD(var_r4, u8 *, 1);
        var_r4 += 1;
        var_r3 += 1;
    } while (temp_r0 != 0);
    return var_r3;
}
