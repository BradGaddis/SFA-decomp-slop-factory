#include "types.h"

M2C_UNK fn_80025C58();                              /* extern */

void fn_80098D34(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 6) & 2) {
        fn_80025C58();
    }
}
