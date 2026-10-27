#include "types.h"

M2C_UNK fn_8010A3E4(s32);                           /* extern */

void fn_8010A37C(void *arg0) {
    s32 var_r31;

    M2C_FIELD(arg0, s32 *, 0x90) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == (s32) M2C_FIELD(arg0, s32 *, 0x98)) {
        M2C_FIELD(arg0, s32 *, 0x90) = 0;
        M2C_FIELD(arg0, s32 *, 0x94) = 0;
    }
    var_r31 = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
    do {
        fn_8010A3E4(var_r31);
        var_r31 += 1;
    } while (var_r31 < 4);
}
