#include "types.h"

extern void fn_11_39460();
extern M2C_UNK lbl_802B2900;
extern void *lbl_80386450;

void fn_11_393E4(void) {
    u32 temp_r3;

    if ((void *) lbl_80386450 != NULL) {
        temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(lbl_80386450, u32 *, 0x10C), -1U, 0x180U);
        if (temp_r3 != 0) {
            fn_80020288(temp_r3, 0U);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_11_39460);
            M2C_FIELD(lbl_80386450, s32 *, 0x11C) = 1;
        }
    }
}
