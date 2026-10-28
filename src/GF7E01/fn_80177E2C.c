#include "types.h"
__declspec(section ".data") extern u8 lbl_802FBAE0[];
u32 fn_80177E2C(u32 arg0, u32 arg1) {
    u8 *temp_r3;
    if ((arg0 < 8U) && (arg1 < 3U)) {
        temp_r3 = lbl_802FBAE0;
        temp_r3 = temp_r3 + arg0 * 0xC0;
        M2C_FIELD(temp_r3, u32 *, 0x70) = arg1;
        return (u32) temp_r3;
    }
    return arg0;
}
