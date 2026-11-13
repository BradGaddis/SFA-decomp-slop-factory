#include "types.h"

extern s32 fn_80200048(s32, s32);
extern void MWTRACE(u32, ...);
extern s32 lbl_80386BB8;
extern u8 lbl_8021C790[];

s32 gdev_cc_write(s32 arg0, s32 arg1) {
    u16 s0;
    s32 var_r30;
    s32 var_r29;
    s32 temp_r3;

    var_r30 = arg1;
    var_r29 = arg0;
    if ((s32) lbl_80386BB8 == 0) {
        MWTRACE(8U, lbl_8021C790);
        return -0x2711;
    }
    MWTRACE(8U, lbl_8021C790 + 0x14);
loop_5:
    if (var_r30 > 0) {
        MWTRACE(1U, lbl_8021C790 + 0x40);
        temp_r3 = fn_80200048(var_r30, var_r29);
        if (temp_r3 != 0) {
            var_r29 += temp_r3;
            var_r30 -= temp_r3;
            goto loop_5;
        }
    }
    return 0;
}
