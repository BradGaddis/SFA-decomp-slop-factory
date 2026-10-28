#include "types.h"

extern M2C_UNK (*lbl_80386648)();

void fn_8013F8A8(void) {
    if (((M2C_UNK (*)()) lbl_80386648) != NULL) {
        lbl_80386648();
    }
}
