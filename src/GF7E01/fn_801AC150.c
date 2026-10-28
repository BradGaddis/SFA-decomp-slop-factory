#include "types.h"

u32 fn_801AC150(u32 arg0) {
    s32 var_r3;
    void **temp_r3;
    void *temp_r5;

    if (arg0 == 0) {
        return -1U;
    }
    temp_r3 = ((void ***) ((u8 *) arg0 + 0x34))[(s8) M2C_FIELD(arg0, u8 *, 3)];
    temp_r5 = *temp_r3;
    var_r3 = (0x1000 - (M2C_FIELD(temp_r5, u32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3, 0, temp_r5) >> 1U)) - M2C_FIELD(arg0, s32 *, 0x7C);
    if (var_r3 < 0) {
        var_r3 = 0;
    }
    return (u32) var_r3;
}
