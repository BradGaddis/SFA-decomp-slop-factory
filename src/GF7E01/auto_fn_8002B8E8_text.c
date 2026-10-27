#include "types.h"

void *fn_8002B934();                                /* extern */
s32 fn_80031934(s32, s32, M2C_UNK, M2C_UNK);        /* extern */

void fn_8002B8E8(void *arg0) {
    void *temp_r3;

    temp_r3 = fn_8002B934();
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x94) = fn_80031934(M2C_FIELD(arg0, s32 *, 0x94), M2C_FIELD(temp_r3, s32 *, 0x2F8), 0x2F8, 1);
    }
}
