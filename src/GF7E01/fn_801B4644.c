#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A158;
s32 fn_801B4644(u32 arg0, u32 arg1, u32 arg2) {
    s32 r;
    if (fn_801FA700(&lbl_8021A158, arg0, arg2) != 0) {
        r = -1;
    } else if (arg1 != 0x1378) {
        r = -1;
    } else {
        r = (s32) ((arg2 - 0x80) | (0x80 - arg2)) >> 0x1F;
    }
    return r;
}