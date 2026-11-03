#include "types.h"

M2C_UNK fn_801AB594();                       /* extern */
M2C_UNK fn_801AB624();                              /* extern */

void fn_801A1904(u32 arg0) {
    u32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u32 *, 8);
    if ((temp_r3 != 0U) && ((s8) M2C_FIELD(arg0, u8 *, 0x46) == 0)) {
        fn_801A73C0((s32) temp_r3);
    }
    fn_801AB624();
    M2C_FIELD(arg0, u8 *, 1) = 1U;
    M2C_FIELD(arg0, u8 *, 2) = 0U;
    M2C_FIELD(arg0, u32 *, 0x24) = 0U;
    fn_801AB594();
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
    do {
loop_9:
        fn_8019EAFC();
        if ((s32) M2C_FIELD(arg0, u8 *, 1) != 1) {
            goto loop_9;
        }
    } while ((u32) M2C_FIELD(arg0, u32 *, 0x24) != 0U);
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
        M2C_FIELD(arg0, u8 *, 0x46) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    fn_801AB594();
loop_19:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        fn_8019EAFC();
        goto loop_19;
    }
}
