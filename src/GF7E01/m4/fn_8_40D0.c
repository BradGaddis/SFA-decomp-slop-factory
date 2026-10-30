#include "types.h"

void *fn_8_2BD4();                                  /* extern */

s32 fn_8_40D0(void) {
    void *temp_r3;

    temp_r3 = fn_8_2BD4();
    if (temp_r3 == NULL) {
        return -1;
    }
    return M2C_FIELD(temp_r3, s32 *, 0xA0);
}
