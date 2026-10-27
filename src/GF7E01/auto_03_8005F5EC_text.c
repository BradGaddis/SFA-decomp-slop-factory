#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern s16 lbl_80385D80;

s32 fn_8005F5EC(s16 arg0) {
    if ((arg0 < 0) || (arg0 >= 0x200)) {
        return -1;
    }
    if (arg0 >= (s16) lbl_80385D80) {
        return -1;
    }
    return M2C_FIELD(((u8 *)&lbl_802B3A70 + (arg0 * 0x24)), s32 *, 0xC);
}
