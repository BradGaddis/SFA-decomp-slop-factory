#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FCF48;

u32 fn_8018A20C(u32 arg0) {
    return *((u32 *) ((u8 *) &lbl_802FCF48 + (arg0 * 8)));
}
