#include "types.h"

void *fn_8001DB04();                                /* extern */

u8 fn_80115A60(void) {
    void *temp_r3;

    temp_r3 = fn_8001DB04();
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, u8 *, 4);
    }
    return 0xEU;
}
