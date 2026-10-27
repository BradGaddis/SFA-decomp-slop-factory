#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80386358;

void fn_801050A4(void) {
    if (lbl_80386358 != 0U) {
        fn_80160030(lbl_80386358);
        lbl_80386358 = 0U;
    }
}
