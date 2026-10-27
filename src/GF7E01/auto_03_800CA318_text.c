#include "types.h"

void fn_800CA318(void *arg0) {
    s32 *temp_r4;
    s32 var_r0;

    M2C_FIELD(arg0, s32 **, 0) = NULL;
    temp_r4 = M2C_FIELD(arg0, s32 **, 0);
    if (temp_r4 != NULL) {
        var_r0 = *temp_r4;
    } else {
        var_r0 = -1;
    }
    M2C_FIELD(arg0, s32 *, 4) = var_r0;
}
