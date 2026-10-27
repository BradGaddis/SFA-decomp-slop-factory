#include "types.h"

M2C_UNK fn_8015A218();                              /* extern */
extern u32 lbl_80386AA8;

void fn_8017BBCC(void) {
    if ((u32) lbl_80386AA8 != 0U) {
        fn_8015A218();
        lbl_80386AA8 = 0U;
    }
}
