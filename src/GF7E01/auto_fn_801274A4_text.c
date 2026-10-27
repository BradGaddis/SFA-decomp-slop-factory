#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80260458;

void fn_801274A4(void) {
    if ((u32) M2C_FIELD(&lbl_80260458, u32 *, 0) != 0) {
        fn_80160030(M2C_FIELD(&lbl_80260458, u32 *, 0));
        M2C_FIELD(&lbl_80260458, u32 *, 0) = 0U;
        M2C_FIELD(&lbl_80260458, s32 *, 0xC) = 0;
        M2C_FIELD(&lbl_80260458, s32 *, 0x10) = 0;
    }
}
