#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A4F6C;

s32 fn_8001FE7C(u32 arg0) {
    if (arg0 >= 0x3EU) {
        return -1;
    }
    ((u32 *) &lbl_802A4F6C)[arg0] = 0;
    return 0;
}

s32 fn_8001FEA8(u32 arg0, s32 arg1) {
    if (arg0 >= 0x3EU) {
        return -1;
    }
    ((u32 *) &lbl_802A4F6C)[arg0] = arg1;
    return 0;
}
