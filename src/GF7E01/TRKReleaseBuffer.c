#include "types.h"

u32 fn_801EB6C0(void *);                            /* extern */
M2C_UNK fn_801EB6C8(void *, s32);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80382010;

u32 TRKReleaseBuffer(u32 arg0, u32 arg1) {
    s32 temp_r4;
    u32 var_r3;
    void *temp_r31;

    var_r3 = arg0;
    if (((s32) var_r3 != -1) && ((s32) var_r3 >= 0) && ((s32) var_r3 < 3)) {
        temp_r4 = var_r3 * 0x890;
        temp_r31 = (u8 *)&lbl_80382010 + temp_r4;
        fn_801EB6C8(temp_r31, temp_r4);
        M2C_FIELD(temp_r31, s32 *, 4) = 0;
        var_r3 = fn_801EB6C0(temp_r31);
    }
    return var_r3;
}
