#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80385D70;

void fn_8005760C(void) {
    if ((u32) lbl_80385D70 != 0U) {
        fn_80160030(lbl_80385D70);
        lbl_80385D70 = 0U;
    }
}
