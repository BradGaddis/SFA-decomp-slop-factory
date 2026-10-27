#include "types.h"

M2C_UNK fn_8001E224(M2C_UNK *);                     /* extern */
M2C_UNK fn_8001EB68();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8001D904(void) {
    memset(&lbl_802A2B60, 0, 0x1AC);
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x178) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x180) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x184) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x188) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x190) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x194) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x178) = 0;
    fn_8001E224(&lbl_802A2B60);
    fn_8001EB68();
}
