#include "types.h"

extern M2C_UNK (*lbl_80386AF4)();

void fn_8018199C(void) {
    if (((M2C_UNK (*)()) lbl_80386AF4) != NULL) {
        lbl_80386AF4();
    }
}
