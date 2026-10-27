#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;

u32 fn_80117AFC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 var_r3;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x280U);
    if (var_r3 != 0) {
        M2C_FIELD(var_r3, u32 *, 0x34) = arg2;
        M2C_FIELD(var_r3, s8 *, 0xEE) = (s8) arg3;
        fn_80117B90(var_r3, arg1);
        return fn_80091A44(arg3, 0xAFU, 0U, 0U, 0U, lbl_8038A5D4, lbl_8038A5D8);
    }
    return var_r3;
}
