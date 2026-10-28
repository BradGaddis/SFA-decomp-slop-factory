#include "types.h"

/* auto externs */
extern u32 fn_80124D60(u32);

/* auto externs */

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80124CDC(u32 arg0, u32 arg1) {
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x110U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 0x1AU);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFC);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80124D60;
        M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) M2C_FIELD(arg1, s16 *, 0x2C);
    }
    return temp_r3;
}
