#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80382010;

u32 TRKGetBuffer(u32 arg0, u32 arg1) {
    void *var_r0;

    var_r0 = NULL;
    if (((s32) arg0 >= 0) && ((s32) arg0 < 3)) {
        var_r0 = (u8 *)&lbl_80382010 + (arg0 * 0x890);
    }
    return (u32) var_r0;
}
