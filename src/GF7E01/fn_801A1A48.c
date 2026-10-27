#include "types.h"

u32 fn_801AB594();                                  /* extern */
M2C_UNK fn_801AB624();                              /* extern */

u32 fn_801A1A48(u32 arg0) {
    fn_801AB624();
    if (((s32) M2C_FIELD(arg0, u8 *, 1) == 2) && ((s32) M2C_FIELD(arg0, u8 *, 2) == 1)) {
        M2C_FIELD(arg0, s8 *, 0x48) = 1;
        if ((s32) M2C_FIELD(arg0, u8 *, 0x47) == 1) {
            M2C_FIELD(arg0, u8 *, 0x47) = 0U;
        }
    } else {
        M2C_FIELD(arg0, u8 *, 1) = 1U;
    }
    fn_801AB594();
    fn_801AB624();
    if ((s32) M2C_FIELD(arg0, u8 *, 0x49) == 1) {
        M2C_FIELD(arg0, s8 *, 0x46) = 1;
    }
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    return fn_801AB594();
}
