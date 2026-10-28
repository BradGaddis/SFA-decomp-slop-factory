#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80326960;

u32 fn_8018D11C(u32 arg0, u32 arg1) {
    ((u16 *) &lbl_80326960)[arg0 & 0xFFFF] = (u16) arg1;
    return arg0;
}
