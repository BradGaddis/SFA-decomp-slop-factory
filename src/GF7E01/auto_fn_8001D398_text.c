#include "types.h"

M2C_UNK fn_8001D2E4();                              /* extern */
extern s32 lbl_80385C88;

s32 fn_8001D398(s32 arg0) {
    lbl_80385C88 = arg0;
    fn_8001D2E4();
    return lbl_80385C88;
}
