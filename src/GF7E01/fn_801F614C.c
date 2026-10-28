#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80298958;

u32 fn_801F614C(u32 arg0) {
    if ((s32) arg0 == -1) {
        return -1U;
    }
    return (u32) *((u8 *)&lbl_80298958 + (u8) arg0);
}
