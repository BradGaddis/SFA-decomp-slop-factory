#include "types.h"

u32 fn_801A552C(s32, s32);                          /* extern */
s16 fn_80197FCC(u32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802177AC;

u32 fn_801A26DC(u32 arg0, u32 arg1) {
    if (arg0 == 0) {
        return fn_8019EA08((u32) &lbl_802177AC);
    }
    M2C_FIELD(arg0, s16 *, 0x40) = (s16) arg1;
    return fn_801A552C(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, s16 *, 0x40) + fn_80197FCC(M2C_FIELD(arg0, u32 *, 4)));
}
