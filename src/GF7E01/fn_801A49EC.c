#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void fn_801A49EC(u8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    memset(arg0 + 0x28, 0, 8);
}
