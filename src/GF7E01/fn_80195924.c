#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80335F60;

void fn_80195924(s32 *arg0) {
    if ((u32) M2C_FIELD(&lbl_80335F60, u32 *, 0x50) != 0U) {
        *arg0 = M2C_FIELD(&lbl_80335F60, s32 *, 0x54);
        return;
    }
    *arg0 = 3;
}
