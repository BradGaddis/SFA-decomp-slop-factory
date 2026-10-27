#include "types.h"

u32 fn_801A1FE4(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80335F60;

u32 fn_801959DC(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    if ((u32) M2C_FIELD(&lbl_80335F60, u32 *, 0x50) != 0U) {
        var_r3 = fn_801A1FE4(var_r3 != 0);
    }
    return var_r3;
}
