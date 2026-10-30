#include "types.h"

extern void fn_14_1A8();
extern M2C_UNK lbl_802B2900;

void fn_14_160(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x38U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_14_1A8);
    }
}
