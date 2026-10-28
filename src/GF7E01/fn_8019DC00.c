#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_80217278;
u32 fn_8019DC00(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 t; if ((s32) arg0 == 0) { t = arg1 + (u32) strlen(&lbl_80217278); t = t + arg2; t = t + arg3; t = t + 0x1B; return ((t / arg3) * arg3) - arg2; } t = arg1 + (u32) strlen(&lbl_80217278); t = t + arg2; t = t + arg3; t = t + 0x33; return ((t / arg3) * arg3) - arg2;
}
