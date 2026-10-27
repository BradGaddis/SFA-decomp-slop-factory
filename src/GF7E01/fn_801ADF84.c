#include "types.h"

M2C_UNK fn_801AE1C4();                              /* extern */
M2C_UNK fn_801AF35C();                              /* extern */
M2C_UNK fn_801AF40C();                              /* extern */
__declspec(section ".data") extern s32 lbl_80365798;

void fn_801ADF84(void) {
    if ((s32) lbl_80365798 > 0) {
        fn_801AF35C();
        fn_801AE1C4();
        fn_801AF40C();
        lbl_80365798 -= 1;
    }
}
