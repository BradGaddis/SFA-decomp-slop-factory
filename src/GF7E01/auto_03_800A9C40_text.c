#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *lbl_80386068;

void fn_800A9C40(s32 arg0) {
    if (((void *) lbl_80386068 != NULL) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x1A8) == 0) && ((s32) M2C_FIELD(lbl_80386068, s32 *, 0x4C) == 0)) {
        M2C_FIELD(lbl_80386068, s32 *, 0x4C) = arg0;
    }
}

s32 fn_800A9C74(void) {
    if ((void *) lbl_80386068 != NULL) {
        return M2C_FIELD(lbl_80386068, s32 *, 0x4C);
    }
    return 0;
}
