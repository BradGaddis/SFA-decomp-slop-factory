#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219C6C;

u32 fn_801AD4B0(u32 arg0, u32 arg1) {
    if ((arg0 == 0) || ((s32) arg1 < 0)) {
        return 0U;
    }
    return fn_801FA6C0(arg0 + 0x12, (u32) &lbl_80219C6C, 1U) == 0;
}
