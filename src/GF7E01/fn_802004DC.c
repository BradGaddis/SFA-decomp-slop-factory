#include "types.h"

extern M2C_UNK (*lbl_80386BF8)(M2C_UNK);
extern s8 lbl_80386C0C;

void fn_802004DC(void) {
    lbl_80386C0C = 1;
    if (((M2C_UNK (*)(M2C_UNK)) lbl_80386BF8) != NULL) {
        lbl_80386BF8(0);
    }
}
