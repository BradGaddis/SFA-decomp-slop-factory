#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8034D500;
void fn_8019EA6C(void) {
    u8 *base;

    base = (u8 *) &lbl_8034D500;
    memset(base + 0x28, 0, 0x100);
    M2C_FIELD(base, s32 *, 0) = 0;
    M2C_FIELD(base, s32 *, 4) = 0;
}
