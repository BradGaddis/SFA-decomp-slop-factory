#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA310;

void fn_8015F4C0(s8 arg0, s8 arg1, s8 arg2) {
    M2C_FIELD(&lbl_802FA310, s8 *, 0x10) = arg0;
    M2C_FIELD(&lbl_802FA310, s8 *, 0x11) = arg1;
    M2C_FIELD(&lbl_802FA310, s8 *, 0x12) = arg2;
}
