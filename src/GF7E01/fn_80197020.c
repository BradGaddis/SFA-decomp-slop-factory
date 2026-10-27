#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80336BC0;

u32 fn_80197020(u32 arg0, u32 arg1) {
    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x10)) {
        return -1U;
    }
    return fn_80196E04(fn_80153FC4((u32) ((u8 *)&lbl_80336BC0 + (arg0 * 0x14))));
}
