#include "types.h"

M2C_UNK fn_8019DBB0();                              /* extern */
M2C_UNK fn_8019DBD0();                              /* extern */
M2C_UNK fn_801A0FF0();                              /* extern */
M2C_UNK fn_801A61F0();                              /* extern */
M2C_UNK fn_801A7358();                              /* extern */
__declspec(section ".data") extern s32 lbl_8034D628;

void fn_8019EAFC(void) {
    fn_8019DBD0();
    if ((s32) lbl_8034D628 != 0) {
        fn_8019DBB0();
        return;
    }
    lbl_8034D628 = 1;
    fn_8019DBB0();
    lbl_8034D628 = 3;
    fn_801A7358();
    lbl_8034D628 = 4;
    fn_801A0FF0();
    lbl_8034D628 = 5;
    fn_801A61F0();
    lbl_8034D628 = 6;
    fn_801A0FF0();
    lbl_8034D628 = 7;
    fn_801A7358();
    lbl_8034D628 = 0;
}
