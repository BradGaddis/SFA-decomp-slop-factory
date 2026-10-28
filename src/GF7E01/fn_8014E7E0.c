#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802F9820;

u32 fn_8014E7E0(u32 arg0, u32 arg1) {
    return fn_80136D30((u32) ((u8 *)&lbl_802F9820 + (arg0 * 0x110) + 0x8C));
}
