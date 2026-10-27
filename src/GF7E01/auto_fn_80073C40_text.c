#include "types.h"

M2C_UNK fn_80015AE8(M2C_UNK, u8);                   /* extern */
M2C_UNK fn_80015B24(M2C_UNK, u8);                   /* extern */
M2C_UNK fn_8003CE84(M2C_UNK *, u32);                     /* extern */
M2C_UNK fn_80071874();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803853A0;
extern s8 lbl_80385E30;

void fn_80073C40(void) {
    u8 *var_r30;
    s32 var_r29;

    var_r30 = (u8 *) &lbl_803853A0;
    var_r29 = 0;
    do {
        if ((u32) M2C_FIELD(var_r30, u32 *, 0) != 0U) {
            fn_8003CE84(&lbl_802B2900, M2C_FIELD(var_r30, u32 *, 0));
        }
        var_r29 += 1;
        var_r30 += 4;
    } while (var_r29 < 2);
    fn_80071874();
    fn_80015B24(2, M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    fn_80015AE8(2, M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    lbl_80385E30 = 0;
}
