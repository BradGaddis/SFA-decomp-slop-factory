#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA310;

u32 fn_8015F4D8(u32 arg0, u32 arg1) {
    M2C_FIELD(&lbl_802FA310, s16 *, 0xC) = (s16) arg0;
    M2C_FIELD(&lbl_802FA310, s16 *, 0xE) = (s16) arg1;
    return arg0;
}
