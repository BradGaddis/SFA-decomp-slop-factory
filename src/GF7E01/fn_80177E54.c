#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FBAE0;

u32 fn_80177E54(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    void *temp_r3;

    if (arg0 < 8U) {
        temp_r3 = (u8 *)&lbl_802FBAE0 + (arg0 * 0xC0);
        M2C_FIELD(temp_r3, f32 *, 0x50) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x54) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0x58) = farg2;
        return (u32) temp_r3;
    }
    return arg0;
}
