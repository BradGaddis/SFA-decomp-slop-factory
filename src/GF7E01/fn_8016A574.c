#include "types.h"

u32 fn_8016A574(u32 arg0, u32 arg1) {
    u8 *var_r3;
    u32 temp_r0;

    if (!(M2C_FIELD(arg0, s32 *, 0x10) & (1 << arg1))) {
        return 0U;
    }
    var_r3 = M2C_FIELD(arg0, u8 **, 0x14);
    goto test;
loop:
    switch (temp_r0) {
    case 0:
        var_r3 += 0x18;
        break;
    case 1:
        var_r3 += 0x18;
        break;
    case 2:
        var_r3 += 8;
        break;
    case 3:
        var_r3 += 8;
        break;
    }
test:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0);
    if (temp_r0 != arg1) {
        goto loop;
    }
    return (u32) var_r3;
}
