#include "types.h"

extern void fn_800A996C();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80386044;

u32 fn_800A9904(u32 arg0, u32 arg1) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x38U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_800A996C);
        M2C_FIELD(temp_r3, u32 *, 0x34) = arg1;
        ((u32 *)&lbl_80386044)[arg1] = temp_r3;
    }
    return temp_r3;
}
