#include "types.h"

M2C_UNK fn_80160030(s32);
extern M2C_UNK lbl_80385B2C;

void fn_80128810(void *arg0) {
    M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) (M2C_FIELD(&lbl_80385B2C, u8 *, 1) & 0xFFFFFFFD);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x58) != 0U) {
        fn_80160030(M2C_FIELD(arg0, u32 *, 0x58));
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x108) != 0U) {
        fn_80160030(M2C_FIELD(arg0, u32 *, 0x108));
    }
}
