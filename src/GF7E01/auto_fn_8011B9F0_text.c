#include "types.h"

M2C_UNK fn_80067B58(s32);                           /* extern */

void fn_8011B9F0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x34) >= 0) {
        fn_80067B58(M2C_FIELD(arg0, s32 *, 0x34));
    }
}
