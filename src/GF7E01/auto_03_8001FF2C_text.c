#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A4AEC;

s32 fn_8001FF2C(u32 arg0) {
    if (arg0 >= 0x120U) {
        return -1;
    }
    ((s32 *) &lbl_802A4AEC)[arg0] = 0;
    return 0;
}

s32 fn_8001FF58(u32 arg0, s32 arg1) {
    if (arg0 >= 0x120U) {
        return -1;
    }
    ((s32 *) &lbl_802A4AEC)[arg0] = arg1;
    return 0;
}
