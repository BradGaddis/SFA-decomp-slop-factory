#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u32 lbl_80385D58;

void fn_80044770(void) {
    if (lbl_80385D58 != 0U) {
        fn_80160030(lbl_80385D58);
        lbl_80385D58 = 0U;
    }
}
