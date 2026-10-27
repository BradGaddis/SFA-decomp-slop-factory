#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC100;
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;

s32 fn_8017D0CC(u32 arg0) {
    if ((u32) lbl_80386AB8 == 0U) {
        return 0;
    }
    if (arg0 >= 0x100U) {
        return 0;
    }
    if ((u32) lbl_80386ABC == 0U) {
        return 0;
    }
    return M2C_FIELD(((u8 *)&lbl_802FC100 + (arg0 * 8)), s32 *, 4);
}
