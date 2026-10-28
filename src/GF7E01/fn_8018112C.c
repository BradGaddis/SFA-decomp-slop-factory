#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FC9A0;
__declspec(section ".data") extern M2C_UNK lbl_802FCAC0;
extern u32 lbl_80386AD8;

void fn_8018112C(void) {
    u32 i;
    M2C_UNK *p;

    lbl_80386AD8 = 4U;
    p = &lbl_802FC9A0;
    for (i = 0; i < lbl_80386AD8; i++) {
        memset(p, 0, 0x48);
        M2C_FIELD(p, u32 *, 0x38) = i;
        M2C_FIELD(p, s32 *, 4) = -1;
        p = (M2C_UNK *) ((u8 *) p + 0x48);
    }
    memset(&lbl_802FCAC0, 0, 0x48);
    M2C_FIELD(&lbl_802FCAC0, s32 *, 4) = -1;
}
