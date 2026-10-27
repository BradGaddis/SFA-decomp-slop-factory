#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80336BC0;

u32 fn_80196FC8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x10)) {
        return 0xFEFFFFFCU;
    }
    return fn_80196E04(fn_80153EA8(arg1, arg2, (u32) ((u8 *)&lbl_80336BC0 + (arg0 * 0x14))));
}
