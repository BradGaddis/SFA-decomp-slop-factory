#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
extern u8 lbl_80385B2C;

void fn_8012A79C(void *arg0) {
    u32 v;
    u32 w;

    v = M2C_FIELD(&lbl_80385B2C, u8 *, 1) & 0xFFFFFFFD;
    M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) v;
    w = M2C_FIELD(arg0, u32 *, 0x58);
    if (w != 0U) {
        fn_80160030(w);
    }
    w = M2C_FIELD(arg0, u32 *, 0x108);
    if (w != 0U) {
        fn_80160030(w);
    }
}
