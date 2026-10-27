#include "types.h"

void *fn_8003D1D4(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
extern void fn_80029030();
extern void fn_80029044();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s16 lbl_80385CDC;
extern s16 lbl_80385CDE;

void fn_80029108(s32 arg0) {
    void *temp_r3;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0xB4);
    M2C_FIELD(&lbl_802A2B60, void **, 0x18C) = temp_r3;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_80029044);
        M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x18C), M2C_UNK **, 0x28) = (int *)(&fn_80029030);
        lbl_80385CDC = 0;
        lbl_80385CDE = 0;
    }
}
