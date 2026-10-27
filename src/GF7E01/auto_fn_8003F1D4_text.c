#include "types.h"

M2C_UNK fn_80015900(void *, void *);                /* extern */
M2C_UNK fn_8003DA54();                              /* extern */

void fn_8003F1D4(u8 *arg0) {
    M2C_UNK (*temp_r12)();

    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(), 0x110);
    if (temp_r12 == NULL) {
        fn_8003DA54();
    } else {
        temp_r12();
    }
    fn_80015900(arg0 + 0xD0, arg0 + 0x90);
}
