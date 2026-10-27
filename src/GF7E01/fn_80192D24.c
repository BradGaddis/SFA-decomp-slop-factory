#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80333EE8;

s32 fn_80192D24(void *arg0) {
    return M2C_FIELD(((u8 *)&lbl_80333EE8 + (M2C_FIELD(arg0, s32 *, 0x18) * 0x68)), s32 *, 0x1C);
}
