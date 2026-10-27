#include "types.h"

M2C_UNK fn_8019D43C();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8034BABC;

void fn_801991E4(void) {
    fn_8019D43C();
    memset(&lbl_8034BABC, 0, 0xA80);
}
