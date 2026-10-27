#include "types.h"

extern void fn_8002088C();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80020838(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8002088C);
    }
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x184) = temp_r3;
    return temp_r3;
}
