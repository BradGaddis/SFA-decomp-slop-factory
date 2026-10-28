#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80336728;

u32 fn_80196A1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    return fn_8013AE2C((u32) ((u8 *) &lbl_80336728 + (arg0 * 0x120) + 0x70), arg1, arg3, arg2);
}
