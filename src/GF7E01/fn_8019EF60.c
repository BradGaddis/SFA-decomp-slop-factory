#include "types.h"

s32 fn_8019FF04(u32);                               /* extern */

u32 fn_8019EF60(u32 arg0) {
    u32 var_r3;

loop_1:
    if ((s8) M2C_FIELD(arg0, u8 *, 3) == 0) {
loop_2:
        var_r3 = fn_801A0134(arg0);
        if ((s32) var_r3 != 0) {
            M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + var_r3);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x30) >= (s32) M2C_FIELD(arg0, s32 *, 0x3C)) {
                M2C_FIELD(arg0, u8 *, 3) = 1U;
                goto loop_1;
            }
            goto loop_2;
        }
    } else {
        var_r3 = fn_8019FF04(arg0);
        if ((s32) var_r3 > 0) {
            M2C_FIELD(arg0, s8 *, 1) = 3;
        }
    }
    return var_r3;
}
