#include "types.h"
extern u32 fn_8013D918();

M2C_UNK fn_8013BD5C(M2C_UNK *, u32 (*)(u32));       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802DE6A0;

void stateCoverClosed_CMD(void) {
    fn_8013BD5C(&lbl_802DE6A0, fn_8013D918);
}
