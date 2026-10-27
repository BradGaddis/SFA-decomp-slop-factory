#include "types.h"

M2C_UNK fn_80025C58(void *);                        /* extern */
M2C_UNK fn_8003D75C();                              /* extern */

void fn_8001FB80(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) & 0x20) {
        fn_8003D75C();
        if (M2C_FIELD(arg0, u16 *, 6) & 2) {
            fn_80025C58(arg0);
        }
    }
}
