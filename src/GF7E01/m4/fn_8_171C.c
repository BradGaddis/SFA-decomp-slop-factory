#include "types.h"

void fn_8_171C(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0x18);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, s8 *, 0x9A) = 1;
        M2C_FIELD(temp_r4, s32 *, 0x9C) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x9C) + 1);
        M2C_FIELD(temp_r4, s8 *, 0x99) = 0;
    }
}
