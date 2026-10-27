#include "types.h"

M2C_UNK fn_8019A174(s32);                           /* extern */

void fn_80198E8C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    fn_8019A174(M2C_FIELD(arg0, s32 *, 4));
}
