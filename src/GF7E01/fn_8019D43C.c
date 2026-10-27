#include "types.h"

M2C_UNK fn_801A4D18();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32 *); /* extern */
__declspec(section ".data") extern s32 lbl_8034C550;
__declspec(section ".data") extern M2C_UNK lbl_8034C570;

void fn_8019D43C(void) {
    s32 temp_r6;

    fn_801A4D18();
    temp_r6 = lbl_8034C550;
    lbl_8034C550 = temp_r6 + 1;
    memset(&lbl_8034C570, 0, 0xF80, temp_r6, &lbl_8034C550);
}
