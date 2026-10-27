#include "types.h"

M2C_UNK fn_8001747C(M2C_UNK *, s16, s32, s16, u8, u8, u8, ...); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B468;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *lbl_80385F18;

s32 fn_8008FD50(s16 arg0, s32 arg1) {
    if ((void *) lbl_80385F18 == NULL) {
        return -1;
    }
    fn_8001747C(&lbl_8020B468, arg0, arg1, M2C_FIELD(lbl_80385F18, s16 *, 0x46), M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C), M2C_FIELD(&lbl_802A2B60, u8 *, 0x140), M2C_FIELD(&lbl_802A2B60, u8 *, 0x141));
    M2C_FIELD(lbl_80385F18, s16 *, 0x48) = arg0;
    M2C_FIELD(lbl_80385F18, s32 *, 0x4C) = arg1;
    return 0;
}
