#include "types.h"

M2C_UNK fn_80025C58(void *);                        /* extern */
M2C_UNK fn_8003D75C();                              /* extern */

void fn_800260A4(void *arg0) {
    fn_8003D75C();
    if (M2C_FIELD(arg0, u16 *, 6) & 2) {
        fn_80025C58(arg0);
    }
}
