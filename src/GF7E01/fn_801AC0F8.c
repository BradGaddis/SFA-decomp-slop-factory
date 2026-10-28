#include "types.h"
u32 fn_801AC0F8(u32 arg0) {
    void **temp_r3;
    void *temp_r5;
    if (arg0 == 0) {
        return -1U;
    }
    temp_r3 = ((void ***) ((u8 *) arg0 + 0x34))[(s8) M2C_FIELD(arg0, u8 *, 3)];
    temp_r5 = *temp_r3;
    return M2C_FIELD(temp_r5, u32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3, 0, temp_r5) >> 1U;
}
