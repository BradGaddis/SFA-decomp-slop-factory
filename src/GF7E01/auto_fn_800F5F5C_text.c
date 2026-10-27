#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void *fn_800F5F5C(u8 *arg0) {
    M2C_FIELD(arg0, s16 *, 8) = 0x29D;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 1;
    memset(arg0 + 0xC, 0, 0x48);
    return arg0;
}
