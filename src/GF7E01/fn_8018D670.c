#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80327A60;

s32 fn_8018D670(s32 arg0) {
    u16 var_r6;

    var_r6 = 0;
    while ((u16) var_r6 < 0x80) {
        if (arg0 == (s32) (u16) M2C_FIELD((u8 *) &lbl_80327A60 + var_r6 * 0xC, u32 *, 0)) {
            return (s32) var_r6;
        }
        var_r6 += 1;
    }
    return 0x8000000F;
}
