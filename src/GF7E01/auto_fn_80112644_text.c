#include "types.h"

M2C_UNK fn_8016F89C(void *);                        /* extern */

void fn_80112644(u8 *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        fn_8016F89C(arg0 + 0x90);
        fn_8016F89C(arg0 + 0xE0);
        fn_8016F89C(arg0 + 0x130);
    }
}
