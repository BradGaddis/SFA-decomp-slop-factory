#include "types.h"

M2C_UNK fn_800260E4();                              /* extern */

void fn_80032D8C(void *arg0) {
    fn_800260E4();
    M2C_FIELD(arg0, s8 *, 0xE6) = 6;
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) & 0xFFFF3FF0);
    M2C_FIELD(arg0, s8 *, 0xE6) = 6;
}
