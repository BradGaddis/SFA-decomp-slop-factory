#include "types.h"

M2C_UNK fn_80025C58(void *);                        /* extern */
M2C_UNK fn_80049B98();                              /* extern */
M2C_UNK fn_800A2404(void *, M2C_UNK, u8, s32);      /* extern */

void fn_80051458(void *arg0) {
    fn_80049B98();
    if (M2C_FIELD(arg0, u16 *, 6) & 2) {
        fn_80025C58(arg0);
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
        fn_800A2404(arg0, 2, M2C_FIELD(arg0, u8 *, 0xE6), M2C_FIELD(arg0, s32 *, 0));
    }
}
