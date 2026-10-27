#include "types.h"

void fn_801F0570(void *arg0) {
    M2C_UNK (*temp_r12)(u32, M2C_UNK);
    u32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_r0 != 0U) {
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(u32, M2C_UNK), 8);
        if (temp_r12 != NULL) {
            temp_r12(temp_r0, -1);
        }
    }
}
