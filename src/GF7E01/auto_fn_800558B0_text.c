#include "types.h"

s32 fn_8001D1C4();                                  /* extern */
M2C_UNK fn_800472AC(void *);                        /* extern */
M2C_UNK fn_80047C28(void *);                        /* extern */
M2C_UNK fn_8004827C(void *);                        /* extern */
M2C_UNK fn_80067B58(s32);                           /* extern */

void fn_800558B0(void *arg0) {
    s32 value;

    if (((s32) M2C_FIELD(arg0, s32 *, 0x34) == 2) && (fn_8001D1C4() != 0)) {
        fn_80047C28(arg0);
    }
    value = (s16) M2C_FIELD(arg0, s16 *, 0xDC);
    if ((s16) value >= 0) {
        fn_80067B58(value);
    }
    fn_8004827C(arg0);
    fn_800472AC(arg0);
}
