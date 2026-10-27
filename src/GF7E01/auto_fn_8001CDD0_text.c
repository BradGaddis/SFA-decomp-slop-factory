#include "types.h"

M2C_UNK fn_8001D2E4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385C88;

s32 fn_8001CDD0(void) {
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 8) {
        lbl_80385C88 = 9;
        fn_8001D2E4();
        return lbl_80385C88;
    }
    lbl_80385C88 = 3;
    fn_8001D2E4();
    return lbl_80385C88;
}
