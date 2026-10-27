#include "types.h"


M2C_UNK fn_80160030(s32);
extern u32 lbl_80386120;

void fn_800B1578(void) {
    if ((u32) lbl_80386120 != 0U) {
        fn_80160030(lbl_80386120);
        lbl_80386120 = 0U;
    }
}
