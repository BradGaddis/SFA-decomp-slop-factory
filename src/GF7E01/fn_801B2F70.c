#include "types.h"

void fn_801B2F70(void *arg0) {
    s32 var_r4;

    var_r4 = 4;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1A4) == 0) {
        var_r4 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x154) = var_r4;
    M2C_FIELD(arg0, s32 *, 0x120) = var_r4;
}
