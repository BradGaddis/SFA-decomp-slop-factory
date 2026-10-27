#include "types.h"

M2C_UNK fn_80094DD0();                           /* extern */

void fn_80078A6C(void *arg0) {
    if ((u32) M2C_FIELD(arg0, u32 *, 0x354) != (u32) M2C_FIELD(arg0, u32 *, 0x32C)) {
        fn_80094DD0();
    }
    fn_80094DD0(M2C_FIELD(arg0, u32 *, 0x32C));
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
}
