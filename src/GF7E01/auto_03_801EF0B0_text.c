#include "types.h"

void *fn_801EF0B0(void *arg0, u8 *arg1, u32 arg2) {
    u8 *var_r4;
    u8 *var_r6;
    u32 var_r5;

    if ((arg0 != NULL) && (arg2 != 0)) {
        var_r6 = (u8 *) arg0;
        var_r4 = arg1;
        var_r5 = arg2;
        do {
            *var_r6 = *var_r4;
            var_r5 -= 1;
            var_r4 += 1;
            var_r6 += 1;
        } while (var_r5 != 0);
    }
    return arg0;
}
