#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802F9820;

u32 __CARDUnlockedHandler(u32 arg0, u32 arg1) {
    M2C_UNK var_r4;
    void *(*temp_r0)(u32, M2C_UNK);
    void *var_r3;

    var_r3 = (u8 *)&lbl_802F9820 + (arg0 * 0x110);
    temp_r0 = M2C_FIELD(var_r3, void *(**)(u32, M2C_UNK), 0xDC);
    if (temp_r0 != NULL) {
        M2C_FIELD(var_r3, void *(**)(u32, M2C_UNK), 0xDC) = NULL;
        if (fn_80137DC0(arg0) != 0) {
            var_r4 = 1;
        } else {
            var_r4 = -3;
        }
        var_r3 = temp_r0(arg0, var_r4);
    }
    return (u32) var_r3;
}
