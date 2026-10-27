#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8034FC18;

s32 fn_801A1FB0(void) {
    memset(&lbl_8034FC18, 0, 0xF00);
    return 1;
}
