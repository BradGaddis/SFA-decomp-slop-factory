#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80386370;

void fn_80107464(void) {
    if ((u32) lbl_80386370 != 0U) {
        fn_80160030(lbl_80386370);
        lbl_80386370 = 0U;
    }
}
