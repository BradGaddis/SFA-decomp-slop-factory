#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80335F60;

s32 fn_80195A1C(void) {
    return M2C_FIELD(((u8 *)&lbl_80335F60 + ((1 - M2C_FIELD(&lbl_80335F60, s32 *, 0x180)) * 4)), s32 *, 0xEC);
}
