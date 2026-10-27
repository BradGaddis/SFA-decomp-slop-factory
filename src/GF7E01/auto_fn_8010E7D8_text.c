#include "types.h"

M2C_UNK fn_80160030();                              /* extern */
extern u32 lbl_803863F0;

void fn_8010E7D8(void) {
    if ((u32) lbl_803863F0 != 0U) {
        fn_80160030(lbl_803863F0);
        lbl_803863F0 = 0U;
    }
}
