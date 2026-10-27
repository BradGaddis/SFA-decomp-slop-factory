#include "types.h"

M2C_UNK fn_80160030(u32);
extern u8 lbl_80385B2C;

void fn_801293E4(void *arg0) {
    u32 v;

    v = M2C_FIELD(&lbl_80385B2C, u8 *, 1) & 0xFE;
    M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) v;
    v = M2C_FIELD(arg0, u32 *, 0x108);
    if (v != 0U) {
        fn_80160030(v);
    }
}
