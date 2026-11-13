#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021C790;
extern s32 lbl_80386BB8;

u32 gdev_cc_write(u32 arg0, u32 arg1) {
    s32 temp_r3;
    u32 var_r30;
    u32 var_r29;

    var_r30 = arg1;
    var_r29 = arg0;
    if ((s32) !lbl_80386BB8) {
        MWTRACE(8, (s32) &lbl_8021C790);
        return -0x2711U;
    }
    MWTRACE(8, (s32) ((u8 *)&lbl_8021C790 + 0x14));
loop_5:
    if ((s32) var_r30 > 0) {
        MWTRACE(1, (s32) ((u8 *)&lbl_8021C790 + 0x40));
        temp_r3 = fn_80200048(var_r29, var_r30);
        if (temp_r3 != 0) {
            var_r29 += temp_r3;
            var_r30 -= temp_r3;
            goto loop_5;
        }
    }
    return 0U;
}