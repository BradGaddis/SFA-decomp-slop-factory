#include "types.h"

s32 fn_80057D18(s32, M2C_UNK, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK fn_80160030(u32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80229100;

void fn_8005E478(s32 arg0, s32 arg1) {
    if (((u32 *) &lbl_80229100)[arg0] != 0U) {
        fn_80160030(((u32 *) &lbl_80229100)[arg0]);
        ((u32 *) &lbl_80229100)[arg0] = 0;
    }
    if ((arg0 >= 0) && (arg0 < 8)) {
        ((u32 *) &lbl_80229100)[arg0] = fn_80057D18(arg1, 0, 0, 0);
    }
}
