#include "types.h"

extern u16 lbl_8038688A;

s32 fn_8014FCE4(void) {
    if ((u16) lbl_8038688A != 0) {
        return 1;
    }
    return 0;
}
