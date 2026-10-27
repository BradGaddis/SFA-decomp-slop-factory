#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_80026E48(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    return fn_80026E94(M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), arg0, arg1, arg2, arg3, arg4);
}
