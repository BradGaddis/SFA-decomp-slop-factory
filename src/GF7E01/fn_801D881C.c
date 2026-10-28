#include "types.h"

u32 fn_801D881C(u32 arg0, u32 arg1) {
    void *temp_r3;

    temp_r3 = (void *) (arg0 + (arg1 * 0x74));
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x1340) == 0U) {
        return 0U;
    }
    return M2C_FIELD(temp_r3, s32 *, 0x1348) >= M2C_FIELD(temp_r3, s32 *, 0x1344);
}
