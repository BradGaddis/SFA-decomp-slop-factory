#include "types.h"

__declspec(section ".data") extern volatile s32 lbl_8037EF24;

void fn_801DF868(void) {
    lbl_8037EF24 = lbl_8037EF24 - 1;
    (void) lbl_8037EF24;
    if (lbl_8037EF24 < 0) {
        lbl_8037EF24 = 0;
    }
}
