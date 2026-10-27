#include "types.h"

u32 fn_801AD650(s32, s32);                          /* extern */
s32 fn_801DFC70();                                  /* extern */

u32 fn_801E0940(u32 arg0) {
    s32 temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x50) == 0) {
        temp_r3 = fn_801DFC70();
        if (temp_r3 != -1) {
            M2C_FIELD(arg0, s32 *, 0x54) = temp_r3;
        } else {
            M2C_FIELD(arg0, s32 *, 0x54) = 0x11;
        }
    }
    return fn_801AD650(M2C_FIELD(arg0, s32 *, 0xAC), M2C_FIELD(arg0, s32 *, 0x54));
}
