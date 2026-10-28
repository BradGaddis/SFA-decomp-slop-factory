#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802F9820;

u32 fn_8014FA7C(u32 arg0, u32 arg1) {
    if (((s32) arg0 < 0) || ((s32) arg0 >= 2)) {
        return -0x80U;
    }
    return M2C_FIELD(((u8 *)&lbl_802F9820 + (arg0 * 0x110)), u32 *, 4);
}
